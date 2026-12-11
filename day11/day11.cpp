//
// Created by spark on 2026. 12. 11..
//
#include <iostream>
#include <regex>
#include <sstream>
#include <vector>
#include <optional>
#include <algorithm>
#include <limits>
using namespace std;
enum class Op { Add, SubFrom };
enum class Cond { None, Less, Greater };
constexpr long long inf = numeric_limits<long long>::max() / 4;
constexpr long long ninf = numeric_limits<long long>::min() / 4;
struct Instruction {
    Op op;
    long long x;
    Cond cond = Cond::None;
    long long y = 0;

    void apply(long long& acc) const {
        if (cond == Cond::Less && !(acc < y)) return;
        if (cond == Cond::Greater && !(acc > y)) return;

        if (op == Op::Add) {
            acc += x;
        } else {
            acc = x - acc;
        }
    }
};

optional<Instruction> parse_line(const string& line) {
    static const regex pattern(
        R"(^\s*acc\s*=\s*(?:acc\s*\+\s*(-?\d+)|(-?\d+)\s*-\s*acc)(?:\s+if\s+acc\s*([<>])\s*(-?\d+))?\s*$)"
    );

    smatch match;
    if (!regex_match(line, match, pattern)) {
        return nullopt;
    }

    Instruction inst{};

    if (match[1].matched) {
        inst.op = Op::Add;
        inst.x = stoll(match[1].str());
    } else {
        inst.op = Op::SubFrom;
        inst.x = stoll(match[2].str());
    }

    if (match[3].matched) {
        inst.cond = (match[3].str() == "<") ? Cond::Less : Cond::Greater;
        inst.y = stoll(match[4].str());
    }

    return inst;
}

vector<Instruction> parse_program(istream& in) {
    vector<Instruction> program;
    string line;
    size_t line_num = 0;

    while (getline(in, line)) {
        ++line_num;
        if (line.find_first_not_of(" \t\r\n") == string::npos) {
            continue; // skip blank lines
        }

        auto inst = parse_line(line);
        
        program.push_back(*inst);
    }

    return program;
}
void P1(const vector<Instruction>& program) {
    long long acc = 2026;
    for (const auto& inst : program) {
        inst.apply(acc);
    }
    cout << acc << endl;
}
struct Interval {
    long long low, high;
};

Interval invert(Interval iv, Instruction inst) {
    if (inst.op == Op::Add) {
        return { iv.low - inst.x, iv.high - inst.x };
    } else {
        return { inst.x - iv.high, inst.x - iv.low };
    }
}

optional<Interval> clip(Interval iv, long long min_val, long long max_val) {
    long long left = max(iv.low, min_val);
    long long right = min(iv.high, max_val);
    if (left <= right) {
        return Interval{ left, right };
    } else {
        return nullopt;
    }
}

vector<Interval> merge(vector<Interval>& intervals) {
    if (intervals.empty()) {
        return {};
    }
    // std::ranges::sort(intervals, {}, &Interval::low); ?? fuckass IDE
    sort(intervals.begin(), intervals.end(), [](const Interval& a, const Interval& b) {
        return a.low < b.low;
    });
    auto result = vector<Interval>{intervals[0]};
    for (size_t i = 1; i < intervals.size(); ++i) {
        auto iv = intervals[i];
        if (iv.low <= result.back().high + 1) {
            result.back().high = max(result.back().high, iv.high);
        } else {
            result.push_back(iv);
        }
    }
    return result;

}

void P2(vector<Instruction>& program) {
    vector<Interval> intervals = { {2026, 2026} };
    reverse(program.begin(), program.end());
    for (auto& inst : program) {
        vector<Interval> next_intervals = {};
        for (auto& iv : intervals) {
            if (inst.cond == Cond::None) {
                next_intervals.push_back(invert(iv, inst));
                continue;
            }
            optional<Interval> did_not_run; // genius variable name btw iv itself must FAIL the condtion so the instruction did not run
            if (inst.cond == Cond::Less) {
                did_not_run = clip(iv, inst.y, inf);
            } else {
                did_not_run = clip(iv, ninf, inst.y);
            }
            if (did_not_run.has_value()) {
                next_intervals.push_back(did_not_run.value());
            }
            // Branch 2 intruction DID run pre must PASS the condition
            auto pre = invert(iv, inst);
            optional<Interval> did_run;
            if (inst.cond == Cond::Less) {
                did_run = clip(pre, ninf, inst.y - 1);
            } else {
                did_run = clip(pre, inst.y + 1, inf);
            }
            if (did_run.has_value()) {
                next_intervals.push_back(did_run.value());
            }
        }
        intervals = merge(next_intervals);
    }
    long long ans = 0;
    for (auto& iv : intervals) {
        ans += (iv.high - iv.low + 1);
    }
    cout << ans << endl;
}

int main() {
    freopen("be.in", "r", stdin);
    auto program = parse_program(cin);
    P1(program);
    P2(program);
}

    // acc = acc + 2^k if acc < -(2^k - 2) for every k in (1...K) would destroy my O(N * KlogK) solution bc K would be 2^N