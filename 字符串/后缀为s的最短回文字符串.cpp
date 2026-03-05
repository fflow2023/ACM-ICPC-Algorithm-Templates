/* 基于滚动哈希的最短回文串构造 算法时间复杂度：O(n) 通过比较前后缀哈希值寻找最大回文前缀*/
string shortestPalindrome(string s) {
    int n = s.size();
    int base = 131, mod = 1000000007; // 哈希参数
    int left = 0, right = 0, mul = 1; // 左右哈希值和基数幂
    int best = -1; // 记录最大回文前缀结束位置

    for (int i = 0; i < n; ++i) {
        // 正向哈希：left = left * base + s[i]
        left = ((long long)left * base + s[i]) % mod;
        // 反向哈希：right = right + s[i] * mul 
        right = (right + (long long)mul * s[i]) % mod;
        
        if (left == right) {  // 哈希匹配说明是回文
            best = i;
        }
        mul = (long long)mul * base % mod; // 更新基数幂
    }

    string add = (best == n - 1 ? "" : s.substr(best + 1, n));
    reverse(add.begin(), add.end());
    return add + s;
}