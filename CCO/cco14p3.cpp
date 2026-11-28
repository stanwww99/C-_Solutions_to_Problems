#include <bits/stdc++.h>
using namespace std;

const int MAXN = 210;
const long long MOD = 1000000007LL;

int N, W, M;
long long dp[MAXN][MAXN][2];            // dp[node][werewolf_count][role]
vector<pair<int,bool>> children[MAXN];  // (child, isAccuse)
bool hasParent[MAXN];

void dfs(int u) {
    // initialize dp for node u alone
    for (int i = 0; i <= W; ++i) {
        dp[u][i][0] = dp[u][i][1] = 0;
    }
    dp[u][0][0] = 1;            // u is civilian, contributes 0 werewolves
    if (W >= 1) dp[u][1][1] = 1; // u is werewolf, contributes 1 werewolf

    // process each child and merge its distribution into u
    for (auto &e : children[u]) {
        int v = e.first;
        bool isAccuse = e.second; // true if edge labeled 'A', false if 'D'
        dfs(v);

        // temporary arrays to hold current dp[u] before merging child v
        static long long cur0[MAXN], cur1[MAXN];
        for (int i = 0; i <= W; ++i) {
            cur0[i] = dp[u][i][0];
            cur1[i] = dp[u][i][1];
            dp[u][i][0] = dp[u][i][1] = 0;
        }

        // convolution: combine counts from cur (u so far) and child v
        for (int total = 0; total <= W; ++total) {
            long long waysCivil = 0; // new dp[u][total][0]
            long long waysWolf  = 0; // new dp[u][total][1]
            for (int k = 0; k <= total; ++k) {
                // k werewolves come from child v, total-k from previous u
                long long leftCivil = cur0[total - k];
                long long leftWolf  = cur1[total - k];
                long long childCivil = dp[v][k][0];
                long long childWolf  = dp[v][k][1];

                // if u is civilian, child can be either role
                waysCivil += leftCivil * ((childCivil + childWolf) % MOD);
                waysCivil %= MOD;

                // if u is werewolf, child's allowed role depends on edge label
                if (isAccuse) {
                    // 'A' means a werewolf never accuses another werewolf:
                    // child must be civilian when parent is werewolf
                    waysWolf += leftWolf * childCivil;
                } else {
                    // 'D' means a werewolf defends another werewolf:
                    // child must be werewolf when parent is werewolf
                    waysWolf += leftWolf * childWolf;
                }
                waysWolf %= MOD;
            }
            dp[u][total][0] = (dp[u][total][0] + waysCivil) % MOD;
            dp[u][total][1] = (dp[u][total][1] + waysWolf) % MOD;
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    if (!(cin >> N >> W >> M)) return 0;

    for (int i = 0; i <= N; ++i) {
        children[i].clear();
        hasParent[i] = false;
    }

    for (int i = 0; i < M; ++i) {
        char c; int x, y;
        cin >> c >> x >> y;
        bool isAccuse = (c == 'A');
        children[x].push_back({y, isAccuse});
        hasParent[y] = true;
    }

    // attach all roots to artificial node 0 with a neutral label (doesn't matter)
    for (int i = 1; i <= N; ++i) {
        if (!hasParent[i]) children[0].push_back({i, false});
    }

    dfs(0);
    cout << dp[0][W][0] % MOD << '\n';
    return 0;
}
