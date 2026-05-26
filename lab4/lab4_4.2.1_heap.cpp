#include <iostream>
#include <vector>
#include <fstream>
#include <string>

using namespace std;

ifstream fin("heap.in");
ofstream fout("heap.out");

struct MinHeap {
    vector<int> data;

    void push(int x) {
        data.push_back(x);
        int i = data.size() - 1;
        while(i > 0) {
            int par = (i - 1) / 2;
            if(data[par] > data[i]) {
                swap(data[par], data[i]);
                i = par;
            } else break;
        }
    }

    int top() {
        return data[0];
    }

    void pop() {
        data[0] = data.back();
        data.pop_back();
        int i = 0, n = data.size();
        while(true) {
            int l = 2 * i + 1, r = 2 * i + 2, smallest = i;
            if(l < n && data[l] < data[smallest]) smallest = l;
            if(r < n && data[r] < data[smallest]) smallest = r;
            if(smallest == i) break;
            swap(data[i], data[smallest]);
            i = smallest;
        }
    }

    bool empty() {
        return data.empty();
    }
};

int main() {
    int q;
    fin >> q;
    MinHeap heap;
    while(q--) {
        string op;
        fin >> op;
        if(op == "insert") {
            int x; fin >> x;
            heap.push(x);
        } else if(op == "top") {
            fout << heap.top() << '\n';
        } else if(op == "pop") {
            heap.pop();
        }
    }
    return 0;
}
