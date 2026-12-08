//
// Created by spark on 2026. 12. 08..
//
#include <bits/stdc++.h>

using namespace std;

const string seed = "snfmqphd";
long long start = 1679;
const int length = 16;
// const string seed = "abcde";
// const int start = 60;
// const int length = 8;
// L_n = L0 + N(N + 1) / 2
// N^2 + N - 2R = 0  =>  N = ceil((-1 + sqrt(8R + 1)) / 2) is the step that added the needed character
// Step N appends positions [N ... 2N - 1] of the current string in reverse, so if this character is
// the k-th character added in step N (where k = pos - (L0 + (N - 1) * N / 2)), it came from position 2 * N - k
// Repeating this until pos <= seed.size() gives the position of the character in the original seed
// Might be some fun modulo stuff to discover after i slept a little 10^14 is crazy.

char getCharacter(long long position) {
    int L0 = seed.length();
    while (position > L0) {
        long long remaining = position - L0;
        long long n = (static_cast<long long>(sqrt(8.0L * remaining - 7.0L)) + 1) / 2;
        long long previous_len = L0 + (n - 1) * n / 2;
        long long k = position - previous_len;
        position = 2 * n - k;
    }
    return seed[position - 1];
}

void P1() {
    string ans;
    for (int i = 0; i < length; i++) {
        ans += getCharacter(start + i);
    }
    cout << ans << endl;
}

void P2() {
    string ans;
    start += 100000000000000;
    for (long long i = 0; i < length; i++) {
        ans += getCharacter(start + i);
    }
    cout << ans << endl;
}

int main() {
    P1();
    P2();
    return 0;
}