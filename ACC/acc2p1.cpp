#include <bits/stdc++.h>
#include <iostream>
#include <queue>
#include <vector>

using namespace std;
typedef long long ll;

const int MM = 102;
const long long MOD = 1e9+7;
ll dist[MM][MM][MM];
int N;
void floydWarshall(ll dist[][MM][MM]) {
    for (int k = 0; k < N; k++) {
        for (int i = 0; i < N; i++) {
            for (int j = 0; j < N; j++) {
                if(dist[1][i][k]!=0 && dist[1][k][j]!=0) {
                    if(dist[1][i][j]==0) {
                        dist[1][i][j] = dist[1][i][k]+dist[1][k][j];
                    }else {
                        dist[1][i][j] = min(dist[1][i][j], dist[1][i][k] + dist[1][k][j]);
                    }
                }
            }
        }
    }
    for (int l = 2; l < N; l++) {
        for (int i = 0; i < N; i++) {
            for(int j=0; j < N; j++) {
                dist[l][i][j] = dist[l - 1][i][j];
            }
        }
        for (int k = 0; k < N; k++) {
            for (int i = 0; i < N; i++) {
                for (int j = 0; j < N; j++) {
                    if(dist[l-1][i][k]!=0 && dist[1][k][j]!=0) {
                        if(dist[l][i][j]==0) {
                            dist[l][i][j] = max(dist[l - 1][i][k], dist[1][k][j]);
                        }else{
                            dist[l][i][j] = min(dist[l][i][j], max(dist[l - 1][i][k], dist[1][k][j]));
                        }
                    }
                }
            }
        }
    }
}
int main() {
    cin.sync_with_stdio(0);
    cin.tie(0);
    cin >> N;
    for(int i = 0; i < N; i++) {
        for(int j = 0; j < N; j++) {
            cin >> dist[1][i][j];
        }
    }
    floydWarshall(dist);
    int Q, s, t, d;
    cin >> Q;
    for(int i = 0; i < Q; i++){
        cin >> s >> t >>d;
        cout << dist[d][s-1][t-1] << "\n";
    }
}