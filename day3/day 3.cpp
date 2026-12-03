//
// Created by spark on 2026. 12. 03..
//
#include <bits/stdc++.h>

using namespace std;
int ans = 0;
void calcSquaresP1(const vector<string>& grid, int n, int m) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (grid[i][j] == '.') {
                continue;
            }
            int max_d = min(n - 1 - i, m - 1 - j);
            for (int d = 1; d <= max_d; d++) {
                if (grid[i][j + d] == '#' && grid[i + d][j + d] == '#' && grid[i + d][j] == '#') {
                    ans++;
                }
            }
        }
    }
    cout << ans << endl;
}
void calcSquaresP2(const vector<string>& grid, int n, int m) {
    vector<pair<int,int>> trees;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (grid[i][j] == '#') {
                trees.emplace_back(i, j);
            }
        }
    }
    auto has_tree = [&](int r, int c) {
        return r >= 0 && r < n && c >= 0 && c < m && grid[r][c] == '#';
    };
    ans = 0;
    int num_trees = trees.size();
    for (int i = 0; i < num_trees; i++) {
        auto [r1, c1] = trees[i];
        for (int j = i + 1; j < num_trees; j++) {
            auto [r2, c2] = trees[j];
            int dr = r2 - r1;
            int dc = c2 - c1;
            if (dc <= 0) continue;

            int r3 = r2 + dc, c3 = c2 - dr;
            int r4 = r1 + dc, c4 = c1 - dr;
            if (has_tree(r3, c3) && has_tree(r4, c4)) {
                ans++;
            }
        }
    }
    cout << ans << endl;
}

int main() {
    freopen("be.in", "rt", stdin);
    vector<string> grid;
    string line;
    while (cin >> line) {
        grid.push_back(line);
    }
    int ans = 0;
    int n = grid.size();
    int m = grid[0].size();
    calcSquaresP1(grid, n, m);
    calcSquaresP2(grid, n, m);
    return 0;
}
