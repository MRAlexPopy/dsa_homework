#include <iostream>
#include <vector>
#include <list>
#include <fstream>

using namespace std;

ifstream fin("hash.in");
ofstream fout("hash.out");

struct HashTable {
    int sz;
    int cap;
    vector<list<int>> buckets;

    HashTable() : sz(0), cap(8), buckets(8) {}

    int h(int x) {
        return ((x % cap) + cap) % cap;
    }

    void resize() {
        cap *= 2;
        vector<list<int>> new_buckets(cap);
        for(auto& bucket : buckets)
            for(int x : bucket)
                new_buckets[((x % cap) + cap) % cap].push_back(x);
        buckets = new_buckets;
    }

    void insert(int x) {
        if(exists(x)) return;
        if(sz >= cap * 3 / 4)
            resize();
        buckets[h(x)].push_back(x);
        sz++;
    }

    void erase(int x) {
        auto& bucket = buckets[h(x)];
        for(auto it = bucket.begin(); it != bucket.end(); it++) {
            if(*it == x) {
                bucket.erase(it);
                sz--;
                return;
            }
        }
    }

    bool exists(int x) {
        for(int v : buckets[h(x)])
            if(v == x) return true;
        return false;
    }
};

int main() {
    int q;
    fin >> q;
    HashTable ht;
    while(q--) {
        string op;
        int x;
        fin >> op >> x;
        if(op == "insert")
            ht.insert(x);
        else if(op == "erase")
            ht.erase(x);
        else if(op == "exists")
            fout << (ht.exists(x) ? "yes" : "no") << '\n';
    }
    return 0;
}
