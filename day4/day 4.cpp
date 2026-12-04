//
// Created by spark on 2026. 12. 04..
//
#include <bits/stdc++.h>
using namespace std;


int Day4Helper(const string& color) {
    int n = color.length();
    vector<char> buckets;
    for (int period = 1; period <= n; period++) {
        buckets.assign(period, 0);
        bool possible = true;
        for (int i = 0; i < n; i++) {
            if (color[i] != '?') {
                if (buckets[i % period] != 0 && buckets[i % period] != color[i]) {
                    possible = false;
                    break;
                }
                buckets[i % period] = color[i];
            }
        }
        if (possible) {
            return period;
        }
    }
    return n;
}
int calculateCostP1(const vector<string> &colors) {
    int ans = 0;
    for (const auto &color : colors) {
        ans += Day4Helper(color);
    }
    return ans;
}
int calculateCostP2(const string &color) {
    return Day4Helper(color);
}
int main() {
    freopen("be.in", "r", stdin);
    vector<string> colors;
    string color;
    string temp;
    while (cin >> temp) {
        colors.push_back(temp);
        color += temp;
    }
    cout << "P1 ans: " << calculateCostP1(colors) << endl;
    cout << "P2 ans: " << calculateCostP2(color) << endl;
}