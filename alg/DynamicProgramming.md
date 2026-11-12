
# Dynamic Programming


## Minimum path sum

The most basic template for traversing a 2D dp array
Leetcode 64, given a grid, find a way with minimum sum of values, by only going down or going right

e.g.
If grid is
1 3 1
1 5 1
4 2 1

Then dp array is

1 4 5
2 7 6
6 8 7

dp(i,j) = minimum sum of values by going to position (i,j)

dp(i,j) = min(dp(i-1,j), dp(i, j-1)) + val(i,j)

```go
func minPathSum(grid [][]int) int {
    height := len(grid)
    width := len(grid[0])
    dp := make([][]int, height)
    for i := range height {
        dp[i] = make([]int, width)
    }
    // initialize
    dp[0][0] = grid[0][0]
    for i := 1; i < width; i++{
        dp[0][i] = dp[0][i-1] + grid[0][i]
    }
    for i := 1; i < height; i++ {
        dp[i][0] = dp[i-1][0] + grid[i][0]
    }
    
    // dp
    for i := 1; i < height; i++ {
        for j := 1; j < width; j++ {
            dp[i][j] = min(dp[i-1][j], dp[i][j-1]) + grid[i][j]
        }
    }
    return dp[height-1][width-1]
    
}
```



## MaxSubArray

max sum of a continuous array
The naive approch is list all subarrays and compute the largest one.
It's equilavent to list a dp(start, end), which records sum of array(start, end), and then find the best one

```go
func maxSubArray(nums []int) int {
    res := nums[0]
    for i := range len(nums) {
        for j := i; j < len(nums); j++ {
            s := 0
            for k := i; k <= j; k++ {
                s += nums[k]
            }
            res = max(s, res)
        }
    }
    return res
}
```

A more wise way is to define dp(n) as maxSubArraySum with n as tail of subarray

then, dp(n) =
dp(n-1) + nums(n) if include subarraySum from previous
or nums(n) if start a new head,
depending on which one is larger


And result is max(dp)

```go
func maxSubArray(nums []int) int {
    n := len(nums)
    m := nums[0]
    dp := make([]int, n)
    dp[0] = nums[0]
    for i := 1; i < n; i++ {
        dp[i] = max(nums[i] + dp[i-1], nums[i]) 
        m = max(m, dp[i])
    }
    return m
}

// remove array
func maxSubArray(nums []int) int {
    prev := nums[0]
    res := nums[0]
    for i := 1; i < len(nums); i++ {
        cur := max(nums[i] + prev, nums[i])
        res = max(res, cur)
        prev = cur
    }
    return res
}

// remove prev and cur
func maxSubArray(nums []int) int {
    sum := nums[0]
    res := nums[0]
    for i := 1; i < len(nums); i++ {
        sum = max(nums[i] + sum, nums[i])
        res = max(res, sum)
    }
    return res
}

```

## longestPalindrome

-  the following solution is not working quite well

dp(i,j) is denoted as the length of longest palindrome substring of string s(i..j) 
(for all substrings of s(i,j), its longest palindrome length is dp(i,j))

Then
if s(i) == s(j) && s(i+1,j-1) is palindrome
dp(i,j) = dp(i+1, j-1) + 2
else 
dp(i,j) = max(dp(i+1, j-1), dp(i, j-1), dp(i+1, j))

Initial condition: 
all dp(i,i) = 1 
all dp(i, i+1) = 2 if s(i) == s(i+1) else 1



- a better method is the following

dp[i,j]: if s[i:j] is a palindrome

the keep a global variable and record the longest one

