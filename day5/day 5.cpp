//
// Created by spark on 2026. 12. 05..
//
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <set>

using namespace std;

enum class Op { Append, Mul, Div, Replace, Oct, Bksp };

struct Button {
    Op op;
    long long a = 0;
    long long b = 0;
};

Button parse_token(const string& token) {
    string inner = token.substr(1, token.size() - 2);

    if (inner == "oct")  return {Op::Oct};
    if (inner == "bksp") return {Op::Bksp};

    if (inner[0] == '*') return {Op::Mul, stoll(inner.substr(1))};
    if (inner[0] == '/') return {Op::Div, stoll(inner.substr(1))};

    if (auto pos = inner.find("->"); pos != string::npos) {
        long long from = stoll(inner.substr(0, pos));
        long long to   = stoll(inner.substr(pos + 2));
        return {Op::Replace, from, to};
    }

    return {Op::Append, stoll(inner)};
}

vector<Button> parse_buttons(istream& in) {
    vector<Button> buttons;
    string token;
    while (in >> token) {
        buttons.push_back(parse_token(token));
    }
    return buttons;
}
long long applyOp(const Button& btn, const int val) {
    switch (btn.op) {
        case Op::Append: {
            if (val == 0) return btn.a;
            return stoll(to_string(val) + to_string(btn.a));
        }

        case Op::Mul:
            return val * btn.a;

        case Op::Div:
            return val / btn.a; // val >= 0, so integer division floors

        case Op::Replace: {
            string s    = to_string(val);
            string from = to_string(btn.a);
            string to   = to_string(btn.b);

            size_t pos = 0;
            while ((pos = s.find(from, pos)) != string::npos) {
                s.replace(pos, from.size(), to);
                pos += to.size();
            }
            return stoll(s);
        }

        case Op::Oct: {
            ostringstream oss;
            oss << oct << val;
            return stoll(oss.str());
        }

        case Op::Bksp:
            return val / 10;
    }
    return val;
}
int calcP1(const vector<Button>& buttons) {
    set<int> seen = {0};
    set<int> frontier = {0};
    int ans = 0;
    for (int i = 0; i < 3; i++) {
        set<int> next_frontier;
        for (auto value : frontier) {
            for (auto button : buttons) {
                long long new_value = applyOp(button, value);
                // cout << new_value << endl;
                if (seen.find(new_value) == seen.end() && new_value) {
                    seen.insert(new_value);
                    next_frontier.insert(new_value);
                    ans += new_value;
                }
            }
        }
        frontier = next_frontier;
    }
    return ans;
}
int calcP2(const vector<Button>& buttons) {
    set<int> seen = {0};
    set<int> frontier = {0};
    int ans = 0;
    while (!frontier.empty()) {
        set<int> next_frontier;
        for (auto value : frontier) {
            for (auto button : buttons) {
                long long new_value = applyOp(button, value);
                // cout << new_value << endl;
                if (seen.find(new_value) == seen.end() && new_value < 10000) {
                    seen.insert(new_value);
                    next_frontier.insert(new_value);
                    ans += new_value;
                }
            }
        }
        frontier = next_frontier;
    }
    return ans;
}
int main() {
    freopen("be.in", "r", stdin);
    auto buttons = parse_buttons(cin);
    // for (auto button : buttons) {
    //     cout << button.a << ' ' << button.b  << endl;
    // }
    cout << calcP1(buttons) << endl;
    cout << calcP2(buttons) << endl;
}