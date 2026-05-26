#include <iostream>
#include <fstream>
#include <climits>

using namespace std;

ifstream fin("validate.in");
ofstream fout("validate.out");

struct Node {
    int val;
    Node* left;
    Node* right;
    Node(int v) : val(v), left(nullptr), right(nullptr) {}
};

Node* build(int n) {
    if(n == 0) return nullptr;
    int v;
    fin >> v;
    if(v == -1) return nullptr;
    Node* node = new Node(v);
    node->left = build(n);
    node->right = build(n);
    return node;
}

bool validate(Node* node, long long mn, long long mx) {
    if(!node) return true;
    if(node->val <= mn || node->val >= mx) return false;
    return validate(node->left, mn, node->val) && validate(node->right, node->val, mx);
}

int main() {
    int n;
    fin >> n;
    Node* root = build(n);
    fout << (validate(root, (long long)INT_MIN - 1, (long long)INT_MAX + 1) ? "yes" : "no") << '\n';
    return 0;
}
