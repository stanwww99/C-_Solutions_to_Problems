#include <bits/stdc++.h>
using namespace std;

/*
   A 2D prefix-sum helper using Fenwick logic.
   Basically: store points, then later answer
   rectangle queries after some preprocessing.
*/
class Box2D {
    int R, C;
    vector<pair<int,int>> pts;
    vector<pair<pair<int,int>,int>> pref;
    vector<pair<int,int>> qlist;

public:
    Box2D() {}

    Box2D(int r, int c, vector<pair<int,int>> p) {
        R = r;
        C = c;

        // flip coords so prefix queries are easier
        for (auto &x : p) {
            x.first  = R - 1 - x.first;
            x.second = C - 1 - x.second;
        }

        sort(p.begin(), p.end());
        pts = p;
    }

    // add rectangle query
    void add(int x1, int y1, int x2, int y2) {
        // sanity checks
        assert(0 <= x1 && x1 < R);
        assert(0 <= y1 && y1 < C);
        assert(0 <= x2 && x2 < R);
        assert(0 <= y2 && y2 < C);
        assert(x1 <= x2 && y1 <= y2);

        // flip coords
        x1 = R - 1 - x1;
        x2 = R - 1 - x2;
        swap(x1, x2);

        y1 = C - 1 - y1;
        y2 = C - 1 - y2;
        swap(y1, y2);

        // inclusion-exclusion corners
        qlist.push_back({x2, y2});
        if (x1 > 0) qlist.push_back({x1 - 1, y2});
        if (y1 > 0) qlist.push_back({x2, y1 - 1});
        if (x1 > 0 && y1 > 0) qlist.push_back({x1 - 1, y1 - 1});
    }

    // build prefix answers
    void build() {
        vector<vector<int>> rows(R);
        for (auto &q : qlist)
            rows[q.first].push_back(q.second);

        for (int i = 0; i < R; i++) {
            sort(rows[i].begin(), rows[i].end());
            rows[i].erase(unique(rows[i].begin(), rows[i].end()), rows[i].end());
        }

        vector<int> fen(C + 1, 0);

        auto upd = [&](int i) {
            for (++i; i <= C; i += i & -i)
                fen[i]++;
        };

        auto sum = [&](int i) {
            int s = 0;
            for (; i > 0; i -= i & -i)
                s += fen[i];
            return s;
        };

        pref.clear();
        int idx = 0;

        for (int r = 0; r < R; r++) {
            while (idx < (int)pts.size() && pts[idx].first == r) {
                upd(pts[idx].second);
                idx++;
            }
            for (int col : rows[r]) {
                pref.push_back({{r, col}, sum(col + 1)});
            }
        }
    }

    // rectangle query
    int get(int x1, int y1, int x2, int y2) {
        assert(0 <= x1 && x1 < R);
        assert(0 <= y1 && y1 < C);
        assert(0 <= x2 && x2 < R);
        assert(0 <= y2 && y2 < C);
        assert(x1 <= x2 && y1 <= y2);

        // flip coords again
        x1 = R - 1 - x1;
        x2 = R - 1 - x2;
        swap(x1, x2);

        y1 = C - 1 - y1;
        y2 = C - 1 - y2;
        swap(y1, y2);

        auto findv = [&](int X, int Y) {
            auto it = lower_bound(pref.begin(), pref.end(),
                                  make_pair(make_pair(X, Y), -1));
            return it->second;
        };

        int ans = 0;
        ans += findv(x2, y2);
        if (x1 > 0) ans -= findv(x1 - 1, y2);
        if (y1 > 0) ans -= findv(x2, y1 - 1);
        if (x1 > 0 && y1 > 0) ans += findv(x1 - 1, y1 - 1);

        return ans;
    }
};

/*
   A diagonal-mapped version of Box2D.
   This is used for rotated coordinate queries.
*/
class DiagBox {
    int N, M;
    vector<pair<int,int>> pts;
    Box2D box;

public:
    DiagBox(int n, int m, vector<pair<int,int>> p) {
        N = n;
        M = m;
        pts = p;

        vector<pair<int,int>> t;
        t.reserve(p.size());

        // diagonal transform
        for (auto &x : p)
            t.push_back({x.first + M - x.second - 1, x.second});

        box = Box2D(N + M - 1, M, t);
    }

