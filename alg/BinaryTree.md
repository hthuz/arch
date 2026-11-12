# Binary Tree



full binary tree： 满二叉树， 每个层数的节点都达到最大值

complete binary tree: 完全二叉树，除了最后一层都是满的，最后一层是从左往右

Two ways of traversal

- Recursive (DFS)
- Level Order (BFS)



```
        5         
       / \        
      4     8     
     /     / \    
  11     13    4  
 /  \         / \ 
7    2       5   1
```



```
if node == nil {
	return
}
// 
traverse(node.left)
//
traverse(node.right)
//
```



Preorder: 5 4 11 7 2 8 13 4 5 1

Inorder: 7 11 2 4 5 13 8 5 4 1

Postorder: 7 2 11 4 13 5 1 4 8 5



preorder: execute before you enter a node

inoder: execute after you exit left subtree and going to enter right subtree

postorder: execute after you exit a node





**Inorder Traversal of binary search tree is sorted**



## 二叉树迭代遍历



```go

// 前序
func traverse(root *TreeNode) {
    if root == nil {
        return
    }
    stack := make([]*TreeNode, 0)
    stack.push(root)
    for len(stack) != 0 {
        cur := stack[len(stack)-1]
        stack = stack[:len(stack)-1]
        
        fmt.Println(cur.Val)
        
        if cur.Right != nil {
            stack = append(stack, cur.Right)
        }
        if cur.Left != nil {
            stack = append(stack, cur.Left)
        }
    }
}

// 中序
func traverse(root *TreeNode) {
    if root == nil {
        return 
    }
    stack := make([]*TreeNode, 0)
    cur := root
    
    for len(stack) != 0 || cur != nil{
        // 一直往左前进
        
        for cur != nil {
            stack = append(stack)
            cur = cur.Left
        }
        cur = stack[len(stack)-1]
        stack = stack[:len(stack)-1]
        
        // 访问当前，然后访问右边
        fmt.Println(stack.Val)
        cur = cur.Right
              
    }
}
                  
// 后序
func traverse(root *TreeNode) {
    stack1 := make([]*TreeNode, 0)
    stack2 := make([]*TreeNode, 0)
    stack1 = append(stack1, root)
    for len(stack1) > 0 {
        cur := stack1[len(stack1)-1]
        stack1 = stack1[:len(stack1)-1]
        stack2 = append(stack2, cur)
        if cur.Left != nil {
            stack1 = append(stack1, cur.Left)
        }
        if cur.Right != nil {
            stack2 = append(stack2, cur.Right)
        }
    }
    for len(stack2) > 0 {
        cur := stack2[len(stac2)-1]
        stack2 = stack2[:len(stack2)-1]   
        fmt.Println(stack2)

    }
    
}
```







## Level order traversal

以下两种方法都很重要，

using queueOrder

```go
func levelOrder(root *TreeNode) [][]int {
    res := make([][]int, 0)
    queue := make([]*TreeNode, 0)

    if root == nil {
        return res
    }
    queue = append(queue, root)

    for len(queue) > 0 {
        num := len(queue)
        row := make([]int, 0)
        for range num {
            head := queue[0]
            queue = queue[1:]
            row = append(row, head.Val)
            
            if head.Left != nil {
                queue = append(queue, head.Left)
            }
            if head.Right != nil {
                queue = append(queue, head.Right)
            }
        }
        res = append(res, row)
    }
    return res
}
```



or traverse layer by layer

```go
var res [][]int
func levelOrderBottom(root *TreeNode) [][]int {
    res = make([][]int, 0)
    if root == nil {
        return res
    }
    traverse([]*TreeNode{root})
    return res
}

func traverse(nodes []*TreeNode) {

    if len(nodes) == 0 {
        return
    }
    vals := make([]int, 0)
    nextNodes := make([]*TreeNode, 0)
    for _, node := range nodes {
        vals = append(vals, node.Val)
        if node.Left != nil {
            nextNodes = append(nextNodes, node.Left)
        }
        if node.Right != nil {
            nextNodes = append(nextNodes, node.Right)
        }
    }
	
    // travere from top to bottom
    traverse(nextNodes)
    // traverse from bottom to top
    res = append(res, vals)
}
```



