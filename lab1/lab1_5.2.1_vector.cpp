#include <iostream>
#include <fstream>

using namespace std;

ifstream fin("vector.in");
ofstream fout("vector.out");

struct MyVector {
    int* data;
    int sz;
    int cap;

    MyVector() {
        cap = 1;
        sz = 0;
        data = new int[cap];
    }

    ~MyVector() {
        delete[] data;
    }

    void push_back(int x) {
        if(sz == cap) {
            cap *= 2;
            int* tmp = new int[cap];
            for(int i = 0; i < sz; i++)
                tmp[i] = data[i];
            delete[] data;
            data = tmp;
        }
        data[sz++] = x;
    }

    void pop_back() {
        if(sz > 0)
            sz--;
    }

    int get_size() {
        return sz;
    }

    int& operator[](int i) {
        return data[i];
    }
};

int main() {
    int q;
    fin >> q;
    MyVector v;
    while(q--) {
        string op;
        fin >> op;
        if(op == "push") {
            int x;
            fin >> x;
            v.push_back(x);
        } else if(op == "pop") {
            v.pop_back();
        } else if(op == "size") {
            fout << v.get_size() << '\n';
        } else if(op == "get") {
            int i;
            fin >> i;
            fout << v[i] << '\n';
        }
    }
    return 0;
}
