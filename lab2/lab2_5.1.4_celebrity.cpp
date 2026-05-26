#include <iostream>
#include <vector>
#include <fstream>

using namespace std;

ifstream fin("celebrity.in");
ofstream fout("celebrity.out");

int n;
vector<vector<int>> mat;

bool knows(int i, int j) {
    return mat[i][j];
}

int main() {
    fin >> n;
    mat.assign(n, vector<int>(n));
    for(int i = 0; i < n; i++)
        for(int j = 0; j < n; j++)
            fin >> mat[i][j];
    int candidate = 0;
    for(int i = 1; i < n; i++) {
        if(knows(candidate, i))
            candidate = i;
    }
    for(int i = 0; i < n; i++) {
        if(i == candidate) continue;
        if(!knows(i, candidate) || knows(candidate, i)) {
            fout << -1 << '\n';
            return 0;
        }
    }
    fout << candidate << '\n';
    return 0;
}