## Two ways of thinking for binary tree

1. Whether you can solve the problem by traversing the tree

2. Whether you can solve the problem by solving subproblem (subtree) usually using postorder traversal

   problem = problem of current node + problem of left subtree + problem of right subtree






## adding parent to Binary Tree

给定一个Binary Tree,把他变成一个带parent指针的binary tree

```go
type TreeNode struct {
    Val   int
    Left  *TreeNode
    Right *TreeNode
}


```



## 二叉树的最近公共祖先

我的解法： 记录root 到节点的path, 然后逐渐对path比较，先把长的去掉，知道path的最后一个相同，那个即是root

但是需要两次遍历树

```go
func lowestCommonAncestor(root, p, q *TreeNode) *TreeNode {
    var stack1 []*TreeNode
    var stack2 []*TreeNode
    traverse(root, p, make([]*TreeNode, 0), &stack1)
    traverse(root, q, make([]*TreeNode, 0), &stack2)

    for stack1[len(stack1)-1] != stack2[len(stack2)-1] {
        if len(stack1) > len(stack2) {
            stack1 = stack1[:len(stack1)-1]
        } else if len(stack1) < len(stack2) {
            stack2 = stack2[:len(stack2)-1]
        } else {
            stack1 = stack1[:len(stack1)-1]
            stack2 = stack2[:len(stack2)-1]

        }
    }
 
    return stack1[len(stack1)-1]
  
}

func traverse(root, node *TreeNode, path []*TreeNode, stack *[]*TreeNode, )  {
    if root == nil {
        return
    }
    if root == node {
        path = append(path, root)
        *stack = append([]*TreeNode{}, path...)
        return
    }
    path = append(path, root)
    traverse(root.Left, node, path, stack)
    traverse(root.Right, node, path, stack)
    path = path[:len(path)-1]

}
```

另一种解法，记录每个节点的父节点，然后不断往父节点遍历，找到第一个被p和q都遍历到过的父节点

```go
func lowestCommonAncestor(root, p, q *TreeNode) *TreeNode {
    parent := map[int]*TreeNode{}
    visited := map[int]bool{}

    var dfs func(*TreeNode)
    dfs = func(r *TreeNode) {
        if r == nil {
            return
        }
        if r.Left != nil {
            parent[r.Left.Val] = r
            dfs(r.Left)
        }
        if r.Right != nil {
            parent[r.Right.Val] = r
            dfs(r.Right)
        }
    }
    dfs(root)

    for p != nil {
        visited[p.Val] = true
        p = parent[p.Val]
    }
    for q != nil {
        if visited[q.Val] {
            return q
        }
        q = parent[q.Val]
    }

    return nil
}

```

最巧妙的解法

```go
func lowestCommonAncestor(root, p, q *TreeNode) *TreeNode {
    if root == nil {
        return nil
    }
    if root == p || root == q {
        return root
    }

    left := lowestCommonAncestor(root.Left, p, q)
    right := lowestCommonAncestor(root.Right, p, q)
    
    if left != nil && right != nil {
        return root
    }
    if left != nil && right == nil {
        return left
    } 
    if left == nil && right != nil {
        return right
    }
    return nil
    
    //////////////////////////////////////////
    // 后面这一段也可以简化为
    if left != nil && right != nil {
        return root
    }
    if left == nil {
        return right
    }
    return left
    
  
}
```







## 哈夫曼树

aka 最优二叉树

用n个节点构建一棵树时，如果这棵树的带权路径长度WPL (Weighted Path Length)最小，则称为 最优二叉树

=> 构建时，权重大的节点离更近





## 二叉树string表示方法

1. 纯前序（不带 null），这个时候就是需要前序 + 中序组合/ 前序 + 后序组合才能恢复树，

不然就是[1,2]， 你不知道2是1的左child还是右child

2. 前序带null

比如就是[1,null, 2, null, null] 或者 [1, 2, null, null, null]

这种也可以确定一个树，直接递归恢复树即可

