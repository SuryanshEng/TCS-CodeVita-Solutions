#include <bits/stdc++.h>
using namespace std;

struct Cell {
    char ch;
    int state;
};

static bool is_alpha(char c) {
    return ('A' <= c && c <= 'Z') || ('a' <= c && c <= 'z');
}

static bool mirror_valid(char c, char& out) {
    static const string self = "AHIMOTUVWXYovwx";
    if (self.find(c) != string::npos) { out = c; return true; }
    if (c == 'b') { out = 'd'; return true; }
    if (c == 'd') { out = 'b'; return true; }
    if (c == 'p') { out = 'q'; return true; }
    if (c == 'q') { out = 'p'; return true; }
    return false;
}

static bool water_valid(char c, char& out) {
    static const string self = "BCDEHIOXox";
    if (self.find(c) != string::npos) { out = c; return true; }
    if (c == 'P' || c == 'p') { out = 'b'; return true; }
    if (c == 'b') { out = 'P'; return true; }
    if (c == 'd') { out = 'q'; return true; }
    if (c == 'M') { out = 'W'; return true; }
    if (c == 'W') { out = 'M'; return true; }
    return false;
}

static Cell apply_mirror(Cell cur) {
    if (cur.state == 0) {
        char nxt;
        if (mirror_valid(cur.ch, nxt)) return {nxt, 0};
        return {cur.ch, 1};
    }
    if (cur.state == 1) {
        return {cur.ch, 0};
    }
    if (cur.state == 2) {
        char nxt;
        if (mirror_valid(cur.ch, nxt)) return {nxt, 2};
        return {cur.ch, 3};
    }
    return {cur.ch, 2};
}

static Cell apply_water(Cell cur) {
    if (cur.state == 0) {
        char nxt;
        if (water_valid(cur.ch, nxt)) return {nxt, 0};
        return {cur.ch, 2};
    }
    if (cur.state == 2) {
        return {cur.ch, 0};
    }
    if (cur.state == 1) {
        char nxt;
        if (water_valid(cur.ch, nxt)) return {nxt, 1};
        return {cur.ch, 3};
    }
    return {cur.ch, 1};
}

static int matrix_rank(vector<vector<double>>& a) {
    int n = (int)a.size();
    if (n == 0) return 0;
    int m = (int)a[0].size();
    int rank = 0;
    const double eps = 1e-9;

    for (int col = 0; col < m && rank < n; ++col) {
        int piv = -1;
        double best = eps;
        for (int row = rank; row < n; ++row) {
            double val = fabs(a[row][col]);
            if (val > best) {
                best = val;
                piv = row;
            }
        }
        if (piv == -1) continue;
        swap(a[rank], a[piv]);
        double div = a[rank][col];
        for (int j = col; j < m; ++j) a[rank][j] /= div;
        for (int row = 0; row < n; ++row) {
            if (row != rank && fabs(a[row][col]) > eps) {
                double factor = a[row][col];
                for (int j = col; j < m; ++j) a[row][j] -= factor * a[rank][j];
            }
        }
        ++rank;
    }
    return rank;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int R, C;
    if (!(cin >> R >> C)) return 0;

    vector<vector<Cell>> grid(R, vector<Cell>(C));
    for (int i = 0; i < R; ++i) {
        for (int j = 0; j < C; ++j) {
            string tok;
            cin >> tok;
            if (tok.size() != 1 || !is_alpha(tok[0])) {
                cout << -1 << '\n';
                return 0;
            }
            grid[i][j] = {tok[0], 0};
        }
    }

    int K;
    cin >> K;

    for (int step = 1; step <= K; ++step) {
        int op = ((step - 1) % 4) + 1;
        int r = (int)grid.size(), c = (int)grid[0].size();

        if (op == 1) {
            for (int i = 0; i < r; ++i) {
                for (int j = c - 1; j >= 0; --j) {
                    grid[i].push_back(apply_mirror(grid[i][j]));
                }
            }
        } else if (op == 2) {
            for (int i = r - 1; i >= 0; --i) {
                vector<Cell> nr(c);
                for (int j = 0; j < c; ++j) nr[j] = apply_water(grid[i][j]);
                grid.push_back(move(nr));
            }
        } else if (op == 3) {
            for (int i = 0; i < r; ++i) {
                vector<Cell> nr;
                nr.reserve(2 * c);
                for (int j = c - 1; j >= 0; --j) nr.push_back(apply_mirror(grid[i][j]));
                nr.insert(nr.end(), grid[i].begin(), grid[i].end());
                grid[i] = move(nr);
            }
        } else {
            vector<vector<Cell>> top;
            top.reserve(r);
            for (int i = r - 1; i >= 0; --i) {
                vector<Cell> nr(c);
                for (int j = 0; j < c; ++j) nr[j] = apply_water(grid[i][j]);
                top.push_back(move(nr));
            }
            top.insert(top.end(), grid.begin(), grid.end());
            grid = move(top);
        }
    }

    int final_r = (int)grid.size(), final_c = (int)grid[0].size();
    vector<vector<double>> bin_mat(final_r, vector<double>(final_c, 0.0));
    for (int i = 0; i < final_r; ++i) {
        for (int j = 0; j < final_c; ++j) {
            bin_mat[i][j] = (grid[i][j].state == 0) ? 0.0 : 1.0;
        }
    }

    cout << matrix_rank(bin_mat) << '\n';
    return 0;
}