//
// Created by spark on 2026. 12. 04..
//
#include <bits/stdc++.h>
using namespace std;

using cd = complex<double>;
const double PI = acos(-1);

void fft(vector<cd>& a, bool invert) {
    int n = a.size();
    for (int i = 1, j = 0; i < n; i++) {
        int bit = n >> 1;
        for (; j & bit; bit >>= 1)
            j ^= bit;
        j ^= bit;
        if (i < j) swap(a[i], a[j]);
    }

    for (int len = 2; len <= n; len <<= 1) {
        double ang = 2 * PI / len * (invert ? -1 : 1);
        cd wlen(cos(ang), sin(ang));
        for (int i = 0; i < n; i += len) {
            cd w(1);
            for (int j = 0; j < len / 2; j++) {
                cd u = a[i + j], v = a[i + j + len / 2] * w;
                a[i + j] = u + v;
                a[i + j + len / 2] = u - v;
                w *= wlen;
            }
        }
    }

    if (invert) {
        for (cd& x : a) x /= n;
    }
}

int Day4HelperFFT(const string& color) {
    int n = color.length();
    if (n <= 1) return 1;

    int sz = 1;
    while (sz < 2 * n) sz <<= 1;

    vector<bool> badDist(n, false);
    const string palette = "roygbv";

    vector<cd> A(sz), B(sz);

    for (char c : palette) {
        fill(A.begin(), A.end(), 0);
        fill(B.begin(), B.end(), 0);

        bool hasC = false, hasOther = false;
        for (int i = 0; i < n; i++) {
            if (color[i] == c) {
                A[i] = 1;
                hasC = true;
            } else if (color[i] != '?') {
                B[n - 1 - i] = 1;
                hasOther = true;
            }
        }
        if (!hasC || !hasOther) continue;

        fft(A, false);
        fft(B, false);
        for (int i = 0; i < sz; i++) A[i] *= B[i];
        fft(A, true);

        for (int d = 1; d < n; d++) {
            if (llround(A[n - 1 + d].real()) > 0) {
                badDist[d] = true;
            }
        }
    }

    for (int period = 1; period <= n; period++) {
        bool ok = true;
        for (int mult = period; mult < n; mult += period) {
            if (badDist[mult]) {
                ok = false;
                break;
            }
        }
        if (ok) return period;
    }
    return n;
}
int calculateCostP1(const vector<string> &colors) {
    int ans = 0;
    for (const auto &color : colors) {
        ans += Day4HelperFFT(color);
    }
    return ans;
}
int calculateCostP2(const string &color) {
    return Day4HelperFFT(color);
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
    return 0;
}