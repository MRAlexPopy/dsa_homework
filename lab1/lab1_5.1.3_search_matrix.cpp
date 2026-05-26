#include <iostream>
#include <vector>
#include <fstream>

using namespace std;

ifstream fin("matrix.in");
ofstream fout("matrix.out");

int main() {
    int n, x;
    fin >> n;
    vector<vector<int>> m(n, vector<int>(n));
    for(int i = 0; i < n; i++)
        for(int j = 0; j < n; j++)
            fin >> m[i][j];
    fin >> x;
    int row = 0, col = n - 1;
    while(row < n && col >= 0) {
        if(m[row][col] == x) {
            fout << row + 1 << ' ' << col + 1 << '\n';
            return 0;
        } else if(m[row][col] > x)
            col--;
        else
            row++;
    }
    fout << -1 << '\n';
    return 0;
}
