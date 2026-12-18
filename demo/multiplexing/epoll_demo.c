/*
 * ============================================================================
 *  epoll I/O 多路复用 学习 Demo —— 单线程 TCP echo 服务器
 * ============================================================================
 *
 *  编译： gcc -O2 -Wall -Wextra -o epoll_demo epoll_demo.c
 *  运行： ./epoll_demo 8080
 *  测试： 另开终端执行  nc 127.0.0.1 8080 ，随便输入几行，会看到原样回显
 *         再开第二个终端同样 nc 一下，观察日志里两个连接被同一个线程服务
 *
 *  ---------------------------------------------------------------------------
 *  核心思想（为什么需要多路复用）
 *  ---------------------------------------------------------------------------
 *  最朴素的服务器是「一个连接一个线程」，线程数量随连接数线性增长，每个线程
 *  大部分时间都阻塞在 read() 上，白白占用栈内存和调度开销。
 *
 *  epoll 的思路是：把「哪些 fd 有事件了」这件事交给内核维护，线程只阻塞在
 *  一个 epoll_wait() 上。内核返回的就是「已经就绪」的 fd 列表，程序不需要
 *  自己遍历所有连接去猜谁有数据（select/poll 的缺点就是 O(n) 轮询）。
 *
 *  ---------------------------------------------------------------------------
 *  epoll 的三个系统调用
 *  ---------------------------------------------------------------------------
 *    epoll_create1()  创建一个 epoll 实例（内核里的一个「事件表」），返回 fd
 *    epoll_ctl()      往事件表里增/删/改关注的事件（ADD / DEL / MOD）
 *    epoll_wait()     阻塞等待，直到有 fd 就绪或超时，返回就绪事件数组
 *
 *  ---------------------------------------------------------------------------
 *  LT（水平触发）与 ET（边缘触发）
 *  ---------------------------------------------------------------------------
 *  本 Demo 用默认的 LT：
 *    - LT：只要 fd 的读缓冲区里还有数据，epoll_wait 就会一直报告它可读。
 *          所以程序即使一次没读完，下一次也还有机会，不容易写错。
 *    - ET：只在「状态发生变化」时通知一次（例如从无数据变成有数据）。
 *          必须配合非阻塞 fd，并且一次把数据读到 EAGAIN 为止，否则剩下的
 *          数据可能永远收不到通知。
 *
 *  本 Demo 虽然用 LT，但读写仍然都是「循环到 EAGAIN」的写法 —— 这是 epoll
 *  服务器的标准姿势，改成 ET 也接工作基本能直。
 *
 *  ---------------------------------------------------------------------------
 *  为什么所有 fd 都要设成非阻塞（O_NONBLOCK）
 *  ---------------------------------------------------------------------------
 *  epoll 告诉你「某个 fd 可读」只代表「现在读一下不会阻塞」，但这个保证在
 *  多连接场景下很容易失效（ET 尤其明显）。把 fd 设成非阻塞后，read/write
 *  在最坏情况下返回 EAGAIN 而不是把整个线程挂住，这样单线程也不会被某个
 *  慢连接卡死。
 *
 *  ---------------------------------------------------------------------------
 *  写缓冲区的意义
 *  ---------------------------------------------------------------------------
 *  write() 可能只写进去一部分（内核发送缓冲区满了）。剩下的数据必须先保存
 *  起来，等 epoll 报告「可写」（EPOLLOUT）再继续写。本 Demo 用 conn_t.out
 *  保存待发送数据，正是为了让「写一半」这种真实情况可以被正确处理。
 * ============================================================================
 */

#define _GNU_SOURCE

#include <arpa/inet.h>
#include <errno.h>
#include <fcntl.h>
#include <netinet/in.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/epoll.h>
#include <sys/socket.h>
#include <unistd.h>

/* epoll_wait 一次最多返回多少个就绪事件（数组大小而已，不是连接数上限） */
#define MAX_EVENTS 64
/* 用 fd 当下标存连接上下文，所以 fd 不能超过这个值 */
#define MAX_CONNS 1024
/* 每个连接最多攒多少待发送数据；超过说明对端只写不读，Demo 里直接断开 */
#define OUT_CAP (64 * 1024)

