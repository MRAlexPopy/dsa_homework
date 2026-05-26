#include <iostream>
#include <fstream>
#include <string>

using namespace std;

ifstream fin("bst.in");
ofstream fout("bst.out");

struct Node {
    int val;
    Node* left;
    Node* right;
    Node* parent;
    Node(int v) : val(v), left(nullptr), right(nullptr), parent(nullptr) {}
};

struct BST {
    Node* root;
    BST() : root(nullptr) {}

    Node* find(int x) {
        Node* cur = root;
        while(cur) {
            if(cur->val == x) return cur;
            else if(x < cur->val) cur = cur->left;
            else cur = cur->right;
        }
        return nullptr;
    }

    bool exists(int x) {
        return find(x) != nullptr;
    }

    void insert(int x) {
        if(!root) { root = new Node(x); return; }
        Node* cur = root;
        while(true) {
            if(x == cur->val) return;
            else if(x < cur->val) {
                if(!cur->left) {
                    cur->left = new Node(x);
                    cur->left->parent = cur;
                    return;
                }
                cur = cur->left;
            } else {
                if(!cur->right) {
                    cur->right = new Node(x);
                    cur->right->parent = cur;
                    return;
                }
                cur = cur->right;
            }
        }
    }

    Node* min_node(Node* node) {
        while(node->left) node = node->left;
        return node;
    }

    Node* max_node(Node* node) {
        while(node->right) node = node->right;
        return node;
    }

    void replace(Node* u, Node* v) {
        if(!u->parent) root = v;
        else if(u == u->parent->left) u->parent->left = v;
        else u->parent->right = v;
        if(v) v->parent = u->parent;
    }

    void erase(int x) {
        Node* node = find(x);
        if(!node) return;
        if(!node->left) {
            replace(node, node->right);
        } else if(!node->right) {
            replace(node, node->left);
        } else {
            Node* succ = min_node(node->right);
            if(succ->parent != node) {
                replace(succ, succ->right);
                succ->right = node->right;
                succ->right->parent = succ;
            }
            replace(node, succ);
            succ->left = node->left;
            succ->left->parent = succ;
        }
        delete node;
    }

    int successor(int x) {
        Node* node = find(x);
        if(!node) return -1;
        if(node->right) return min_node(node->right)->val;
        Node* cur = node->parent;
        while(cur && node == cur->right) {
            node = cur;
            cur = cur->parent;
        }
        return cur ? cur->val : -1;
    }

    int predecessor(int x) {
        Node* node = find(x);
        if(!node) return -1;
        if(node->left) return max_node(node->left)->val;
        Node* cur = node->parent;
        while(cur && node == cur->left) {
            node = cur;
            cur = cur->parent;
        }
        return cur ? cur->val : -1;
    }
};

int main() {
    int q;
    fin >> q;
    BST bst;
    while(q--) {
        string op;
        int x;
        fin >> op >> x;
        if(op == "insert")
            bst.insert(x);
        else if(op == "erase")
            bst.erase(x);
        else if(op == "exists")
            fout << (bst.exists(x) ? "yes" : "no") << '\n';
        else if(op == "successor")
            fout << bst.successor(x) << '\n';
        else if(op == "predecessor")
            fout << bst.predecessor(x) << '\n';
    }
    return 0;
}
