#include <iostream>
#include <fstream>
#include <string>

using namespace std;

ifstream fin("trie.in");
ofstream fout("trie.out");

struct Node {
    Node* children[26];
    int cnt;
    int ends;
    Node() : cnt(0), ends(0) {
        for(int i = 0; i < 26; i++)
            children[i] = nullptr;
    }
};

struct Trie {
    Node* root;
    Trie() { root = new Node(); }

    void insert(const string& s) {
        Node* cur = root;
        cur->cnt++;
        for(char c : s) {
            int idx = c - 'a';
            if(!cur->children[idx])
                cur->children[idx] = new Node();
            cur = cur->children[idx];
            cur->cnt++;
        }
        cur->ends++;
    }

    void erase(const string& s) {
        if(!count(s)) return;
        Node* cur = root;
        cur->cnt--;
        for(char c : s) {
            int idx = c - 'a';
            cur = cur->children[idx];
            cur->cnt--;
        }
        cur->ends--;
    }

    int count(const string& s) {
        Node* cur = root;
        for(char c : s) {
            int idx = c - 'a';
            if(!cur->children[idx]) return 0;
            cur = cur->children[idx];
        }
        return cur->ends;
    }

    int longest_prefix(const string& s) {
        Node* cur = root;
        int len = 0;
        for(char c : s) {
            int idx = c - 'a';
            if(!cur->children[idx] || cur->children[idx]->cnt == 0)
                break;
            cur = cur->children[idx];
            len++;
        }
        return len;
    }
};

int main() {
    Trie trie;
    int op;
    string s;
    while(fin >> op >> s) {
        if(op == 0)
            trie.insert(s);
        else if(op == 1)
            trie.erase(s);
        else if(op == 2)
            fout << trie.count(s) << '\n';
        else if(op == 3)
            fout << trie.longest_prefix(s) << '\n';
    }
    return 0;
}