/* ---------------------------------------------------------------------------
 * 一个连接的上下文：epoll 本身不保存业务数据，需要自己按 fd 关联
 * ------------------------------------------------------------------------- */
typedef struct {
    int    fd;         /* 连接对应的 socket fd */
    char  *out;        /* 待发送缓冲区：收到但还没成功写回对端的数据 */
    size_t out_len;    /* out 中有效字节数，始终从 out[0] 开始 */
    int    want_write; /* 当前是否已向 epoll 注册了 EPOLLOUT，避免重复 MOD */
} conn_t;

/* fd -> conn_t* 的映射表。用 fd 做下标，查找是 O(1)。 */
static conn_t *g_conns[MAX_CONNS];
static int     g_conn_count = 0; /* 只用于打印日志 */

/* ---------------------------------------------------------------------------
 * 工具函数：设置非阻塞
 * ------------------------------------------------------------------------- */
static void set_nonblocking(int fd)
{
    int flags = fcntl(fd, F_GETFL, 0);
    if (flags < 0) {
        perror("fcntl(F_GETFL)");
        exit(1);
    }
    if (fcntl(fd, F_SETFL, flags | O_NONBLOCK) < 0) {
        perror("fcntl(F_SETFL)");
        exit(1);
    }
}

/* ---------------------------------------------------------------------------
 * 关闭连接：必须先从 epoll 里摘掉，再 close(fd)
 * （close 之后 fd 号可能被复用，此时 epoll 里残留的注册会指向新的 fd）
 * ------------------------------------------------------------------------- */
static void close_conn(int epfd, conn_t *c)
{
    epoll_ctl(epfd, EPOLL_CTL_DEL, c->fd, NULL);
    close(c->fd);
    g_conns[c->fd] = NULL;
    free(c->out);
    free(c);
    --g_conn_count;
    fprintf(stderr, "[main] 连接关闭，当前连接数 = %d\n", g_conn_count);
}

/* ---------------------------------------------------------------------------
 * 把 conn 里攒着的待发送数据尽量写出去
 * 返回 0：连接正常（可能还有数据没写完，下次 EPOLLOUT 再继续）
 * 返回 -1：连接出错，调用方应当关闭它
 * ------------------------------------------------------------------------- */
static int flush_out(int epfd, conn_t *c)
{
    while (c->out_len > 0) {
        ssize_t n = write(c->fd, c->out, c->out_len);

        if (n > 0) {
            /* 只写出去一部分也没关系：把已发送的部分从缓冲区头部移走 */
            memmove(c->out, c->out + n, c->out_len - (size_t)n);
            c->out_len -= (size_t)n;
            continue;
        }
        if (n < 0 && errno == EINTR) {
            continue; /* 被信号打断，重试即可 */
        }
        if (n < 0 && (errno == EAGAIN || errno == EWOULDBLOCK)) {
            /* 内核发送缓冲区满了。此时不能忙等，把 EPOLLOUT 注册上，
             * 等内核腾出空间后由 epoll_wait 通知我们回来继续写。 */
            if (!c->want_write) {
                struct epoll_event ev;
                ev.events   = EPOLLIN | EPOLLOUT;
                ev.data.fd  = c->fd;
                if (epoll_ctl(epfd, EPOLL_CTL_MOD, c->fd, &ev) < 0) {
                    return -1;
                }
                c->want_write = 1;
            }
            return 0;
        }
        return -1; /* ECONNRESET / EPIPE 之类的错误 */
    }

    /* 数据写完了。一定要把 EPOLLOUT 摘掉，否则 fd 一直「可写」，
     * epoll_wait 会不停返回它，CPU 空转（这是新手最常踩的坑）。 */
    if (c->want_write) {
        struct epoll_event ev;
        ev.events  = EPOLLIN;
        ev.data.fd = c->fd;
        if (epoll_ctl(epfd, EPOLL_CTL_MOD, c->fd, &ev) < 0) {
            return -1;
        }
        c->want_write = 0;
    }
    return 0;
}

