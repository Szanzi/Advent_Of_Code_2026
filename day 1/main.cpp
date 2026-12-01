#include <algorithm>
#include <fstream>
#include <iostream>
#include <unordered_map>
#include <utility>
#include <vector>

using namespace std;

int main() {
    ifstream file("be.in");

    unordered_map<long long, int> counts;
    long long id;
    while (file >> id) {
        counts[id]++;
    }

    vector<pair<long long, int>> freq(counts.begin(), counts.end());
    partial_sort(
        freq.begin(),
        freq.begin() + min<size_t>(3, freq.size()),
        freq.end(),
        [](const auto& a, const auto& b) { return a.second < b.second; } // 1 karakter diff a ket szintre
    );

    long long product = 1;
    for (size_t i = 0; i < 3 && i < freq.size(); ++i) {
        product *= freq[i].first;
    }

    cout <<  product << "\n";
    return 0;
}