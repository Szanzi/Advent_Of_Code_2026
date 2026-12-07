//
// Created by spark on 2026. 12. 07..
//
#include <bits/stdc++.h>

using namespace std;

//formalis came in handy
regex precise(R"(^([A-Z]+) is at ([+-]?\d+),([+-]?\d+)$)");
regex dist(R"(^([A-Z]+) is ([+-]?\d+),([+-]?\d+) from ([A-Z]+)$)");
regex middle(R"(^([A-Z]+) is between ([A-Z]+) and ([A-Z]+)$)");

struct Row {
    map<string, double> coeff;
    double x = 0, y = 0;
};

void eliminate(Row& row, const map<string, Row>& pivots) {
    while (!row.coeff.empty()) {
        string lead = row.coeff.begin()->first;
        double val = row.coeff.begin()->second;

        if (fabs(val) < 1e-9) {
            row.coeff.erase(lead);
            continue;
        }
        auto it = pivots.find(lead);
        if (it == pivots.end()) break;

        const Row& piv = it->second;
        double fac = val / piv.coeff.at(lead);

        for (const auto& [k, v] : piv.coeff) {
            row.coeff[k] -= fac * v;
            if (fabs(row.coeff[k]) < 1e-9) row.coeff.erase(k);
        }
        row.x -= fac * piv.x;
        row.y -= fac * piv.y;
    }
}

void solve(const vector<string>& lines, string search) {
    map<string, Row> pivots;
    smatch m;

    for (const string& line : lines) {
        Row row;
        if (regex_match(line, m, precise)) {
            row.coeff[m[1]] += 1;
            row.x -= stod(m[2]);
            row.y -= stod(m[3]);
        }
        else if (regex_match(line, m, dist)) {
            row.coeff[m[1]] += 1;
            row.coeff[m[4]] -= 1;
            row.x -= stod(m[2]);
            row.y -= stod(m[3]);
        }
        else if (regex_match(line, m, middle)) {
            row.coeff[m[1]] += 2;
            row.coeff[m[2]] -= 1;
            row.coeff[m[3]] -= 1;
        }
        else continue;

        eliminate(row, pivots);
        if (!row.coeff.empty()) {
            pivots[row.coeff.begin()->first] = row;
        }
    }

    Row ans;
    ans.coeff[search] = 1.0;
    eliminate(ans, pivots);

    cout << llround(ans.x) << "," << llround(ans.y) << "\n";

}
void P1(vector<string>& lines) {
    solve(lines, "SHOVEL");
}
void P2(vector<string>& lines) {
    solve(lines, "X");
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
    P1(lines);
    P2(lines);

    return 0;
}