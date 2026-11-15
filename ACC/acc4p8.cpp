#include <iostream>
#include <string>

using namespace std;

long long f(string s) {
    int n = s.size();
    long long dp[4] = {0}; // Array to store counts of subsequences ending at D, M, O, and J

    for (int i = 0; i < n; ++i) {
        if (s[i] == 'J') {
            dp[3] += dp[2];
        } else if (s[i] == 'O') {
            dp[2] += dp[1];
        } else if (s[i] == 'M') {
            dp[1] += dp[0];
        } else if (s[i] == 'D') {
            dp[0] += 1;
        }
    }

    return dp[3]; // Return the count of subsequences ending at 'J'
}