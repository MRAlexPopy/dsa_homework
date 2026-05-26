#include <iostream>
#include <fstream>

using namespace std;

ifstream fin("lista.in");
ofstream fout("lista.out");

struct Node {
    int val;
    Node* prev;
    Node* next;
    Node(int v) : val(v), prev(nullptr), next(nullptr) {}
};

struct LinkedList {
    Node* head;
    Node* tail;
    int sz;

    LinkedList() : head(nullptr), tail(nullptr), sz(0) {}

    void push_back(int x) {
        Node* node = new Node(x);
        if(!tail) {
            head = tail = node;
        } else {
            node->prev = tail;
            tail->next = node;
            tail = node;
        }
        sz++;
    }

    void push_front(int x) {
        Node* node = new Node(x);
        if(!head) {
            head = tail = node;
        } else {
            node->next = head;
            head->prev = node;
            head = node;
        }
        sz++;
    }

    void pop_back() {
        if(!tail) return;
        Node* tmp = tail;
        tail = tail->prev;
        if(tail) tail->next = nullptr;
        else head = nullptr;
        delete tmp;
        sz--;
    }

    void pop_front() {
        if(!head) return;
        Node* tmp = head;
        head = head->next;
        if(head) head->prev = nullptr;
        else tail = nullptr;
        delete tmp;
        sz--;
    }

    Node* find_by_val(int x) {
        Node* cur = head;
        while(cur) {
            if(cur->val == x) return cur;
            cur = cur->next;
        }
        return nullptr;
    }

    Node* find_by_idx(int idx) {
        Node* cur = head;
        for(int i = 0; i < idx && cur; i++)
            cur = cur->next;
        return cur;
    }

    void insert_after(Node* node, int x) {
        if(!node) return;
        Node* newnode = new Node(x);
        newnode->next = node->next;
        newnode->prev = node;
        if(node->next) node->next->prev = newnode;
        else tail = newnode;
        node->next = newnode;
        sz++;
    }

    void erase(Node* node) {
        if(!node) return;
        if(node->prev) node->prev->next = node->next;
        else head = node->next;
        if(node->next) node->next->prev = node->prev;
        else tail = node->prev;
        delete node;
        sz--;
    }

    void print() {
        Node* cur = head;
        while(cur) {
            fout << cur->val << ' ';
            cur = cur->next;
        }
        fout << '\n';
    }
};

int main() {
    int q;
    fin >> q;
    LinkedList lst;
    while(q--) {
        string op;
        fin >> op;
        if(op == "push_back") {
            int x; fin >> x;
            lst.push_back(x);
        } else if(op == "push_front") {
            int x; fin >> x;
            lst.push_front(x);
        } else if(op == "pop_back") {
            lst.pop_back();
        } else if(op == "pop_front") {
            lst.pop_front();
        } else if(op == "print") {
            lst.print();
        }
    }
    return 0;
}
