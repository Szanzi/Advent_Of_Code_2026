//
// Created by spark on 2026. 12. 09..
//
#include <bits/stdc++.h>

using namespace std;
int n, m;
// North = 1, South = 2, East = 4, West = 8 can be represented by uint8_t
constexpr uint8_t north = 0b0001;
constexpr uint8_t south = 0b0010;
constexpr uint8_t east = 0b0100;
constexpr uint8_t west = 0b1000;
constexpr uint8_t nofuckingway = 0b1111;
constexpr uint8_t pipe = north | south;
constexpr uint8_t dash = west | east;
constexpr uint8_t F = south | east;
constexpr uint8_t seven = south | west;
constexpr uint8_t L = north | east;
constexpr uint8_t J = north | west;
// Flips lookup North - South, East - West

constexpr uint8_t flip_dir(uint8_t d) {
    if (d == north) return south;
    if (d == south) return north;
    if (d == east)  return west;
    return east;
}

void setup(const vector<string> &grid, int n, int m, vector<uint8_t> &must, vector<uint8_t> &cant) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (grid[i][j] == '#') {
                cant[i * m + j] = nofuckingway;
            }
            if (i == 0) {
                cant[i * m + j] |= north;
            }
            if (i == n - 1) {
                cant[i * m + j] |= south;
            }
            if (j == 0) {
                cant[i * m + j] |= west;
            }
            if (j == m - 1) {
                cant[i * m + j] |= east;
            }
            if (grid[i][j] == '|') {
                must[i * m + j] |= pipe;
                cant[i * m + j] |= (~must[i * m + j] & nofuckingway);
            } else if (grid[i][j] == '-') {
                must[i * m + j] |= dash;
                cant[i * m + j] |= (~must[i * m + j] & nofuckingway);
            } else if (grid[i][j] == 'F') {
                must[i * m + j] |= F;
                cant[i * m + j] |= (~must[i * m + j] & nofuckingway);
            } else if (grid[i][j] == '7') {
                must[i * m + j] |= seven;
                cant[i * m + j] |= (~must[i * m + j] & nofuckingway);
            } else if (grid[i][j] == 'L') {
                must[i * m + j] |= L;
                cant[i * m + j] |= (~must[i * m + j] & nofuckingway);
            } else if (grid[i][j] == 'J') {
                must[i * m + j] |= J;
                cant[i * m + j] |= (~must[i * m + j] & nofuckingway);
            } else if (grid[i][j] == '.') {
                must[i * m + j] = 0;
            }
        }
    }
}
inline bool inside(int i, int j) {
    return i >= 0 && i < n && j >= 0 && j < m;
}

void propagateP1(const vector<string> &grid, vector<uint8_t> &must, vector<uint8_t> &cant, bool changed) {
    while (changed) {
        changed = false;
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                int index = i * m + j;
                const int tempmust = must[index];
                const int tempcant = cant[index];
                int toNorth = i - 1;
                int toSouth = i + 1;
                int toEast = j + 1;
                int toWest = j - 1;
                if (inside(toNorth, j)) {
                    if (must[toNorth * m + j] & (flip_dir(north))) {
                        must[i * m + j] |= north;
                    }
                    if (cant[toNorth * m + j] & (flip_dir(north))) {
                        cant[i * m + j] |= north;
                    }
                }
                if (inside(toSouth, j)) {
                    if (must[toSouth * m + j] & (flip_dir(south))) {
                        must[i * m + j] |= south;
                    }
                    if (cant[toSouth * m + j] & (flip_dir(south))) {
                        cant[i * m + j] |= south;
                    }
                }

                if (inside(i, toEast)) {
                    if (must[i * m + toEast] & (flip_dir(east))) {
                        must[i * m + j] |= east;
                    }
                    if (cant[i * m + toEast] & (flip_dir(east))) {
                        cant[i * m + j] |= east;
                    }
                }

                if (inside(i, toWest)) {
                    if (must[i * m + toWest] & (flip_dir(west))) {
                        must[i * m + j] |= west;
                    }
                    if (cant[i * m + toWest] & (flip_dir(west))) {
                        cant[i * m + j] |= west;
                    }
                }
                if (grid[i][j] != '#') {
                    if (__builtin_popcount(must[index]) == 2) {
                        cant[index] |= (~must[index] & nofuckingway);
                    }
                    if (__builtin_popcount(cant[index]) == 2) {
                        must[index] |= (~cant[index] & nofuckingway);
                    }
                }
                if (tempcant != cant[index] or tempmust != must[index]) {
                    changed = true;
                }
            }
        }
    }
}

void solveP1(const vector<string>& grid) {
    vector<uint8_t> must(n * m, 0);
    vector<uint8_t> cant(n * m, 0);
    setup(grid, n, m, must, cant);
    bool changed = true;
    propagateP1(grid, must, cant, changed);
    constexpr std::array<int64_t, 16> base_time = [] {
        array<int64_t, 16> t{};
        t[pipe]  = 2;   // | (3)
        t[dash]  = 3;   // - (12)
        t[F]     = 5;   // F (6)
        t[seven] = 7;   // 7 (10)
        t[L]     = 11;  // L (5)
        t[J]     = 13;  // J (9)
        return t;
    }();
    int64_t score = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (grid[i][j] == '#') {
                continue;
            }
            if (__builtin_popcount(must[i * m + j]) != 2) {
                continue;
            }
            score += (1 + i + 1000 * j) * base_time[must[i * m + j]];
        }
    }
    cout << score << endl;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
    freopen("be.in", "r", stdin);
    vector<string> grid;
    string line;
    while (getline(cin, line)) {
        grid.push_back(line);
    }
    n = grid.size();
    m = grid[0].size();
    solveP1(grid);
}