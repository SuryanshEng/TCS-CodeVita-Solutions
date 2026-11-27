#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);
    int N, H, B;
    cin >> N >> H >> B;
    vector<int> W(H);
    for (int &X : W) cin >> X;
    int S = 1 << H;
    const int INF = 1e9;
    vector<int> COST(S, 0);
    for (int M = 1; M < S; M++)
        for (int j = 0; j < H; j++)
            if (M >> j & 1) COST[M] += W[j];
    vector<int> DP(S * (B + 1), INF), ND;
    DP[0 * (B + 1) + B] = 0;
    for (int p = 0; p < N; p++) {
        char T;
        cin >> T;
        ND.assign(S * (B + 1), INF);
        if (T == 'R') {
            int X;
            cin >> X;
            for (int M = 0; M < S; M++)
                for (int b = 0; b <= B; b++) {
                    int V = DP[M * (B + 1) + b];
                    if (V == INF) continue;
                    int &Y = ND[M * (B + 1) + min(b + X, B)];
                    Y = min(Y, V);
                }
        } else {
            int K;
            cin >> K;
            vector<int> MS(K), BR(K);
            for (int k = 0; k < K; k++) cin >> MS[k] >> BR[k];
            for (int M = 0; M < S; M++)
                for (int b = 0; b <= B; b++) {
                    int V = DP[M * (B + 1) + b];
                    if (V == INF) continue;
                    for (int k = 0; k < K; k++) {
                        if (b < BR[k]) continue;
                        int &Y = ND[MS[k] * (B + 1) + b - BR[k]];
                        Y = min(Y, V + COST[M ^ MS[k]]);
                    }
                }
        }
        DP.swap(ND);
    }
    int ANS = *min_element(DP.begin(), DP.end());
    cout << (ANS >= INF ? -1 : ANS) << "\n";
}