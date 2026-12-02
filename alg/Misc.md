# Misc

Fastest way to know if two arrays contain the same element => using hash, $O(m+n)$

Fastest way to know if an array contain repetitive elements => using hash, $O(n)$



## Traverse directions

a more convenient to go up, down, left, right, four directions in 2-D array

```go 
type pair struct {r, c int}

var directions = []pair{{-1,0}, {1,0}, {0,-1}, {0,1}}

func traverse(row, col int) {
    for _, d := directions {
        newR, newC := row + d.r, col + d.c; 
        if 0 <= newR && newR < height && 0 <= newC && newC < width {
            // do something
        }
    }
}


```

## Deletion of an element from an array

By recording the updated length

```go
 
func del(nums []int, index int, length *int) {
    for i := index; i < length - 1; i++ {
        nums[i] = nums[i+1]
    }
    (*length)--
}
```





0, 1, 2 ,3 , 4

## 把整数数组和int转化

```go


// 每一位的digit 数组转为int
var arr []int 

s := 0

for i := range len(arr) {
    s = s * 10 + i
}

// int 转为每一位的digit
var s int 

arr := make([]int, 0)
for s != 0 {
    // 这里可能耗时过长， 也可以 arr = append(arr, s%10) 结束后再反转
    arr = append([]int{s%10}, arr...)
    s = s / 10
}
```







## isPrime

判断一个数是否为质数

```go

func isPrime(x int) bool {
	if x < 2 {
		return false
	}
	for i := 2; i*i <= x; i++ {
		if (x/i)*i == x { /这里也可以等价为 if x % i == 0
			return false
		}
	}
	return true
}
```

因为(x/i)*i == x实际上是判断floor(x/i) == x/i

floor(x/i) = x/i 等价于x % i == -



## getAllPrimes

获取1-n内的所有质数

 **埃拉托斯特尼筛法（Sieve of Eratosthenes）**

2 是质数，把2的倍数都删除

3 是质数，把3的倍数都删除

5 是质数，把5的倍数都删除

```go
func getPrimes(n int) {
    isPrime := make([]int, n+1)
    for i := 2; i <= n; i++ {
        isPrime[i] = true
    }
    for i := 2; i * i <= n; i++ {
        
        if !isPrime[i] {
            continue
        }
        
        // i 是质数，筛掉 i 的所有倍数, 这里可以直接从i * i开始
        for j := i * i; j <= n; j += i {
            isPrime[j] = false
        }
    }
    
}
```









## 判断数组是否有重复

判断数组是否有重复，并且比如说找到重复的元素，无特殊情况下最优方法就是用哈希集合，对所有元素遍历一遍并确认元素是否已出现过，时间空间复杂度均为O(n)



但是一些特定情况下，可以优化，比如lc287







## 多个排序数组中得到最大的top N个

类似于设计推特的getnews feed

Q1: 给定K个已按升序排列的数组，请找出所有元素中最大的 N 个，并以降序形式返回这 N 个元素构成的数组。

最优思路：使用一个堆，从每个K个数组中均获取最后一个元素`num[k][-1]`，然后对heap进行pop, 同时将pop掉元素所在数组的次最大个插入heap中，直到有N个元素或者堆空了

```go
for len(heap) > 0 && len(res) < N {
    elt = heap.pop()
    res append elt
    
    num = nums[elt.k]
    
    if elt.idx > 0 {
        heap.push(num[elt.idx-1])
    }
}
```



Q2: 给定 K 个数组（可能未排序），请找出所有元素中最大的 N 个，并以降序（或升序）形式返回这 N 个元素构成的数组。



## 字典序排序 lexicographical order

相关题目：lc 31 下一个排序， lc 386  字典序排数， lc 2697 字典序最小回文串

从左到右逐位比较元素大小，若长度不同短者优先

比如1-12字典序: 1,10,11,12,2,3,4,5,6,7,8,9  



