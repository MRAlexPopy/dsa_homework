#include <iostream>
#include <vector>
#include <queue>
#include <fstream>

using namespace std;

ifstream fin("merge.in");
ofstream fout("merge.out");

struct Node {
    int val;
    Node* next;
    Node(int v) : val(v), next(nullptr) {}
};

int main() {
    int k;
    fin >> k;
    vector<Node*> lists(k, nullptr);
    for(int i = 0; i < k; i++) {
        int m; fin >> m;
        Node* tail = nullptr;
        for(int j = 0; j < m; j++) {
            int x; fin >> x;
            Node* node = new Node(x);
            if(!tail) lists[i] = tail = node;
            else { tail->next = node; tail = node; }
        }
    }
    priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> pq;
    for(int i = 0; i < k; i++)
        if(lists[i])
            pq.push({lists[i]->val, i});
    while(!pq.empty()) {
        auto [val, idx] = pq.top();
        pq.pop();
        fout << val << ' ';
        lists[idx] = lists[idx]->next;
        if(lists[idx])
            pq.push({lists[idx]->val, idx});
    }
    fout << '\n';
    return 0;
}
