#include <iostream>
#include <vector>
#include <fstream>

using namespace std;

ifstream fin("sumesecv.in");
ofstream fout("sumesecv.out");

int main() {
    int n;
    fin >> n;
    vector<int> partial(n + 1, 0);
    for(int i = 1; i <= n; i++) {
        int x;
        fin >> x;
        partial[i] = partial[i - 1] + x;
    }
    int q;
    fin >> q;
    while(q--) {
        int l, r;
        fin >> l >> r;
        fout << partial[r] - partial[l - 1] << '\n';
    }
    return 0;
}