如lc 386 返回1-n数字的字典序排序

```go
func lexicalOrder(n int) []int {

	res := make([]int, n)
	num := 1
	for i := 0; i < n; i++ {
		res[i] = num
		if num*10 <= n {
			num = num * 10
		} else {
			for num%10 == 9 || num == n {
				num = num / 10
			}
			num += 1
		}
	}
	return res
}
```

更容易理解，也更抽象更形象的一种思维是递归dfs

```go
func lexicalOrder(n int) []int {
	res := make([]int, 0)

	var dfs func(int)

	dfs = func(start int) {
		if start > n {
			return
		}
		res = append(res, start)
		for i := range 10 {
			dfs(10*start + i)
		}

	}

	for i := 1; i < 10; i++ {
		dfs(i)
	}
	return res
}
```



## n-sum 和二分

两个虽然都有left, right但是需要注意的是，n-sum问题中，找到几个元素，和为n, 中left, right分别是left++, right--这样子变动的，本质上是左右指针，而二分是跳动的，两个不要混淆

两数之和的另一种解法：用hash记录每一个num, 然后遍历，寻找hash map中是否存在元素target-num，同时需要注意先判断hash是否存在，然后更新hash, 否则nums = [2], target = 4的情况也会被判对



## 两个数组的交集

最直观的方法，两个哈希，O(m + n)

```go
func intersection(nums1 []int, nums2 []int) (intersection []int) {
    set1 := map[int]struct{}{}
    for _, v := range nums1 {
        set1[v] = struct{}{}
    }
    set2 := map[int]struct{}{}
    for _, v := range nums2 {
        set2[v] = struct{}{}
    }
    if len(set1) > len(set2) {
        set1, set2 = set2, set1
    }
    for v := range set1 {
        if _, has := set2[v]; has {
            intersection = append(intersection, v)
        }
    }
    return
}


```

另一种方法，根据排序， O(mlog(m) + nlog(n))， 和merge两个数组类似

```go
func intersection(nums1 []int, nums2 []int) []int {
    sort.Ints(nums1)
    sort.Ints(nums2)

    i := 0
    j := 0
    res := make([]int, 0)
    for i < len(nums1) && j < len(nums2) {
        if nums1[i] == nums2[j] {
        	// 注意这里需要对res进行去重，因为nums1[i-1] 和 nums[i]可能相同
            if len(res) == 0 || res[len(res)-1] != nums1[i] {
                res = append(res, nums1[i])
            }

            i += 1
            j += 1
        } else if nums1[i] < nums2[j] {
            i += 1
        } else {
            j += 1
        }
    }
    return res
}
```



## 合并两个有序数组

```go
func merge(nums1 []int, m int, nums2 []int, n int) {
    sorted := make([]int, 0, m+n)
    p1, p2 := 0, 0
    for {
        if p1 == m {
            sorted = append(sorted, nums2[p2:]...)
            break
        }
        if p2 == n {
            sorted = append(sorted, nums1[p1:]...)
            break
        }
        if nums1[p1] < nums2[p2] {
            sorted = append(sorted, nums1[p1])
            p1++
        } else {
            sorted = append(sorted, nums2[p2])
            p2++
        }
    }
 
    
func merge(nums1 []int, m int, nums2 []int, n int) {
    sorted := make([]int, m + n)
    i, j := 0, 0
    
    for k := 0; k < m + n; k++ {
        if i == m {
            sorted[k] = nums2[j]
            j += 1
            continue
        }
        if j == n {
            sorted[k] = nums1[i]
            i += 1
            continue
        }
        if nums1[i] < nums2[j] {
            sorted[k] = nums1[i]
            i += 1
        } else {
            sorted[k] = nums2[j]
            j += 1
        }
    }

    copy(nums1, sorted)
}
    
    
// 更高级的解法，从后往前合并，这样不需要一个中间变量
    
func merge(nums1 []int, m int, nums2 []int, n int) {
	i := m - 1
	j := n - 1
	for k := m + n - 1; k >= 0; k-- {
		if j == -1 || (i >= 0 && nums1[i] >= nums2[j]) {
			nums1[k] = nums1[i]
			i--
		} else {
			nums1[k] = nums2[j]
			j--
		}
	}
}
    
func merge(nums1 []int, m int, nums2 []int, n int) {
    i := m-1
    j := n-1
    // nums2结束的时候直接结束
    for j >= 0 {
        if i >= 0 && nums1[i] >= nums2[j] {
            nums1[k] = nums1[i]
            i--
        } else {
            nums1[k] = nums2[j]
        }
        k--
    }
}
    

```