/* ---------------------------------------------------------------------------
 * 处理「可读」事件：把数据读出来，并追加到待发送缓冲区（echo 语义）
 * ------------------------------------------------------------------------- */
static void handle_read(int epfd, conn_t *c)
{
    char buf[4096];

    /* 循环读到 EAGAIN 为止：一次事件可能对应内核缓冲区里的多块数据 */
    for (;;) {
        ssize_t n = read(c->fd, buf, sizeof buf);

        if (n > 0) {
            if (c->out_len + (size_t)n > OUT_CAP) {
                /* Demo 简化处理：待发送数据堆到上限，说明对端只写不读 */
                fprintf(stderr, "[main] fd=%d 发送缓冲区已满，主动断开\n", c->fd);
                close_conn(epfd, c);
                return;
            }
            /* 先攒起来，flush_out 里再真正写回对端 */
            memcpy(c->out + c->out_len, buf, (size_t)n);
            c->out_len += (size_t)n;
            continue;
        }
        if (n == 0) {
            /* read 返回 0 = 对端正常关闭（收到 FIN） */
            close_conn(epfd, c);
            return;
        }
        if (errno == EINTR) {
            continue;
        }
        if (errno == EAGAIN || errno == EWOULDBLOCK) {
            break; /* 没数据了，正常退出循环 */
        }
        close_conn(epfd, c); /* 其他错误 */
        return;
    }

    if (flush_out(epfd, c) < 0) {
        close_conn(epfd, c);
    }
}

/* ---------------------------------------------------------------------------
 * 处理监听 socket 上的「可读」事件：有新连接
 * ------------------------------------------------------------------------- */
static void handle_accept(int epfd, int listen_fd)
{
    /* 同样要循环 accept 到 EAGAIN：一次事件可能对应多个已完成握手的连接，
     * 尤其在 ET 模式下，漏掉没 accept 的连接可能永远不会再被通知 */
    for (;;) {
        struct sockaddr_in peer;
        socklen_t          len = sizeof peer;

        /* accept4 直接带 SOCK_NONBLOCK，省去再调一次 fcntl */
        int fd = accept4(listen_fd, (struct sockaddr *)&peer, &len,
                         SOCK_NONBLOCK | SOCK_CLOEXEC);
        if (fd < 0) {
            if (errno == EAGAIN || errno == EWOULDBLOCK) {
                return; /* 没有更多新连接了 */
            }
            if (errno == EINTR) {
                continue;
            }
            perror("accept4");
            return;
        }

        if (fd >= MAX_CONNS) {
            fprintf(stderr, "[main] fd 超出 MAX_CONNS，拒绝该连接\n");
            close(fd);
            continue;
        }

        conn_t *c = calloc(1, sizeof *c);
        char   *out = malloc(OUT_CAP);
        if (c == NULL || out == NULL) {
            perror("malloc");
            free(c);
            free(out);
            close(fd);
            continue;
        }
        c->fd  = fd;
        c->out = out;
        g_conns[fd] = c;

        /* 新连接默认只关心「可读」；需要写的时候 flush_out 会 MOD 加上 EPOLLOUT */
        struct epoll_event ev;
        ev.events  = EPOLLIN;
        ev.data.fd = fd;
        if (epoll_ctl(epfd, EPOLL_CTL_ADD, fd, &ev) < 0) {
            perror("epoll_ctl(ADD)");
            close_conn(epfd, c);
            continue;
        }

        ++g_conn_count;
        char ip[INET_ADDRSTRLEN] = "?";
        inet_ntop(AF_INET, &peer.sin_addr, ip, sizeof ip);
        fprintf(stderr, "[main] 新连接 fd=%d 来自 %s:%d，当前连接数 = %d\n",
                fd, ip, ntohs(peer.sin_port), g_conn_count);
    }
}

