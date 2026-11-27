#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ULL;
struct ST { int P, E, H, L, MK, T; };
int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);
    int R, C, D, M;
    cin >> R >> C >> D >> M;
    vector<string> G(R, string(C, '.'));
    int S = 0, TG = 0;
    int GP[26];
    memset(GP, -1, sizeof GP);
    for (int i = 0; i < R; i++)
        for (int j = 0; j < C; j++) {
            cin >> G[i][j];
            char X = G[i][j];
            if (X == 'S') S = i * C + j;
            if (X == 'T') TG = i * C + j;
            if (X >= 'A' && X <= 'Z' && X != 'S' && X != 'T') GP[X - 'A'] = i * C + j;
        }
    auto CH = [&](int X) { return G[X / C][X % C]; };
    auto GATE = [](char X) { return X >= 'A' && X <= 'Z' && X != 'S' && X != 'T'; };
    int DR[4] = {-1, 1, 0, 0}, DC[4] = {0, 0, -1, 1};
    unordered_set<ULL> V;
    auto KEY = [&](const ST &A) {
        return (ULL)A.P | (ULL)A.H << 8 | (ULL)A.L << 18 | (ULL)A.MK << 22 | (ULL)(A.T % 6) << 46;
    };
    queue<ST> Q;
    ST A0 = {S, S, 0, 0, 0, 0};
    V.insert(KEY(A0));
    Q.push(A0);
    while (!Q.empty()) {
        ST A = Q.front();
        Q.pop();
        if (A.T == M) continue;
        int NT = A.T + 1;
        int Z = (NT - 1) % 6;
        bool ACT = Z >= 2 && Z <= 4;
        for (int d = 0; d < 4; d++) {
            int r = A.P / C + DR[d], c = A.P % C + DC[d];
            if (r < 0 || r >= R || c < 0 || c >= C) continue;
            int NP = r * C + c;
            char X = CH(NP);
            if (X == '#' || NP == A.E) continue;
            int MK = A.MK;
            if (GATE(X) && !(MK >> (X - 'A') & 1)) continue;
            if (X == '!' && ACT) continue;
            bool BAD = false;
            if (X >= 'a' && X <= 'z') {
                MK ^= 1 << (X - 'a');
                if (!(MK >> (X - 'a') & 1) && (GP[X - 'a'] == NP || GP[X - 'a'] == A.E)) BAD = true;
            }
            if (BAD) continue;
            int NE = A.E;
            if (A.L == D) {
                int ED = A.H & 3;
                int er = A.E / C + DR[ED], ec = A.E % C + DC[ED];
                if (er < 0 || er >= R || ec < 0 || ec >= C) continue;
                NE = er * C + ec;
                char Y = CH(NE);
                if (Y == '#' || NE == NP) continue;
                if (GATE(Y) && !(MK >> (Y - 'A') & 1)) continue;
                if (Y == '!' && ACT) continue;
                if (Y >= 'a' && Y <= 'z') {
                    MK ^= 1 << (Y - 'a');
                    if (!(MK >> (Y - 'a') & 1) && (GP[Y - 'a'] == NP || GP[Y - 'a'] == NE)) continue;
                }
            }
            if (NP == TG) {
                cout << NT << "\n";
                return 0;
            }
            ST B;
            B.P = NP; B.E = NE; B.MK = MK; B.T = NT;
            if (A.L == D) { B.H = (A.H >> 2) | (d << (2 * (D - 1))); B.L = D; }
            else { B.H = A.H | (d << (2 * A.L)); B.L = A.L + 1; }
            if (V.insert(KEY(B)).second) Q.push(B);
        }
    }
    cout << -1 << "\n";
}