## 区间的交集/并集



```go

func intersection(b1, b2 []int) []int {
    if b1 == nil || b2 == nil {
        return nil
    }
    low := max(b1[0], b2[0])
    upper := min(b1[1]k b2[1])
    if low > upper {
        return nil
    }
    return []int{low, upper}
}

// 并集假设两个区间有交集
func union(b1, b2 []int) []int {
    low := min(b1[0], b2[0])
    upper := max(b1[1], b2[1])
    
    return []int{low, upper}
}
```





## k bit 遍历



```go
func main() {
	for k, v := 0, 1; k <= 31; k, v = k+1, v<<1 {
		fmt.Println(k, v)
	}

	for k := 0; k <= 31; k++ {
		fmt.Println(k, 1<<k)
	}
}

```





## 前缀和

永远定义pre[0] = 0

pre[i] 表示前i个元素的和, 不包括nums[i]

```
pre[i] = nums[0] + nums[1] + .. + nums[i-1]
```




```go
pre := make([]int, len(nums)+1)
for i := 0; i < len(nums); i++ {
    pre[i+1] = pre[i] + nums[i]
}

```

=> nums[i] = pre[i+1] - pre[i]

```go
for i := 0; i < len(nums); i++ {
    nums[i] = pre[i+1] - pre[i]
}

```

=> sum(l,r)  = pre[r+1] - pre[l]，l, r 是inclusive

nums = 	  [  3,5, 2, 1, 6]
pre_sum = [0,3,8,10,11,17]
idx        0,1,2, 3, 4, 5


数学上来说
$$
pre_i = a_0 + a_1 + a_{i-1} 
$$

$$
pre_n = a_0 + a_1 + a_{n-1}
$$

$$
S_{0,i} = a_0 + a_1 + .. + a_{i} = pre_{i+1}
$$

$$
S_{i,n} = a_i + a_{i+1} +.. + a_{n-1} = pre[n] - pre[i]
$$

$$
S_{i+1,n} = a_{i+1} +.. + a_{n-1} = pre[n] - pre[i+1]
$$





## 单调栈 monotone stack

stack中的元素保留单调递增或递减 （递减stack 底部元素最大）。

用于对所有元素，找左右第一个更大的/更小的



**对于递减栈**，当一个新元素到来时，先与栈顶元素进行比较。

*若比栈顶元素小*，则直接压栈保存；*若比栈顶元素大*，则需要弹出栈顶元素，直到栈空或比栈顶元素小后压栈。

stack [7,4] 遇到8的时候，需要把4, 7 pop出来，然后再插入8

```go

s := make([]int, 0)

for i := 0; i < len(nums); i++ {
    
    // 如果严格递增
    // nums[i] <= nums[s[len(s)-1]]
    // 如果非严格递增
    // nums[i] < nums[s[len(s)-1]]
    for len(s) > 0 && nums[i] xxx nums[s[len(s)-1]] {
        top := s[len(s)-1]
        s = s[:len(s)-1]
        
        // do something here
       
    }
    
    s = append(s, i)
}

```



e.g. next greater element 获得每个元素右边第一个比他大的元素

arr = [2,1,5,3,4]