```go
func longestPalindrome(s string) string {
    dp := make([][]bool, len(s))

    for i := range dp {
        dp[i] = make([]bool, len(s))
    }
    for i := range len(dp) {
        dp[i][i] = true
    }
    res := s[0:1]

    for i := len(s) - 2; i >= 0; i-- {
        for j := i + 1; j < len(s); j++ {
            if s[i] == s[j] {
                if dp[i+1][j-1] {
                    dp[i][j] = true
                }
                if j == i + 1 {
                    dp[i][j] = true
                }
            }
            if dp[i][j] && j - i + 1 >= len(res) {
                res = s[i:j+1]   
            }
        }
    }
    return string(res)
}


or 

func longestPalindrome(s string) string {
    dp := make([][]bool, len(s))

    for i := range dp {
        dp[i] = make([]bool, len(s))
    }

    res := ""

    for i := len(s) - 1; i >= 0; i-- {
        for j := i; j < len(s); j++ {
            if s[i] == s[j] {
                if i + 1 < len(s) && j - 1 >= 0 && dp[i+1][j-1] {
                    dp[i][j] = true
                }
                if j == i + 1 {
                    dp[i][j] = true
                }
                if i == j {
                    dp[i][j] = true
                }
            }
            if dp[i][j] && j - i + 1 >= len(res) {
                res = s[i:j+1]   
            }
        }
    }
    return res
}



```




## maxProfit

leetcode 121
Given prices, buying at day i and selling at day j, find out maxprofit prices(j) - prices(i)
define dp(i) as max profit of selling at day i, answer is max(dp)
dp(i) = dp(i-1) - prices(i-1) + prices(i) if keep the same buying date
else dp(i) = 0 if choose new buying date

```go

func maxProfit(prices []int) int {
	prev := 0
    res := 0
	for i := 1; i < len(prices); i++ {
        cur := max(0, prev-prices[i-1] + prices[i])
        res = max(res, cur)
        prev = cur
	}

	return res
}
```


In a more abstract way
```go

func maxProfit(prices []int) int {
    profit := 0
    res := 0
	for i := 1; i < len(prices); i++ {
        profit = max(0, profit - prices[i-1] + prices[i])
        res = max(res, profit)
	}
	return res
}
```

prices := (8,5,6,4,9)
delta = (-3,1,-2,5)

This is actually equilvaent/similar to computing maxsubArray sum of delta, 

if dp(i) = max(dp(i-1), dp(i-1) - prices(i-1) + prices(i)), it becomes leetcode 122.  
Max profit by holding at most one stock
dp(i) = max(dp(i-1), dp(i-1) + delta(i))



max(dp[i-1], dp[i-1]  - prices[i-1] + prices[i]) => 这个其实不太标准，很让人迷惑， 更标准的应该是用第i天持有股票的最大收益和第i的不持有股票的最大收益来表示。

## Jumping game

给定一个长度为 `n` 的 **0 索引**整数数组 `nums`。初始位置在下标 0。

每个元素 `nums[i]` 表示从索引 `i` 向后跳转的最大长度。换句话说，如果你在索引 `i` 处，你可以跳转到任意 `(i + j)` 处：

- `0 <= j <= nums[i]` 且
- `i + j < n`

返回到达 `n - 1` 的最小跳跃次数。测试用例保证可以到达 `n - 1`。



e.g. given `nums = [2,3,1,1,4]`, return 2

```go
func jump(nums []int) int {
    dp := make([]int, len(nums))
 	
    for i := 1; i < len(nums); i++ {
        min_val := len(nums)
        for j := 0; j < i; j++ {
            if nums[j] + j >= i {
                min_val = min(min_val, dp[j] + 1)
            }
        }
        dp[i] = min_val
    }
    return dp[len(nums)-1]
}
```

以上方法复杂度仍会达到`O(n^2)`



A better method

记录能达到的最远边界, 贪心

```go
func jump(nums []int) int {
    farthest := 0
    cur_position := 0
    steps := 0
    // 最后一个位置不需要
    for i := 0; i < len(nums)-1; i++ {
        farthest = max(farthest, nums[i] + i)
        // 只有在你到达你当前能跳到最远的地方时，你才跳
        if cur_position == i {
            steps++
            // 你跳到了你现在能到达的最远的地方
            cur_position = farthest
        }
    }
    return steps
}
```



## Longest Increasing Subsequence (LIS)

define dp[i]: longest increasing subsequence with nums[i] being the end

then answer is max(dp)