int main(int argc, char **argv)
{
    int port = (argc > 1) ? atoi(argv[1]) : 8080;

    /* 对端已经关闭时 write 会触发 SIGPIPE 直接杀死进程，服务器里一律忽略，
     * 让 write 返回 -1/EPIPE，由代码正常处理 */
    signal(SIGPIPE, SIG_IGN);

    /* ---------- 1. 创建监听 socket ---------- */
    int listen_fd = socket(AF_INET, SOCK_STREAM, 0);
    printf("listen_fd = %d\n", listen_fd);
    if (listen_fd < 0) {
        perror("socket");
        return 1;
    }

    int yes = 1;
    /* 允许 TIME_WAIT 状态的地址立即重用，方便反复重启调试 */
    setsockopt(listen_fd, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof yes);

    struct sockaddr_in addr;
    memset(&addr, 0, sizeof addr);
    addr.sin_family      = AF_INET;
    addr.sin_addr.s_addr = htonl(INADDR_ANY); /* 监听所有网卡 */
    addr.sin_port        = htons((uint16_t)port);

    if (bind(listen_fd, (struct sockaddr *)&addr, sizeof addr) < 0) {
        perror("bind");
        close(listen_fd);
        return 1;
    }
    if (listen(listen_fd, SOMAXCONN) < 0) {
        perror("listen");
        close(listen_fd);
        return 1;
    }
    /* 监听 fd 也必须非阻塞，否则 accept4 之后仍可能因为时钟竞争而卡住 */
    set_nonblocking(listen_fd);

    /* ---------- 2. 创建 epoll 实例并注册监听 fd ---------- */
    int epfd = epoll_create1(EPOLL_CLOEXEC);
    if (epfd < 0) {
        perror("epoll_create1");
        close(listen_fd);
        return 1;
    }

    struct epoll_event ev;
    ev.events  = EPOLLIN;      /* 关心「可读」：有新连接可以 accept */
    ev.data.fd = listen_fd;    /* epoll_wait 返回时用 fd 区分事件来源 */
    if (epoll_ctl(epfd, EPOLL_CTL_ADD, listen_fd, &ev) < 0) {
        perror("epoll_ctl(ADD listen)");
        close(epfd);
        close(listen_fd);
        return 1;
    }

    fprintf(stderr, "[main] epoll echo 服务器已启动，监听 0.0.0.0:%d\n", port);
    fprintf(stderr, "[main] 测试： nc 127.0.0.1 %d\n", port);

    /* ---------- 3. 事件循环 ---------- */
    struct epoll_event events[MAX_EVENTS];

    for (;;) {
        /* -1 表示永久阻塞，直到至少有一个 fd 就绪 */
        int nready = epoll_wait(epfd, events, MAX_EVENTS, -1);

        if (nready < 0) {
            if (errno == EINTR) {
                continue; /* 被信号打断，重来 */
            }
            perror("epoll_wait");
            break;
        }

        /* 只遍历「就绪」的事件，复杂度 O(就绪数)，与总连接数无关 */
        for (int i = 0; i < nready; ++i) {
            int fd = events[i].data.fd;
            uint32_t revents = events[i].events;

            if (fd == listen_fd) {
                handle_accept(epfd, listen_fd);
                continue;
            }

            conn_t *c = g_conns[fd];
            if (c == NULL) {
                continue; /* 本批次中已被关闭 */
            }

            /* 出错或对端挂断：直接关闭，不再尝试读写 */
            if (revents & (EPOLLERR | EPOLLHUP)) {
                close_conn(epfd, c);
                continue;
            }

            /* 先处理可写：把上次没写完的数据继续发出去 */
            if (revents & EPOLLOUT) {
                if (flush_out(epfd, c) < 0) {
                    close_conn(epfd, c);
                    continue;
                }
            }

            /* 再处理可读。注意 handle_read 内部可能已经关闭了连接，
             * 所以它之后不能再碰 c */
            if (revents & EPOLLIN) {
                handle_read(epfd, c);
            }
        }
    }

    /* 正常不会走到这里；为了 demo 完整性做个清理 */
    close(epfd);
    close(listen_fd);
    return 0;
}