```go
func nextGreater(a []int) []int {
    ans := make([]int, len(a))
    
    for i := range len(a) {
        ans[i] = -1
    }
    
    stack := []int{} // stack 存 index, 递减栈
    
    for i := 0; i < len(a); i++ {
        
        // 遇到比栈顶更大的，压缩
        // 这个时候遇到的元素，就是stack pop出的元素对应的右边第一个最大值。
        for len(stack) > 0 && a[stack[len(stack)-1]] < a[i] {
            
            j := stack[len(stack)-1]
            stack = stack[:len(stack)-1]
            
            ans[j] = a[i]
            
        }
        
        
        // 下标记入stack
        stack = append(stack, i)
        
    }
}
```





其他题目，比如接雨水，柱状图中最大矩形，巨大矩形面积等等



接雨水



```go
func trap(height []int) int {
    
    s := make([]int, 0)

    area := 0
    for i := 0; i < len(height); i++ {
        for len(s) > 0 && height[i] > height[s[len(s)-1]] {
            top := s[len(s)-1]
            s = s[:len(s)-1]

            if len(s) == 0 {
                break
            }
            left := s[len(s)-1]
            height := min(height[left], height[i]) - height[top]

            // 这里不能是i - top, 因为top和left在索引上不一定是连续的，参考[4,2,0,3,2,5]这个case
            // width := i - top

            width := i - left - 1

            // fmt.Println("left", left, "top", top, "i", i, "area", height * width)
            area += height * width
        }

        s = append(s, i)
    }

    return area
}
```









## 单调队列



滑动窗口的最大值/最小值

a = [1, 3, -1, -3, 5, 3, 6, 7]
k = 3

ans: [3,3,5,5,6,7]



```go
窗口 [l, r] 向右滑动
- 新元素从 back 入队，弹出 back 上破坏单调性的元素
- 当队头元素的下标 < l 时，从 front 弹出（过期）
```

有点类似于单调栈，但是对队头会进行pop front操作



用递减队列， 也是存index, queue[0] 最大，遇到大于队尾的，pop掉队尾元素然后push新元素进队列

```go

func maxSlidingWindow(nums []int, k int) []int {
    ans := make([]int, 0)
    q := make([]int, 0)
    
    for i := 0; i < len(nums); i++ {
        
        // 队头index不在窗口范围内也要去掉
        // 这里窗口返回是[i-k, i]
        if len(q) > 0 && q[0] <= i-k {
            q = q[1:]
        }
        // 遇到大于队尾的，pop掉队尾元素然后push新元素进队列
        for len(q) > 0 && nums[i] > nums[q[len(q)-1]] {
            q = q[:len(q)-1] 
        } 

        q = append(q, i)
        
        // i过k的时候就可以记录ans
        if i >= k-1 {
            ans = append(ans, nums[q[0]])
            
        }
    }
    return ans
}
```





## 快速获取某个子数组的和/最小值/最大值

获取子数组的和可以通过 **前缀和相减获得**

获取子数组的最小值可以通过 **单调栈获得**





## 给定数组，是否有n个/2个元素，满足某种性质

常用解法：hash, 排序+双指针，滑动窗口

比如，两个数的和为target, 使用hash, 可以将复杂度下降至O(n)

```go
for _, num := range nums {
    if set[target-num] {
        return true
    }
    set[num] = true
}
```

n个数的差为4的倍数 => 取模4相同

```go
for _, num := range nums {
    cnt[num % 4]++
    if cnt[num % 4] >= n {
        return true
    }
}
```

两个数的绝对值差小于k，如果用hash复杂度仍未O(n^2)

```go
for _, num := range nums {
    for _, v := range set {
        if abs(num - v) < k {
            return true
        }
    }
}
```

更好的方式是排序O(nlogn)

```go
sort.Ints(nums)
for i := 1; i < len(nums); i++ {
    if nums[i] - nums[i-1] < k {
        return true
    }
}
```

其他的hash, 比如一个数位另一个数的n倍，乘积为target，异或值为xxx等等





