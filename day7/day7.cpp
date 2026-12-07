//
// Created by spark on 2026. 12. 07..
//
#include <bits/stdc++.h>

using namespace std;

//formalis came in handy
regex precise(R"(^([A-Z]+) is at ([+-]?\d+),([+-]?\d+)$)");
regex dist(R"(^([A-Z]+) is ([+-]?\d+),([+-]?\d+) from ([A-Z]+)$)");
regex middle(R"(^([A-Z]+) is between ([A-Z]+) and ([A-Z]+)$)");

enum RuleType { PRECISE, DIST, MIDDLE };

struct Point {
    long long x, y;
};

struct Rule {
    RuleType type;
    long long x, y;
    string targetA;
    string targetB;
};

unordered_map<string, Rule> rules;
unordered_map<string, Point> points;

void parseInput(const vector<string>& lines) {
    smatch m;
    for (const string& line : lines) {
        if (regex_match(line, m, precise)) {
            rules[m[1]] = { PRECISE, stoll(m[2]), stoll(m[3]), "", "" };
        }
        else if (regex_match(line, m, dist)) {
            rules[m[1]] = { DIST, stoll(m[2]), stoll(m[3]), m[4], "" };
        }
        else if (regex_match(line, m, middle)) {
            rules[m[1]] = { MIDDLE, 0, 0, m[2], m[3] };
        }
    }
}

Point getCoordinates(const string& name) {
    if (points.count(name)) {
        return points[name];
    }

    const Rule& r = rules[name];
    Point res;

    if (r.type == PRECISE) {
        res = { r.x, r.y };
    }
    else if (r.type == DIST) {
        Point p = getCoordinates(r.targetA);
        res = { p.x + r.x, p.y + r.y };
    }
    else { // MIDDLE
        Point a = getCoordinates(r.targetA);
        Point b = getCoordinates(r.targetB);
        res = { (a.x + b.x) / 2, (a.y + b.y) / 2 };
    }

    points[name] = res;
    return res;
}

void P1() {
    Point shovel = getCoordinates("SHOVEL");
    cout << shovel.x << "," << shovel.y << "\n";
}

unordered_set<string> visiting;
unordered_set<string> invalid;

bool tryGetCoordinates(const string& name, Point& out) {
    if (points.count(name)) {
        out = points[name];
        return true;
    }
    if (invalid.count(name) || !rules.count(name) || visiting.count(name)) {
        return false;
    }

    visiting.insert(name);
    const Rule& r = rules[name];
    Point res;
    bool ok = true;

    if (r.type == PRECISE) {
        res = { r.x, r.y };
    }
    else if (r.type == DIST) {
        Point p;
        ok = tryGetCoordinates(r.targetA, p);
        if (ok) res = { p.x + r.x, p.y + r.y };
    }
    else { // MIDDLE
        Point a, b;
        ok = tryGetCoordinates(r.targetA, a) && tryGetCoordinates(r.targetB, b);
        if (ok) res = { (a.x + b.x) / 2, (a.y + b.y) / 2 };
    }

    visiting.erase(name);
    if (!ok) {
        invalid.insert(name);
        return false;
    }

    points[name] = res;
    out = res;
    return true;
}

void P2() {
    for (const auto& [name, _] : rules) {
        Point p;
        tryGetCoordinates(name, p);
    }

    unordered_map<long long, int> diag1, diag2;
    for (const auto& [name, p] : points) {
        diag1[p.x - p.y]++;
        diag2[p.x + p.y]++;
    }

    long long bestD1 = 0, bestD2 = 0;
    int maxC1 = 0, maxC2 = 0;
    for (const auto& [d, c] : diag1) {
        if (c > maxC1) { maxC1 = c; bestD1 = d; }
    }
    for (const auto& [d, c] : diag2) {
        if (c > maxC2) { maxC2 = c; bestD2 = d; }
    }

    long long cx = (bestD1 + bestD2) / 2;
    long long cy = (bestD2 - bestD1) / 2;
    cout << "X center: " << cx << "," << cy << "\n";
}

int main() {
    freopen("be.in", "r", stdin);

    vector<string> lines;
    string line;
    while (getline(cin, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        if (!line.empty()) {
            lines.push_back(line);
        }
    }

    parseInput(lines);
    P1();
    P2();

    return 0;
}