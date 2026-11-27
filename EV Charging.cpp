#include <bits/stdc++.h>
using namespace std;

struct VEH {
    int ID, PR, ARR, CT, MW, RC, RT;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int M, K;
    cin >> M >> K;

    vector<VEH> V(M);
    for (auto &X : V) {
        char C;
        cin >> X.ID >> C >> X.ARR >> X.CT >> X.MW >> X.RC >> X.RT;
        X.PR = string("AFPVN").find(C) + 1;
    }

    vector<int> BUSY(K + 1, 0);
    vector<bool> DONE(M, false);
    vector<int> WAIT;
    int MAXW = 0, LEFT = 0;

    for (int T = 0; T <= 2000; T++) {
        for (int I = 0; I < M; I++)
            if (V[I].RC == -1 && V[I].ARR == T) WAIT.push_back(I);

        for (int I = 0; I < M; I++)
            if (V[I].RC != -1 && V[I].RT == T) {
                DONE[I] = true;
                MAXW = max(MAXW, T - V[I].ARR);
                BUSY[V[I].RC] = T + V[I].CT;
            }

        sort(WAIT.begin(), WAIT.end(), [&](int A, int B) {
            if (V[A].PR != V[B].PR) return V[A].PR < V[B].PR;
            if (V[A].ARR != V[B].ARR) return V[A].ARR < V[B].ARR;
            return V[A].ID < V[B].ID;
        });
        for (int C = 1; C <= K; C++) {
            if (BUSY[C] > T) continue;
            int NEXT = INT_MAX;
            for (int I = 0; I < M; I++)
                if (V[I].RC == C && V[I].RT > T) NEXT = min(NEXT, V[I].RT);
            for (size_t J = 0; J < WAIT.size(); J++) {
                int I = WAIT[J];
                if (T + V[I].CT <= NEXT) {
                    DONE[I] = true;
                    MAXW = max(MAXW, T - V[I].ARR);
                    BUSY[C] = T + V[I].CT;
                    WAIT.erase(WAIT.begin() + J);
                    break;
                }
            }
        }

        vector<int> KEEP;
        for (int I : WAIT) {
            if (V[I].ARR + V[I].MW == T) LEFT++;
            else KEEP.push_back(I);
        }
        WAIT = KEEP;
    }

    cout << MAXW << " " << LEFT;
}