#include <iostream>
#include <vector>
#include <stack>
#include <fstream>

using namespace std;

ifstream fin("fadema.in");
ofstream fout("fadema.out");

int largest_rect(vector<int>& h, int m) {
    stack<int> st;
    int ans = 0;
    for(int i = 0; i <= m; i++) {
        int cur = (i == m) ? 0 : h[i];
        while(!st.empty() && h[st.top()] > cur) {
            int height = h[st.top()];
            st.pop();
            int width = st.empty() ? i : i - st.top() - 1;
            ans = max(ans, height * width);
        }
        st.push(i);
    }
    return ans;
}

int main() {
    int n, m;
    fin >> n >> m;
    vector<vector<int>> mat(n, vector<int>(m));
    for(int i = 0; i < n; i++)
        for(int j = 0; j < m; j++)
            fin >> mat[i][j];
    vector<int> h(m, 0);
    int ans = 0;
    for(int i = 0; i < n; i++) {
        for(int j = 0; j < m; j++) {
            if(i == 0)
                h[j] = 1;
            else if(mat[i][j] != mat[i - 1][j])
                h[j]++;
            else
                h[j] = 1;
        }
        ans = max(ans, largest_rect(h, m));
    }
    fout << ans << '\n';
    return 0;
}
