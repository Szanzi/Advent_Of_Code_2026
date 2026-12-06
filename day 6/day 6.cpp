//
// Created by spark on 2026. 12. 06..
//
#include <bits/stdc++.h>

using namespace std;
using Graph = unordered_map<int, set<int>>;

Graph parse() {
    freopen("be.in", "r", stdin);
    Graph graph;
    string line;
    while (getline(cin, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        if (line.empty()) {
            continue;
        }
        size_t dash = line.find('-');
        if (dash == string::npos) {
            continue;
        }
        string node = line.substr(0, dash);
        stringstream neighbors(line.substr(dash + 1));
        string neighbor;
        while (getline(neighbors, neighbor, ',')) {
            if (!neighbor.empty()) {
                graph[stoi(node)].insert(stoi(neighbor));
                graph[stoi(neighbor)].insert(stoi(node));
            }
        }
    }
    return graph;
}
int findP1(const Graph& graph) {
    deque<int> queue;
    for (const auto& [node, neighbors] : graph) {
        if (neighbors.size() < 4) {
            queue.push_back(node);
        }
    }
    set<int> visited(queue.begin(), queue.end());
    int last;
    while (!queue.empty()) {
        last = queue.front();
        queue.pop_front();
        for (const auto& neighbor: graph.at(last)) {
            if (visited.count(neighbor) == 0) {
                visited.insert(neighbor);
                queue.push_back(neighbor);
            }
        }
    }
    return last;
}

struct Point {
    int x, y;
    bool operator==(const Point& p) const {
        return x == p.x && y == p.y;
    }
};
// int manhattan(const Point& a, const Point& b) {
//     return abs(a.x - b.x) + abs(a.y - b.y);
// }
// vector<Point> findP2(const Graph& graph) {
//     unordered_map<int, int> dist;
//     queue<int> q;
//     q.push(2026);
//     dist[2026] = 0;
//     while (!q.empty()) {
//         int curr = q.front();
//         q.pop();
//         if (dist.count(1) && dist.count(2) && dist.count(3)) {
//             break;
//         }
//         for (int next : graph.at(curr)) {
//             if (!dist.count(next)) {
//                 dist[next] = dist[curr] + 1;
//                 q.push(next);
//             }
//         }
//     }
//     Point t1 = {47, 30};
//     Point t2 = {29, 59};
//     Point t3 = {56, 35};
//     int d1 = dist.at(1);
//     int d2 = dist.at(2);
//     int d3 = dist.at(3);
//     vector<Point> matches;
//
//     for (int dx = -d1; dx <= d1; dx++) {
//         int dy = d1 - abs(dx);
//         vector<Point> candidates = {{t1.x + dx, t1.y + dy}};
//         if (dy != 0) {
//             candidates.push_back({t1.x + dx, t1.y - dy});
//         }
//         for (Point p : candidates) {
//             if (manhattan(p, t2) == d2 && manhattan(p, t3) == d3) {
//                 matches.push_back(p);
//             }
//         }
//     }
//     return matches;
// } faaah
unordered_map<int, Point> unfold(const Graph& graph) {
    unordered_map<int, Point> coords;
    unordered_set<int> visited;
    int corner = -1;
    for (const auto& [node, neighbors] : graph) {
        if (neighbors.size() == 2) {
            corner = node;
            break;
        }
    }
    vector<int> prev_row;
    prev_row.push_back(corner);
    visited.insert(corner);
    int curr = *graph.at(corner).begin();
    prev_row.push_back(curr);
    visited.insert(curr);
    while (graph.at(curr).size() > 2) {
        for (int next : graph.at(curr)) {
            if (!visited.count(next) && graph.at(next).size() < 4) {
                curr = next;
                prev_row.push_back(curr);
                visited.insert(curr);
                break;
            }
        }
    }
    int n = prev_row.size();
    for (int i = 0; i < n; i++) {
        coords[prev_row[i]] = {i, 0};
    }
    for (int i = 1; i < n; i++) {
        vector<int> curr_row(n);
        for (int j = 0; j < n; j++) {
            for (int next : graph.at(prev_row[j])) {
                if (!visited.count(next)) {
                    curr_row[j] = next;
                    visited.insert(next);
                    coords[next] = {j, i};
                    break;
                }
            }
        }
        prev_row = move(curr_row);
    }
    return coords;
}
Point transform(Point p, int direction) {
    switch (direction) {
        case 0: return { p.x,  p.y}; // 0
        case 1: return {-p.y,  p.x}; // 90
        case 2: return {-p.x, -p.y}; // 180
        case 3: return { p.y, -p.x}; // 270
        case 4: return {-p.x,  p.y}; // flip + 0
        case 5: return { p.y,  p.x}; // flip + 90
        case 6: return { p.x, -p.y}; // flip + 180
        case 7: return {-p.y, -p.x}; // flip + 270
    }
    return p;
}

Point findP2(const unordered_map<int, Point>& coords) {
    Point t1 = {47, 30};
    Point t2 = {29, 59};
    Point t3 = {56, 35};

    Point p1 = coords.at(1);
    Point p2 = coords.at(2);
    Point p3 = coords.at(3);
    Point p2026 = coords.at(2026);

    for (int dir = 0; dir < 8; dir++) {
        Point r1 = transform(p1, dir);
        int dx = t1.x - r1.x;
        int dy = t1.y - r1.y;

        Point r2 = transform(p2, dir);
        Point r3 = transform(p3, dir);

        if (r2.x + dx == t2.x && r2.y + dy == t2.y &&
            r3.x + dx == t3.x && r3.y + dy == t3.y) {
            Point r2026 = transform(p2026, dir);
            return {r2026.x + dx, r2026.y + dy};
            }
    }

    return {-1, -1};
}

int main() {

    Graph graph = parse();
    cout << findP1(graph) << endl;
    auto coords = unfold(graph);
    auto ans = findP2(coords);
    cout << ans.x << ' ' << ans.y << endl;
    return 0;
}