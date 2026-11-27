#include <bits/stdc++.h>
using namespace std;

int N, M, B, T;
vector<string> G;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> N >> M >> B >> T;
    G.resize(N);
    for (auto &S : G) cin >> S;

    int SR = 0, SC = 0;
    for (int I = 0; I < N; I++)
        for (int J = 0; J < M; J++)
            if (G[I][J] == 'S') SR = I, SC = J;

    auto ID = [&](int R, int C, int BT, int PK, int SN, int CK, int PR) {
        return ((((((R * M + C) * 21 + BT) * 2 + PK) * 2 + SN) * 41 + CK) * 2 + PR);
    };

    const int INF = 1e9;
    vector<int> DIST(N * M * 21 * 2 * 2 * 41 * 2, INF);

    struct ST { int T, R, C, BT, PK, SN, CK; };
    auto CMP = [](const ST &A, const ST &B2) { return A.T > B2.T; };
    priority_queue<ST, vector<ST>, decltype(CMP)> PQ(CMP);

    DIST[ID(SR, SC, B, 0, 0, 0, 0)] = 0;
    PQ.push({0, SR, SC, B, 0, 0, 0});

    int BEST = INF;
    int DR[4] = {1, -1, 0, 0}, DC[4] = {0, 0, 1, -1};

    auto RELAX = [&](int NT, int R, int C, int BT, int PK, int SN, int CK) {
        int K = ID(R, C, BT, PK, SN, CK, NT & 1);
        if (NT < DIST[K]) {
            DIST[K] = NT;
            PQ.push({NT, R, C, BT, PK, SN, CK});
        }
    };

    while (!PQ.empty()) {
        ST S = PQ.top();
        PQ.pop();
        if (S.T > DIST[ID(S.R, S.C, S.BT, S.PK, S.SN, S.CK, S.T & 1)]) continue;
        if (S.T >= BEST) break;

        if (!S.PK || S.CK + 1 <= T) {
            int NC = S.PK ? S.CK + 1 : 0;
            RELAX(S.T + 1, S.R, S.C, S.BT, S.PK, S.SN, NC);
            if (G[S.R][S.C] == 'C')
                RELAX(S.T + 1, S.R, S.C, B, S.PK, S.SN, NC);
        }

        for (int D = 0; D < 4; D++) {
            int R = S.R + DR[D], C = S.C + DC[D];
            if (R < 0 || R >= N || C < 0 || C >= M) continue;
            char CH = G[R][C];
            if (CH == '#') continue;

            int DUR = 1, COST = 1;
            if (CH == 'W') COST = 2;
            if (CH == 'X') DUR = 2;
            if (COST > S.BT) continue;
            if (CH == 'G' && S.T % 2) continue;
            if (CH == 'W' && S.PK) continue;
            if (CH == 'D' && S.PK && !S.SN) continue;

            int PK = S.PK, SN = S.SN, CK = S.CK;
            if (PK) {
                CK += DUR;
                if (CK > T) continue;
            }
            if (CH == 'P' && !PK) {
                PK = 1;
                CK = 0;
            }
            if (CH == 'H' && S.PK) SN = 1;
            if (CH == 'D' && S.PK) {
                BEST = min(BEST, S.T + DUR);
                continue;
            }
            RELAX(S.T + DUR, R, C, S.BT - COST, PK, SN, CK);
        }
    }

    cout << (BEST == INF ? -1 : BEST);
}