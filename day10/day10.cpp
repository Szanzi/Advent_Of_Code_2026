//
// Created by spark on 2026. 12. 10..
//

#include <bits/stdc++.h>

using namespace std;
vector<pair<int, int>> shelters;
vector<pair<int, int>> robots;
vector<string> grid;
vector<vector<int>> cost;
int n, m, k;

constexpr int inf = 1e9;
constexpr int dr[] = {-1, 1, 0, 0};
constexpr int dc[] = {0, 0, -1, 1};

void bfs(int id) {
    vector<vector<int>> dist(n , vector<int>(m, -1));
    queue<pair<int, int>> q;

    auto [row, col] = robots[id];
    dist[row][col] = 0;
    q.push(make_pair(row, col));
    while (!q.empty()) {
        auto [r, c] = q.front();
        q.pop();
        for (int d = 0; d < 4; d++) {
            int nr = r + dr[d];
            int nc = c + dc[d];
            if (nr < 0 || nr >= n || nc < 0 || nc >= m) {
                continue;
            }
            if (grid[nr][nc] == '#' || dist[nr][nc] != -1) {
                continue;
            }
            dist[nr][nc] = dist[r][c] + 1;
            q.push(make_pair(nr, nc));
        }
    }
    for (int j = 0; j < k; j++) {
        auto [sr, sc] = shelters[j];
        if (dist[sr][sc] != -1) {
            cost[id][j] = dist[sr][sc];
        }
    }
}
long long hungarian() {
    vector<long long> u(k + 1, 0), v(k + 1, 0);
    vector<int> p(k + 1, 0), way(k + 1, 0);

    for (int i = 1; i <= k; i++) {
        constexpr long long INF = 1e18;
        p[0] = i;
        int j0 = 0;
        vector<long long> minv(k + 1, INF);
        vector<bool> used(k + 1, false);

        do {
            used[j0] = true;
            int i0 = p[j0], j1 = 0;
            long long delta = INF;

            for (int j = 1; j <= k; j++) {
                if (!used[j]) {
                    long long cur = cost[i0 - 1][j - 1] - u[i0] - v[j];
                    if (cur < minv[j]) {
                        minv[j] = cur;
                        way[j] = j0;
                    }
                    if (minv[j] < delta) {
                        delta = minv[j];
                        j1 = j;
                    }
                }
            }

            for (int j = 0; j <= k; j++) {
                if (used[j]) {
                    u[p[j]] += delta;
                    v[j] -= delta;
                } else {
                    minv[j] -= delta;
                }
            }
            j0 = j1;
        } while (p[j0] != 0);

        do {
            int j1 = way[j0];
            p[j0] = p[j1];
            j0 = j1;
        } while (j0);
    }

    return -v[0];
}
long long solve_region() {
    shelters.clear();
    robots.clear();
    n = grid.size();
    m = grid[0].size();
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (grid[i][j] == 'S') {
                shelters.push_back(make_pair(i,j));
            } else if (grid[i][j] == '@') {
                robots.push_back(make_pair(i,j));
            }
        }
    }
    k = robots.size();
    cost.assign(k, vector<int>(k, inf));
    for (int i = 0; i < k; i++) {
        bfs(i);
    }
    return hungarian();
}

struct StateHash {
    size_t operator()(const vector<uint16_t>& v) const {
        size_t h = 0;
        for (uint16_t x : v) {
            h ^= static_cast<size_t>(x) + 0x9e3779b97f4a7c15ULL + (h << 6) + (h >> 2);
        }
        return h;
    }
};

long long solve_regionP2() {
    n = grid.size();
    m = grid[0].size();
    vector<vector<int>> tile_id(n, vector<int>(m, -1));
    vector<pair<int, int>> id_to_src;
    vector<int> start_robots;
    vector<bool> is_shelter;
    for (int r = 0; r < n; r++) {
        for (int c = 0; c < m; c++) {
            if (grid[r][c] == '#') {
                continue;
            }
            int id = id_to_src.size();
            tile_id[r][c] = id;
            id_to_src.push_back(make_pair(r, c));
            is_shelter.push_back(grid[r][c] == 'S');
            if (grid[r][c] == '@') {
                start_robots.push_back(id);
            }
        }
    }
    int V = id_to_src.size();
    k = start_robots.size();
    vector<array<int, 4>> next_pos(V);
    for (int u = 0; u < V; u++) {
        auto [r, c] = id_to_src[u];
        for (int d = 0; d < 4; d++) {
            int nr = r + dr[d];
            int nc = c + dc[d];
            if (nr >= 0 && nr < n && nc >= 0 && nc < m && tile_id[nr][nc] != -1) {
                next_pos[u][d] = tile_id[nr][nc];
            } else {
                next_pos[u][d] = u; // stay
            }
        }
    }

    // Manhattan distance as H would probably be simpler why am i doing ts
    vector<int> dist_to_shelter(V, inf);
    queue<int> q;
    for (int u = 0; u < V; u++) {
        if (is_shelter[u]) {
            dist_to_shelter[u] = 0;
            q.push(u);
        }
    }
    while (!q.empty()) {
        auto u = q.front();
        q.pop();
        for (int d = 0; d < 4; d++) {
            int v = next_pos[u][d];
            if (dist_to_shelter[v] > dist_to_shelter[u] + 1) {
                dist_to_shelter[v] = dist_to_shelter[u] + 1;
                q.push(v);
            }
        }
    }

    using State = vector<uint16_t>;
    State start_state(start_robots.begin(), start_robots.end());

    auto heuristic = [&](const State& s) {
        int h = 0;
        for (int i = 0; i < k; i++) {
            h = max(h, dist_to_shelter[s[i]]);
        }
        return h;
    };

    using Node = tuple<int, int, State>;
    priority_queue<Node, vector<Node>, greater<Node>> pq;
    unordered_map<State, int, StateHash> best_g;

    best_g[start_state] = 0;
    pq.push({heuristic(start_state), 0, start_state});

    while (!pq.empty()) {
        auto [f, g, s] = pq.top();
        pq.pop();

        if (g > best_g[s]) continue;
        if (f == g) return g;

        for (int d = 0; d < 4; d++) {
            State ns(k);
            int nh = 0;
            for (int i = 0; i < k; i++) {
                uint16_t nu = next_pos[s[i]][d];
                ns[i] = nu;
                nh = max(nh, dist_to_shelter[nu]);
            }

            if (ns == s) continue;

            auto it = best_g.find(ns);
            if (it == best_g.end() || g + 1 < it->second) {
                best_g[ns] = g + 1;
                pq.push({g + 1 + nh, g + 1, std::move(ns)});
            }
        }
    }
    return -1;
}
int main() {
    freopen("be.in", "r", stdin);
    string temp;
    long long ansP1 = 1;
    long long ansP2 = 1;
    while(getline(cin, temp)) {
        if (temp.empty()) {
            if (!grid.empty()) {
                ansP1 = ansP1 * solve_region();
                ansP2 = ansP2 * solve_regionP2();
                grid.clear();
            }
        } else {
            grid.push_back(temp);
        }
    }

    if (!grid.empty()) {
        ansP1 *= solve_region();
        ansP2 *= solve_regionP2();
    }
    cout << ansP1 << '\n';
    cout << ansP2;
}