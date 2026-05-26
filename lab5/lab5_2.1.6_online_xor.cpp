#include <iostream>
#include <vector>
#include <fstream>

using namespace std;

ifstream fin("online_xor.in");
ofstream fout("online_xor.out");

int main() {
    int n;
    if (!(fin >> n)) return 0;
    vector<int> a(n);
    for(int i = 0; i < n; i++) fin >> a[i];
    vector<int> order(n);
    for(int i = 0; i < n; i++) {
        fin >> order[i];
        order[i]--; 
    vector<bool> enabled(n, true);
    
    for(int q = 0; q < n; q++) {
        int max_xor = 0;
        for(int i = 0; i < n; i++) {
            if(!enabled[i]) continue;
            int current_xor = 0;
            for(int j = i; j < n && enabled[j]; j++) {
                current_xor ^= a[j];
                max_xor = max(max_xor, current_xor);
            }
        }
        fout << max_xor << '\n';
        enabled[order[q]] = false;
    }
    return 0;
}