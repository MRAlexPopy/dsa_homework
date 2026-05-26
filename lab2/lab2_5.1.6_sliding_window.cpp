#include <iostream>
#include <vector>
#include <stack>
#include <fstream>

using namespace std;

ifstream fin("sliding.in");
ofstream fout("sliding.out");

int f(int a, int b) {
    return min(a, b);
}

const int INF = 1e9;

struct StackWithQuery {
    stack<pair<int,int>> st;

    void push(int x) {
        int top_val = st.empty() ? INF : st.top().second;
        st.push({x, f(top_val, x)});
    }

    void pop() {
        st.pop();
    }

    int query() {
        return st.empty() ? INF : st.top().second;
    }

    bool empty() {
        return st.empty();
    }

    int top_val() {
        return st.top().first;
    }
};

int main() {
    int n, k;
    fin >> n >> k;
    vector<int> a(n);
    for(int i = 0; i < n; i++)
        fin >> a[i];
    StackWithQuery front_st, back_st;
    for(int i = 0; i < k; i++)
        back_st.push(a[i]);
    for(int i = k; i <= n; i++) {
        fout << f(front_st.query(), back_st.query()) << ' ';
        if(i < n) {
            back_st.push(a[i]);
            if(front_st.empty()) {
                while(!back_st.empty()) {
                    front_st.push(back_st.top_val());
                    back_st.pop();
                }
            } else {
                front_st.pop();
            }
        }
    }
    fout << '\n';
    return 0;
}
