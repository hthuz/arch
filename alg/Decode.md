# Decode String





## Recursive descent parsing



## Top-Down Parsing



## Bottom-Up Parsing









## 字符串解码

lc 394

https://leetcode.cn/problems/decode-string/description/



输入：s = "3[a]2[bc]"
输出："aaabcbc"





```bash
str -> digits[str]str | alpha str | ϵ
digits -> digits digit | digit
digit -> 0..9
alpha -> a...zA..Z
```







用递归或者栈



递归