```go
func lengthOfLIS(nums []int) int {
    dp := make([]int, len(nums))
    ans := 1
    for i := range dp {
        dp[i] = 1
    }
    
    for i := 1; i < len(nums); i++ {
        for j := 0; j < i; j++ {
            if nums[i] > nums[j] {
                dp[i] = max(dp[i], dp[j] + 1)
            }
        }
        ans = max(ans, dp[i])
    }
    return ans
    
}
```





## Coin Exchange

e.g. coins = [1,2,5], amount = 11

answer: 11

5 + 5 + 1



dp[i]: 组成金额i所需要的最小coin数量

```go
func coinChange(coins []int, amount int) int {
    dp := make([]int, amount + 1)
    for i := range dp {
        dp[i] = amount + 1
    }
    for _, c := range coins {
        dp[c] = 1
    }
    
    for i := 1; i <= amount; i++ {
        for _, c := range coins {
            if i - c >= 0 {
                dp[i] = min(dp[i], dp[i-c] + 1)
            }
        }
    }
    if dp[amount] == amount + 1 {
        return -1
    } else {
        return dp[amount]
    }
}
```





## Editing Distance

将word1转化为word2所需要的最少操作数，操作包括：插入字符，删除字符，替换字符

e.g. horse => ros 需要三步

horse => rorose

rorse => rose

rose => ros



dp表

dp(i)(j) 把word1(j) 变成 word2(i) 所需要的最小操作数

if same, min{ dp(i-1)(j) + 1, dp(i)(j-1) + 1,  dp(i-1)(j-1) }

else min( dp(i-1)(j), dp(i)(j-1), dp(i-1)(j-1) } + 1

|      | _    | h    | o    | r    | s    | e    |
| ---- | ---- | ---- | ---- | ---- | ---- | ---- |
| _    | 0    | 1    | 2    | 3    | 4    | 5    |
| r    | 1    | 1    | 2    | 2    | 3    | 4    |
| o    | 2    | 2    | 1    | 2    | 3    | 4    |
| s    | 3    | 3    | 2    | 2    | 2    | 3    |



## 将数组分割为 m 段，求...  类分割数组

这类题目可以用动归解决

例子， leetcode 410

将长度为n的数组，分割成k份，要求这k份。。。

dp(i)(j) 将数组前i个分给为j段的。。。

答案就是dp(n)(k)

 => 分成k个，和分k次，是不一样的

```go
func splitArray(nums []int, k int) int {

	n := len(nums)
	dp := make([][]int, n)
	presum := make([]int, n)
	presum[0] = nums[0]
	for i := 1; i < n; i++ {
		presum[i] = presum[i-1] + nums[i]
	}

	for i := 0; i < n; i++ {
		dp[i] = make([]int, k+1)
		for j := range k + 1 {
			dp[i][j] = math.MaxInt32
		}
		dp[i][1] = presum[i]
	}

	for i := 1; i < n; i++ {
		for j := 2; j <= min(k, i+1); j++ {
			for p := 0; p < i; p++ {
				dp[i][j] = min(dp[i][j], max(dp[p][j-1], presum[i]-presum[p]))
			}
		}
	}

	return dp[n-1][k]

}

```







## 背包问题

knappack problem

一些子集问题可以用这个方法解

给定一组物品，每种物品都有自己的重量和价格，在限定的总重量内，我们如何选择，才能使得物品的总价格最高



### 01 背包

一共有N件物品，第i（i从0开始）件物品的重量为w[i]，价值为v[i]。在总重量不超过背包承载上限W的情况下，能够装入背包的最大价值是多少



最直接的，暴力解法

```go

func bag(w []int, v []int, W) {
	
    ans := 0
    value := 0
    weight := 0
    var dfs func(i int)
    dfs = func(i int) {
        if i == len(v) {
            return
        }
    	// not include item i
        dfs(i + 1)
        
        // include item i
        if weight + w[i] <= W {
            weight += w[i]
            value += v[i]
            ans = max(ans, value)
            
            dfs(i+1)
            weight -= w[i]
            value -= v[i]
        }
    }
    dfs(0)
    return ans
}

// 本质上DFS的状态是dfs(i, weight), 前i个用了weight时的最大价值
// dfs(i, weight) = max of 
//   	dfs(i+1, weight) // not take
//  	dfs(i+1, weight + w[i]) + v[i]

```



