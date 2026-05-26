#include <iostream>
#include <vector>
#include <string>
#include <list>
#include <fstream>

using namespace std;

ifstream fin("strhash.in");
ofstream fout("strhash.out");

const long long BASE = 31;
const long long MOD = 1e9 + 7;

long long hash_str(const string& s) {
    long long h = 0, p = 1;
    for(char c : s) {
        h = (h + (c - 'a' + 1) * p) % MOD;
        p = p * BASE % MOD;
    }
    return h;
}

struct StringHashTable {
    int cap;
    vector<list<string>> buckets;

    StringHashTable() : cap(1024), buckets(1024) {}

    int h(const string& s) {
        return hash_str(s) % cap;
    }

    void insert(const string& s) {
        if(exists(s)) return;
        buckets[h(s)].push_back(s);
    }

    void erase(const string& s) {
        auto& bucket = buckets[h(s)];
        for(auto it = bucket.begin(); it != bucket.end(); it++) {
            if(*it == s) {
                bucket.erase(it);
                return;
            }
        }
    }

    bool exists(const string& s) {
        for(const string& x : buckets[h(s)])
            if(x == s) return true;
        return false;
    }
};

int main() {
    int q;
    fin >> q;
    StringHashTable ht;
    while(q--) {
        string op, s;
        fin >> op >> s;
        if(op == "insert")
            ht.insert(s);
        else if(op == "erase")
            ht.erase(s);
        else if(op == "exists")
            fout << (ht.exists(s) ? "yes" : "no") << '\n';
    }
    return 0;
}
