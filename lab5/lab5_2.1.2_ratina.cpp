#include <iostream>
#include <fstream>
#include <string>

using namespace std;

ifstream fin("ratina.in");
ofstream fout("ratina.out");

struct Node {
    int children[26];
    int cnt;
    Node() : cnt(0) {
        for(int i = 0; i < 26; i++)
            children[i] = -1;
    }
};

vector<Node> trie;

void insert(const string& s) {
    int cur = 0;
    trie[0].cnt++;
    for(char c : s) {
        int idx = c - 'a';
        if(trie[cur].children[idx] == -1) {
            trie[cur].children[idx] = trie.size();
            trie.push_back(Node());
        }
        cur = trie[cur].children[idx];
        trie[cur].cnt++;
    }
}

int count_prefix(const string& p) {
    int cur = 0;
    for(char c : p) {
        int idx = c - 'a';
        if(trie[cur].children[idx] == -1) return 0;
        cur = trie[cur].children[idx];
    }
    return trie[cur].cnt;
}

int main() {
    trie.push_back(Node());
    int n;
    fin >> n;
    while(n--) {
        string s;
        fin >> s;
        insert(s);
    }
    int q;
    fin >> q;
    while(q--) {
        string p;
        fin >> p;
        fout << count_prefix(p) << '\n';
    }
    return 0;
}
