#include <iostream>
#include <vector>
#include <fstream>

using namespace std;

ifstream fin("hash2.in");
ofstream fout("hash2.out");

const int EMPTY = INT_MIN;
const int DELETED = INT_MIN + 1;

struct HashTable {
    int sz;
    int cap;
    vector<int> data;

    HashTable() : sz(0), cap(8), data(8, EMPTY) {}

    int h(int x) {
        return ((x % cap) + cap) % cap;
    }

    void resize() {
        int old_cap = cap;
        cap *= 2;
        vector<int> old_data = data;
        data.assign(cap, EMPTY);
        sz = 0;
        for(int x : old_data)
            if(x != EMPTY && x != DELETED)
                insert(x);
    }

    void insert(int x) {
        if(sz >= cap * 3 / 4)
            resize();
        int pos = h(x);
        while(data[pos] != EMPTY && data[pos] != DELETED && data[pos] != x)
            pos = (pos + 1) % cap;
        if(data[pos] == x) return;
        data[pos] = x;
        sz++;
    }

    void erase(int x) {
        int pos = h(x);
        while(data[pos] != EMPTY) {
            if(data[pos] == x) {
                data[pos] = DELETED;
                sz--;
                return;
            }
            pos = (pos + 1) % cap;
        }
    }

    bool exists(int x) {
        int pos = h(x);
        while(data[pos] != EMPTY) {
            if(data[pos] == x) return true;
            pos = (pos + 1) % cap;
        }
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
