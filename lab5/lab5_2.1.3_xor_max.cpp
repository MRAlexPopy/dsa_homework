#include <iostream>
#include <vector>
#include <fstream>

using namespace std;

ifstream fin("xormax.in");
ofstream fout("xormax.out");

const int BITS = 20;

struct Node {
    int children[2];
    Node() { children[0] = children[1] = -1; }
};

vector<Node> trie;

void insert(int x) {
    int cur = 0;
    for(int b = BITS; b >= 0; b--) {
        int bit = (x >> b) & 1;
        if(trie[cur].children[bit] == -1) {
            trie[cur].children[bit] = trie.size();
            trie.push_back(Node());
        }
        cur = trie[cur].children[bit];
    }
}

int query_max_xor(int x) {
    int cur = 0, result = 0;
    for(int b = BITS; b >= 0; b--) {
        int bit = (x >> b) & 1;
        int want = 1 - bit;
        if(trie[cur].children[want] != -1) {
            result |= (1 << b);
            cur = trie[cur].children[want];
        } else {
            cur = trie[cur].children[bit];
        }
    }
    return result;
}

int main() {
    int n;
    fin >> n;
    vector<int> a(n);
    for(int i = 0; i < n; i++)
        fin >> a[i];
    vector<int> prefix(n + 1, 0);
    for(int i = 0; i < n; i++)
        prefix[i + 1] = prefix[i] ^ a[i];
    trie.push_back(Node());
    insert(prefix[0]);
    int ans = 0;
    for(int i = 1; i <= n; i++) {
        ans = max(ans, query_max_xor(prefix[i]));
        insert(prefix[i]);
    }
    fout << ans << '\n';
    return 0;
}