## 某个字符串由那个字符串重复多次获得



给定一个字符串，小红想判断它能否由某个更短的非空字符串重复至少两次得到。若可以，输出长度最短的重复段，紧接着输出重复次数；否则原样输出字符串。

```go
func main() {
    var s string
    fmt.Scan(&s)

    pattern := string(s[0])
    j := 0
    for i := 0; i < len(s); i++ {
        if len(pattern) > len(s) / 2 {
            break
        }

        if s[i] != pattern[j] {
            pattern = s[:i+1]
            // pattern = pattern + string(s[i])
            j = 0
            continue
        } else {
            j++
            if j == len(pattern) {
                j = 0
            }
        }

    }
    if len(pattern) > len(s) / 2{
        fmt.Println(s)
    } else {
        fmt.Print(pattern)
        fmt.Println(len(s) / len(pattern))
    }
}
```





## quick select  选择第k个元素



quick sort

```go

func quickSort(nums []int, left, right int) {
    if left > right {
        return
    }
    
    p := partition(nums, left, right)
    
    quickSort(nums, left, p-1)
    quickSort(nums, p+1, right)
    
}

// example
// nums = [5, 2, 8, 1, 3]
// left = 0
// right = 4
// partitioin 后 => [2,1,3,5,8], pivot 3在中间， 左右不保证有序

func partition(nums []int, left, right int ) int {
    pivot := nums[right]
    
    i := left // 已经确认的位置
    
    for j ：= left; j < right; j++ {
        // 把小的放在i的位置，
        if nums[j] < pivot {
            nums[i], nums[j] = nums[j], nums[i]
            i++
        }
    }
    
    // i现在的位置是pivot的位置
    nums[i], nums[right] = nums[right], nums[i]
    
    return i
    
}

// 返回第k个小元素
// 如果是k个大元素，quickSelect(nums, len(nums)-k)
// 也可以写成递归的
func quickSelect(nums []int, k int) int {
    left := 0
    right := len(nums)-1
    for left <= right {
        p := partition(nums, left, right)
        
        if p == k {
            return nums[p] 
        } else if k < p {
            right = p - 1
        } else {
            left = p + 1
        }
        
    }
    
    return -1
}


```





## 快速幂



快速求$x^n$



递归法

```go
func myPow(x float64, n int) float64 {
    
    if n < 0 {
        return 1 / quickMult(x, -n)
    }
    return quickMult(x, n)
}

func quickMult(x float64, n int) float64 {
    if n == 0 {
        return 1
    }

    y := quickMult(x, n / 2)
    
    if n % 2 == 1 {
        return y * y * x 
    } else {
        return y * y
    }
}

```

迭代法

```go
func myPow(x float64, n int) float64 {
    if n < 0 {
        return 1 / quickMulti(x, -n)
    }
    return quickMult(x, n)
}

func quickMult(x float64, n int) float64 {
    ans := 1.0
    for n > 0 {
        if n & 1 == 1 {
            ans = ans * x
        }
        x = x * x
        n = n >> 1
    }
    return ans
}
```



矩阵快速幂，某个matrix ，乘n次的结果，同样类似



```go
func fib(n int) int {
    
    base := [2][2]int {
        {1,1},
        {1,0},
    }
    p := pow(base, n)

    return p[1][0]

}


func multiply(a, b [2][2]int) [2][2]int {
    var c [2][2]int 

    for i := 0; i < 2; i++ {
        for j := 0; j < 2; j++ {
            c[i][j] = a[i][0] * b[0][j] + a[i][1] * b[1][j]
        }
    }
    return c
}

func pow(x [2][2]int, n int) [2][2]int {
    
    ans := [2][2]int{
        {1,0},
        {0,1},
    }

    for n > 0 {
        if n & 1 == 1 {
            ans = multiply(ans, x)
        }
        x = multiply(x,x)
        n = n >> 1
    }

    return ans
}
```

