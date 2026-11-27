#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, P, M;
    cin >> N >> P >> M;

    vector<vector<int>> DEP(M, vector<int>(N + 1, 0)), ARR(M, vector<int>(N + 1, 0));

    for (int i = 0; i < P; i++) {
        int PREV = 0;
        for (int j = 0; j < M; j++) {
            int X;
            cin >> X;
            if (!X) continue;
            if (PREV && PREV != X) {
                DEP[j - 1][PREV]++;
                ARR[j - 1][X]++;
            }
            PREV = X;
        }
    }

    long long ANS = 0;
    for (int B = 1; B <= N; B++) {
        long long CD = 0, CA = 0, BEST = 0;
        for (int T = 0; T < M; T++) {
            CD += DEP[T][B];
            BEST = max(BEST, CD - CA);
            CA += ARR[T][B];
        }
        ANS += BEST;
    }
    cout << ANS;
}