```go
  res := strings.Split(data, ",")

    var dfs func() *TreeNode

    dfs = func() *TreeNode {
        if len(res) == 0 {
            return nil
        }
        if res[0] == "null" {
            res = res[1:]
            return nil
        }
        val, _ := strconv.Atoi(res[0])

        root := &TreeNode{
            Val: val,
        }
        res = res[1:]
        
        root.Left = dfs()
        root.Right = dfs()
        return root
    }

    root := dfs()
    return root
```



3. BFS 层序序列化，只省略末尾连续 null，leetcode常用

比如 [1, null, 2]

序列化

```go
func serializeBFS(root *TreeNode) string {
	if root == nil {
		return ""
	}
	queue := []*TreeNode{root}
	res := []string{}
	for len(queue) > 0 {
		cur := queue[0]
		queue = queue[1:]
		if cur != nil {
			res = append(res, strconv.Itoa(cur.Val))
			queue = append(queue, cur.Left)
			queue = append(queue, cur.Right)
		} else {
			res = append(res, "null")
		}
	}
	// 裁剪末尾连续 null
	for len(res) > 0 && res[len(res)-1] == "null" {
		res = res[:len(res)-1]
	}
	return strings.Join(res, ",")

```

反序列化

```go
func deserializeBFS(parts []string) *TreeNode {
	if len(parts) == 0 {
		return nil
	}
	val, _ := strconv.Atoi(parts[0])
	root := &TreeNode{Val: val}
	queue := []*TreeNode{root}
	idx := 1

	for len(queue) > 0 && idx < len(parts) {
		cur := queue[0]
		queue = queue[1:]

		// 左孩子
		if parts[idx] != "null" {
			v, _ := strconv.Atoi(parts[idx])
			cur.Left = &TreeNode{Val: v}
			queue = append(queue, cur.Left)
		}
		idx++
		if idx >= len(parts) {
			break
		}

		// 右孩子
		if parts[idx] != "null" {
			v, _ := strconv.Atoi(parts[idx])
			cur.Right = &TreeNode{Val: v}
			queue = append(queue, cur.Right)
		}
		idx++
	}
	return root
}

```





## 高度和深度



高度，就是以叶子节点为0或1

```go
func getHeight(root *TreeNode) int {
    if root == nil {
        return 0
    }
    left := getHeight(root.Left)
    right := getHeight(root.Right)
    
    
    return 1 + max(left, right)
}
```

比如下面这个，

最底下叶子height = 1

root height = 3

```go
         1
        / \
       /   \
     2       3
    / \
   4   5
```





```go
func getDepth(root *TreeNode, depth int) {
    if node == nil {
        return 
    }
    getDepth(root.Left, depth + 1)
    getDepth(root.Right, depth + 1)
    
}
```





## 根据前序中序获取后序

给定前序和后序，无法唯一确定二叉树

做法就是根据前序和后序，先定位root, 然后把root分成左右，然后分别找左右的root, 构建二叉树，构建完成后再获取前序或后序。

确定root了之后，中序遍历中，在root左边的就是left, root有边的就是right



比如，一棵二叉树的前序遍历序列为 JFDECBHAIG，中序遍历序列为 DFEJAHBICG

确定root为J

leftsub为 FDE, leftsub的root为F, F左边有个D

rigitsub为CBHAIG, root为C, C右边只有G, 左边有AHBI,

AHBI的root为B, B右边只有I, 左边AH, H为root





可以参考 https://blog.csdn.net/m0_62128476/article/details/145658898



## 完全二叉树



假如根高度为1

第i层节点数 $2^{i-1}$

前h层节点数 $2^h-1$ (不包括最后一层)

高度为h，最大的节点数就是 $2^h-1$

高度为h,  最小的节点数就是$2^{h-1}$



重要的性质

完全二叉树的叶子节点数 = 总节点数的一半向上取整；

非叶子节点数 = 总节点数的一半向下取整。



比如总共个n = 11个节点，叶子节点数目 = $ceil\ {n/2}$ = 6,  非叶子节点 = $floor\ {n/2}$ = 5

