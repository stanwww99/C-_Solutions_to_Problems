#include <bits/stdc++.h>
using namespace std;

using ll = long long;
const ll NEG = LLONG_MIN / 4;

struct Edge {
    int to;
    ll w;
    Edge(int t=0, ll ww=0): to(t), w(ww) {}
};

int N, Q, LOG;
vector<vector<Edge>> g;
vector<int> depth;
vector<vector<int>> up;
vector<vector<ll>> max1v;
vector<vector<ll>> max2v;
vector<vector<int>> lenv;

void dfs(int u, int p, int d, ll wToParent) {
    up[0][u] = p;
    depth[u] = d;
    if (p == 0) {
        max1v[0][u] = NEG;
        max2v[0][u] = NEG;
        lenv[0][u] = 0;
    } else {
        max1v[0][u] = wToParent;
        max2v[0][u] = NEG;
        lenv[0][u] = 1;
    }
    for (auto &e : g[u]) {
        if (e.to == p) continue;
        dfs(e.to, u, d + 1, e.w);
    }
}

pair<ll,ll> mergeTopTwo(ll a1, ll a2, ll b1, ll b2) {
    // collect candidates (ignore NEG)
    ll cand[4];
    int idx = 0;
    if (a1 != NEG) cand[idx++] = a1;
    if (a2 != NEG) cand[idx++] = a2;
    if (b1 != NEG) cand[idx++] = b1;
    if (b2 != NEG) cand[idx++] = b2;
    ll first = NEG, second = NEG;
    for (int i = 0; i < idx; ++i) {
        ll val = cand[i];
        if (first == NEG) {
            first = val;
        } else if (val > first) {
            second = first;
            first = val;
        } else if (val == first) {
            if (second < val) second = val;
        } else if (second == NEG || val > second) {
            second = val;
        }
    }
    return {first, second};
}

pair<ll,ll> mergeCurrentWithSegment(ll cur1, ll cur2, ll s1, ll s2) {
    return mergeTopTwo(cur1, cur2, s1, s2);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (!(cin >> N)) return 0;
    g.assign(N+1, {});
    for (int i = 0; i < N-1; ++i) {
        int a, b;
        ll w;
        cin >> a >> b >> w;
        g[a].push_back(Edge(b, w));
        g[b].push_back(Edge(a, w));
    }

    LOG = 1;
    while ((1 << LOG) <= N) ++LOG;

    depth.assign(N+1, 0);
    up.assign(LOG, vector<int>(N+1, 0));
    max1v.assign(LOG, vector<ll>(N+1, NEG));
    max2v.assign(LOG, vector<ll>(N+1, NEG));
    lenv.assign(LOG, vector<int>(N+1, 0));

    // root at 1
    dfs(1, 0, 0, NEG);

    // build binary lifting tables
    for (int k = 1; k < LOG; ++k) {
        for (int v = 1; v <= N; ++v) {
            int mid = up[k-1][v];
            if (mid == 0) {
                up[k][v] = 0;
                max1v[k][v] = NEG;
                max2v[k][v] = NEG;
                lenv[k][v] = 0;
            } else {
                up[k][v] = up[k-1][mid];
                lenv[k][v] = lenv[k-1][v] + lenv[k-1][mid];
                auto top = mergeTopTwo(max1v[k-1][v], max2v[k-1][v], max1v[k-1][mid], max2v[k-1][mid]);
                max1v[k][v] = top.first;
                max2v[k][v] = top.second;
            }
        }
    }

    cin >> Q;
    while (Q--) {
        int s, t;
        cin >> s >> t;
        if (s == t) {
            cout << -1 << '\n';
            continue;
        }
        ll cur1 = NEG, cur2 = NEG;
        int totalEdges = 0;
        int u = s, v = t;
        if (depth[u] < depth[v]) swap(u, v);

        int diff = depth[u] - depth[v];
        for (int k = 0; k < LOG; ++k) {
            if ((diff >> k) & 1) {
                auto merged = mergeCurrentWithSegment(cur1, cur2, max1v[k][u], max2v[k][u]);
                cur1 = merged.first; cur2 = merged.second;
                totalEdges += lenv[k][u];
                u = up[k][u];
            }
        }

        if (u == v) {
            if (totalEdges < 2) cout << -1 << '\n';
            else cout << cur2 << '\n';
            continue;
        }

        for (int k = LOG - 1; k >= 0; --k) {
            if (up[k][u] != 0 && up[k][u] != up[k][v]) {
                auto mergedU = mergeCurrentWithSegment(cur1, cur2, max1v[k][u], max2v[k][u]);
                cur1 = mergedU.first; cur2 = mergedU.second;
                totalEdges += lenv[k][u];

                auto mergedV = mergeCurrentWithSegment(cur1, cur2, max1v[k][v], max2v[k][v]);
                cur1 = mergedV.first; cur2 = mergedV.second;
                totalEdges += lenv[k][v];

                u = up[k][u];
                v = up[k][v];
            }
        }

        // include last edges to LCA (k=0)
        auto mergedU = mergeCurrentWithSegment(cur1, cur2, max1v[0][u], max2v[0][u]);
        cur1 = mergedU.first; cur2 = mergedU.second;
        totalEdges += lenv[0][u];

        auto mergedV = mergeCurrentWithSegment(cur1, cur2, max1v[0][v], max2v[0][v]);
        cur1 = mergedV.first; cur2 = mergedV.second;
        totalEdges += lenv[0][v];

        if (totalEdges < 2) cout << -1 << '\n';
        else cout << cur2 << '\n';
    }

    return 0;
}
