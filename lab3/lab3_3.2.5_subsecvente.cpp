#include <iostream>
#include <vector>
#include <string>
#include <unordered_set>
#include <fstream>

using namespace std;

ifstream fin("subsecvente.in");
ofstream fout("subsecvente.out");

const long long BASE = 131;
const long long MOD = 1e9 + 7;

bool check(vector<string>& strs, int len) {
    if(len == 0) return true;
    unordered_set<long long> first_hashes;
    string& s = strs[0];
    long long h = 0, pw = 1;
    for(int i = 0; i < len; i++) {
        h = (h * BASE + s[i]) % MOD;
        if(i > 0) pw = pw * BASE % MOD;
    }
    first_hashes.insert(h);
    for(int i = len; i < (int)s.size(); i++) {
        h = (h - s[i - len] * pw % MOD + MOD) % MOD;
        h = (h * BASE + s[i]) % MOD;
        first_hashes.insert(h);
    }
    for(int k = 1; k < (int)strs.size(); k++) {
        string& t = strs[k];
        unordered_set<long long> cur;
        long long th = 0;
        for(int i = 0; i < len; i++)
            th = (th * BASE + t[i]) % MOD;
        if(first_hashes.count(th)) cur.insert(th);
        for(int i = len; i < (int)t.size(); i++) {
            th = (th - t[i - len] * pw % MOD + MOD) % MOD;
            th = (th * BASE + t[i]) % MOD;
            if(first_hashes.count(th)) cur.insert(th);
        }
        first_hashes = cur;
        if(first_hashes.empty()) return false;
    }
    return !first_hashes.empty();
}

int main() {
    int n;
    fin >> n;
    vector<string> strs(n);
    int min_len = INT_MAX;
    for(int i = 0; i < n; i++) {
        fin >> strs[i];
        min_len = min(min_len, (int)strs[i].size());
    }
    int lo = 0, hi = min_len, ans = 0;
    while(lo <= hi) {
        int mid = (lo + hi) / 2;
        if(check(strs, mid)) {
            ans = mid;
            lo = mid + 1;
        } else {
            hi = mid - 1;
        }
    }
    fout << ans << '\n';
    return 0;
}
