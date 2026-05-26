#include <iostream>
#include <vector>
#include <fstream>

using namespace std;

ifstream fin("two_sum.in");
ofstream fout("two_sum.out");

int main() {
    int n, s;
    fin >> n;
    vector<int> a(n);
    for(int i = 0; i < n; i++)
        fin >> a[i];
    fin >> s;
    int left = 0, right = n - 1;
    while(left < right) {
        int sum = a[left] + a[right];
        if(sum == s) {
            fout << left + 1 << ' ' << right + 1 << '\n';
            return 0;
        } else if(sum < s)
            left++;
        else
            right--;
    }
    fout << -1 << '\n';
    return 0;
}
