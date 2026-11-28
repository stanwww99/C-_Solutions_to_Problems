#include <bits/stdc++.h>
using namespace std;

int N;
vector<vector<vector<long long>>> bit;
unordered_map<int, int> val;

void update(int x, int y, int z, long long delta) {
    for (int i = x; i <= N; i += i & -i)
        for (int j = y; j <= N; j += j & -j)
            for (int k = z; k <= N; k += k & -k)
                bit[i][j][k] += delta;
}

long long query(int x, int y, int z) {
    long long sum = 0;

    for (int i = x; i > 0; i -= i & -i)
        for (int j = y; j > 0; j -= j & -j)
            for (int k = z; k > 0; k -= k & -k)
                sum += bit[i][j][k];

    return sum;
}

long long rangeSum(int x1, int y1, int z1,
                   int x2, int y2, int z2) {
    return query(x2, y2, z2)
         - query(x1 - 1, y2, z2)
         - query(x2, y1 - 1, z2)
         - query(x2, y2, z1 - 1)
         + query(x1 - 1, y1 - 1, z2)
         + query(x1 - 1, y2, z1 - 1)
         + query(x2, y1 - 1, z1 - 1)
         - query(x1 - 1, y1 - 1, z1 - 1);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int Q;
    cin >> N >> Q;

    bit.assign(
        N + 1,
        vector<vector<long long>>(
            N + 1,
            vector<long long>(N + 1, 0)
        )
    );

    long long answer = 0;

    while (Q--) {
        char type;
        cin >> type;

        if (type == 'C') {
            int x, y, z, l;
            cin >> x >> y >> z >> l;

            int key = (x << 16) | (y << 8) | z;

            int old = 0;
            auto it = val.find(key);
            if (it != val.end()) old = it->second;

            long long delta = (long long)l - old;

            if (l == 0)
                val.erase(key);
            else
                val[key] = l;

            update(x, y, z, delta);
        }
        else {
            int x1, y1, z1, x2, y2, z2;
            cin >> x1 >> y1 >> z1 >> x2 >> y2 >> z2;

            answer += rangeSum(
                x1, y1, z1,
                x2, y2, z2
            );
        }
    }

    cout << answer << '\n';
    return 0;
}