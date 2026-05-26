#include <iostream>
#include <vector>
#include <stack>
#include <fstream>

using namespace std;

ifstream fin("nearest.in");
ofstream fout("nearest.out");

int main() {
    int n;
    fin >> n;
    vector<int> a(n);
    for(int i = 0; i < n; i++)
        fin >> a[i];
    vector<int> ans(n, -1);
    stack<int> st;
    for(int i = 0; i < n; i++) {
        while(!st.empty() && a[st.top()] >= a[i])
            st.pop();
        if(!st.empty())
            ans[i] = st.top();
        st.push(i);
    }
    for(int i = 0; i < n; i++)
        fout << ans[i] << ' ';
    fout << '\n';
    return 0;
}
