#include <iostream>
#include <vector>
#include <string>
#include <fstream>

using namespace std;

ifstream fin("engine.in");
ofstream fout("engine.out");

struct Node {
    int children[26];
    int max_weight;
    Node() : max_weight(-1) {
        for(int i = 0; i < 26; i++) children[i] = -1;
    }
};

vector<Node> trie;

void insert(const string& s, int weight) {
    int cur = 0;
    trie[cur].max_weight = max(trie[cur].max_weight, weight);
    for(char c : s) {
        int idx = c - 'a';
        if(trie[cur].children[idx] == -1) {
            trie[cur].children[idx] = trie.size();
            trie.push_back(Node());
        }
        cur = trie[cur].children[idx];
        trie[cur].max_weight = max(trie[cur].max_weight, weight);
    }
}

int query(const string& p) {
    int cur = 0;
    for(char c : p) {
        int idx = c - 'a';
        if(trie[cur].children[idx] == -1) return -1;
        cur = trie[cur].children[idx];
    }
    return trie[cur].max_weight;
}

int main() {
    trie.push_back(Node());
    int n, q;
    if (!(fin >> n >> q)) return 0;
    for(int i = 0; i < n; i++) {
        string s; int w;
        fin >> s >> w;
        insert(s, w);
    }
    for(int i = 0; i < q; i++) {
        string p;
        fin >> p;
        fout << query(p) << '\n';
    }
    return 0;
}