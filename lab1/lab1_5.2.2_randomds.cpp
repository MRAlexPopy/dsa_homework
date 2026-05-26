#include <iostream>
#include <vector>
#include <unordered_map>
#include <fstream>
#include <random>

using namespace std;

ifstream fin("randomds.in");
ofstream fout("randomds.out");

struct RandomDS {
    vector<int> vals;
    unordered_map<int, int> pos;
    mt19937 rng;

    RandomDS() { rng.seed(42); }

    void insert(int x) {
        if (pos.count(x)) return;
        vals.push_back(x);
        pos[x] = vals.size() - 1;
    }

    void pop() {
        if (vals.empty()) return;
        int idx = rng() % vals.size();
        int x = vals[idx];
        fout << x << '\n';
        
        int last_val = vals.back();
        vals[idx] = last_val;
        pos[last_val] = idx;
        
        vals.pop_back();
        pos.erase(x);
    }
};

int main() {
    int q;
    if (!(fin >> q)) return 0;
    RandomDS ds;
    while (q--) {
        string op;
        fin >> op;
        if (op == "insert") {
            int x; fin >> x;
            ds.insert(x);
        } else if (op == "pop") {
            ds.pop();
        }
    }
    return 0;
}