#include <bits/stdc++.h>
#define endl '\n'
#define int long long
const int MOD = 998244353;
using namespace std;

const int MAX = 1000000 + 10; // 1e6 + 10
long long fact[MAX], inv_fact[MAX];
bool isPrime(int num) {
    if (num <= 3) return num > 1;
    if (num % 6 != 1 && num % 6 != 5) return false;
    for (int i = 5; i <= sqrt(num); i += 6) {
        if (num % i == 0 || num % (i + 2) == 0) return false;
    }
    return true;
}

long long pow_mod(long long a, long long b) {
    long long res = 1;
    while (b > 0) {
        if (b & 1)
            res = res * a % MOD;
        a = a * a % MOD;
        b >>= 1;
    }
    return res;
}

int mod_inverse(int x) { return pow_mod(x, MOD - 2); } //费马小定理计算模逆元
void precompute() {
    fact[0] = 1;
    for (int i = 1; i < MAX; ++i) {
        fact[i] = fact[i - 1] * i % MOD;
    }
    inv_fact[MAX - 1] = pow_mod(fact[MAX - 1], MOD - 2);
    for (int i = MAX - 2; i >= 0; --i) {
        inv_fact[i] = inv_fact[i + 1] * (i + 1) % MOD;
    }
}

long long comb(int a, int b) {
    if (b < 0 || b > a)
        return 0;
    return fact[a] * inv_fact[b] % MOD * inv_fact[a - b] % MOD;
}

void solve() {
    // comb(n,m);
}

signed main() {
    precompute();
    int T = 1;
    cin >> T;
    while (T--) {
        solve();
    }
    return 0;
}
