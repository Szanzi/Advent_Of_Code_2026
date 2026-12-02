#include <iostream>
#include <string>
#include <unordered_map>
#include <array>

using namespace std;

long long calculateDistanceP1(const string& program) {
    const unordered_map<char, int> colors = {
        {'r', 0}, {'o', 1}, {'y', 2}, {'g', 3}, {'b', 4}, {'v', 5}
    };

    int pos = 0;
    long long total = 0;

    for (char step : program) {
        auto it = colors.find(step);
        if (it == colors.end()) continue;

        int target = it->second;
        int dist = (target - pos + 6) % 6;
        if (dist == 0) dist = 6;

        total += dist;
        pos = target;
    }

    return total;
}
long long calculateDistanceP2(const string& program) {
    const unordered_map<char, int> colors = {
        {'r', 0}, {'o', 1}, {'y', 2}, {'g', 3}, {'b', 4}, {'v', 5}
    };

    array<long long, 6> counts{};
    long long remaining = 0;

    for (char ch : program) {
        auto it = colors.find(ch);
        if (it != colors.end()) {
            counts[it->second]++;
            remaining++;
        }
    }

    int pos = 0;
    long long total = 0;

    while (remaining > 0) {
        for (int dist = 6; dist >= 1; --dist) {
            int target = (pos + dist) % 6;
            if (counts[target] > 0) {
                total += dist + (counts[target] - 1) * 6;
                remaining -= counts[target];
                counts[target] = 0;
                pos = target;
                break;
            }
        }
    }

    return total;
}
int main() {
    string program, chunk;
    freopen("be.in", "rt", stdin);
    while (cin >> chunk) {
        program += chunk;
    }
    cout << calculateDistanceP1(program) << '\n';
    cout << calculateDistanceP2(program) << '\n';
    return 0;
}