    void add(int x, int y) {
        box.add(x + M - y - 1, y, N + M - 2, M - 1);
    }

    void build() {
        box.build();
    }

    int get(int x, int y) {
        return box.get(x + M - y - 1, y, N + M - 2, M - 1);
    }
};

/*
   Main logic for the problem.
   Takes an array and computes the best shift score.
*/
long long solveArr(vector<int> A) {
    int n = A.size();

    vector<pair<int,int>> pts;
    pts.reserve(3*n);

    for (int i = 0; i < n; i++) {
        pts.push_back({i, A[i]});
        pts.push_back({i, A[i] + n});
        pts.push_back({i, A[i] + 2*n});
    }

    vector<int> B(n), C(n);
    for (int i = 0; i < n; i++)
        B[i] = (A[i] + 1 - i + n) % n;

    for (int i = 0; i < n; i++)
        C[i] = ((i - A[i] + n - 1) / n) * n + A[i];

    vector<vector<int>> bucket(n);
    for (int i = 0; i < n; i++)
        if (B[i] != 0)
            bucket[B[i]].push_back(i);

    long long base = 0;
    vector<int> fen(3*n + 1, 0);

    auto upd = [&](int i) {
        for (++i; i <= 3*n; i += i & -i)
            fen[i]++;
    };

    auto sum = [&](int i) {
        int s = 0;
        for (; i > 0; i -= i & -i)
            s += fen[i];
        return s;
    };

    // initial inversion-like count
    for (int i = n - 1; i >= 0; i--) {
        base += sum(C[i] + n) - sum(C[i]);
        upd(C[i]);
    }

    Box2D box1(n, 3*n, pts);
    DiagBox box2(n, 3*n, pts);

    vector<int> pref(3*n + 1, 0);
    for (auto &p : pts)
        pref[p.second + 1]++;

    for (int i = 1; i <= 3*n; i++)
        pref[i] += pref[i - 1];

    // add all queries
    for (int i = 0; i < n; i++) {
        for (int j : bucket[i]) {
            if (j != n - 1)
                box1.add(j + 1, C[j], n - 1, C[j] + n - 1);

            if (i == 1)
                box2.add(1, 0);
            else
                box2.add(0, i - 2);

            box2.add(C[j] - i - n + 3, C[j] + 1);
            box1.add(j, C[j] + 1, n - 1, C[j] + n);
        }
    }

    box1.build();
    box2.build();

    long long best = 0;
    long long cur = base;

    // evaluate shifts
    for (int i = 0; i < n; i++) {
        for (int j : bucket[i]) {
            int v = 0;

            if (j != n - 1)
                v -= box1.get(j + 1, C[j], n - 1, C[j] + n - 1);

            if (max(0, i - 2) <= C[j] - 1)
                v -= pref[C[j]] - pref[max(0, i - 2)];

            if (i == 1)
                v += box2.get(1, 0);
            else
                v += box2.get(0, i - 2);

            v += box2.get(C[j] - i - n + 3, C[j] + 1);
            v -= box1.get(j, C[j] + 1, n - 1, C[j] + n) - 1;

            cur += v;
        }

        cur += 1LL * bucket[i].size() * (bucket[i].size() - 1);
        best = max(best, cur);
    }

    return 1LL * n * (n - 1) / 2 - best;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, l;
    cin >> n >> l;

    vector<pair<int,int>> A(n), B(n);
    vector<int> bval(n);

    for (int i = 0; i < n; i++) {
        cin >> A[i].first >> bval[i];
        A[i].second = i;
        B[i] = {bval[i], i};
    }

    sort(A.begin(), A.end());
    sort(B.begin(), B.end());

    vector<int> mapped(n);
    for (int i = 0; i < n; i++) {
        int x = bval[A[i].second];
        mapped[i] = lower_bound(B.begin(), B.end(), make_pair(x, -1)) - B.begin();
    }

    cout << solveArr(mapped) << "\n";
}
