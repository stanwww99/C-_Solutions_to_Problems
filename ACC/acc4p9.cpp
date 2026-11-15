#include <iostream>
#include <vector>

const int MOD = 998244353;

vector<int> f(int n) {
    vector<int> factorials(n);
    factorials[0] = 1;

    for (int i = 2; i <= n; ++i) {
        factorials[i - 1] = (1LL * factorials[i - 2] * i) % MOD;
    }

    return factorials;
}