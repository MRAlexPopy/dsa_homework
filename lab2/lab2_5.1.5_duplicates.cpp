#include <iostream>
#include <vector>
#include <string>
#include <fstream>

using namespace std;

ifstream fin("duplicates.in");
ofstream fout("duplicates.out");

int main() {
    int n, k;
    if (!(fin >> n >> k)) return 0;
    string s;
    fin >> s;
    vector<pair<char, int>> st;
    for (char c : s) {
        if (!st.empty() && st.back().first == c) {
            st.back().second++;
            if (st.back().second == k) {
                st.pop_back();
            }
        } else {
            st.push_back({c, 1});
        }
    }
    for (auto p : st) {
        for (int i = 0; i < p.second; i++) {
            fout << p.first;
        }
    }
    fout << '\n';
    return 0;
}