因此改用动态规划

```go
func bag(w []int, v []int, W int) {
	// dp[i][j] 前i个 item, 最大限重j的最大价值
    dp := make([][]int, len(v))
    for i := range len(v) {
        dp[i] = make([]int, W + 1)
    }
    for j := 0; j <= W; j++ {
        if w[0] <= j {
            dp[0][j] = v[0]
        }
    }
    
    for i := 1; i < len(w); i++ {
        for j := 0; j <= W; j++ {
            // do not take item i
            dp[i][j] = dp[i-1][j]
            // take item i
            if w[i] <= j { 	
                dp[i][j] = max(dp[i][j], dp[i-1][j-w[i]] + v[i])
            }
        }
    }
    
    return dp[len(v)-1][W]
}
```



利用滚动数组（每一行的计算，只和上一行有关），改成一维数组

```go
func bag(w []int, v []int, w int) {
    // dp[j] 最大限制重量为j的最大价值
    dp := make([]int, W + 1)
    dp[0] = 0
    
    for i := 0; i < len(w); i++ {
        
        // 这里需要改成倒序遍历, 这里同个物品可能被用多次
        for j := 0; j <= W; j++ {
            // dp[j] = dp[j]
            if w[i] <= j {
                dp[j] = max(dp[j],dp[j-w[i]] + v[i])
            }
        }
        // correct version， 这里计算的时候，max(dp)里的dp[j]还是上一轮的状态
        for j := W; j >= 0; j++ {
            if w[i] <= j {
                dp[j] = max(dp[j], dp[j-w[i]] + v[i])
            }
        }
        
    }

    
}
```





### 完全背包

每个item可以被拿无数次



```go
    for i := 1; i < len(w); i++ {
        for j := 0; j <= W; j++ {
            // do not take item i
            dp[i][j] = dp[i-1][j]
            // take item i
            if w[i] <= j { 	
                // 区别在这，这里选取的是dp[i][j-w[i]] 而不是dp[i-1][j-w[i]], 表示这个物品可以重复选
                // 如果是一维数组，就是正向遍历weight
                dp[i][j] = max(dp[i][j], dp[i][j-w[i]] + v[i])
            }
        }
    }
```



### 多重背包

每个item可以被拿k次



背包问题拓展：

[416. 分割等和子集](https://leetcode.cn/problems/partition-equal-subset-sum/), 拾取一些数，使其和为s / 2

[1049. 最后一块石头的重量 II](https://leetcode.cn/problems/last-stone-weight-ii/) 这个很抽象，本质上就是每个石头有+或者-号，所有加起来后的最小值是啥

[474. 一和零](https://leetcode.cn/problems/ones-and-zeroes/)

[494. 目标和](https://leetcode.cn/problems/target-sum/)

```go
func findTargetSumWays(nums []int, target int) int {
    s := 0
    for _, num := range nums {
        s += num
    }

    if target > s || target < -s {
        return 0
    }

    dp := make([][]int, len(nums))
    for i := range nums {
        dp[i] = make([]int, 2*s+1)
    }

    // 第一个数
    dp[0][s+nums[0]]++
    dp[0][s-nums[0]]++

    for i := 1; i < len(nums); i++ {
        for j := 0; j <= 2*s; j++ {

            // + nums[i]
            if j-nums[i] >= 0 {
                dp[i][j] += dp[i-1][j-nums[i]]
            }

            // - nums[i]
            if j+nums[i] <= 2*s {
                dp[i][j] += dp[i-1][j+nums[i]]
            }
        }
    }

    return dp[len(nums)-1][s+target]
}
```



更标准的解法

```
nums 分成两组：
P = 被加号的数
N = 被减号的数

sum(P) - sum(N) = target
sum(P) + sum(N) = sum

2 sum(P) = target + s

sum(P) = (target + s) / 2

=> 选取一些数，使其和为(target + s) / 2, 
dp[j], 选取一些数，使其和为j的方案数
```



