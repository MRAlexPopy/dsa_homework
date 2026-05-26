#include <iostream>
#include <vector>
#include <algorithm>
#include <fstream>

using namespace std;

ifstream fin("3sum.in");
ofstream fout("3sum.out");

int main() {
    int n, s;
    if (!(fin >> n >> s)) return 0;
    vector<int> a(n);
    for (int i = 0; i < n; i++) fin >> a[i];
    sort(a.begin(), a.end());
    for (int i = 0; i < n - 2; i++) {
        int target = s - a[i];
        int left = i + 1, right = n - 1;
        while (left < right) {
            int sum = a[left] + a[right];
            if (sum == target) {
                fout << a[i] << " " << a[left] << " " << a[right] << '\n';
                return 0;
            } else if (sum < target) {
                left++;
            } else {
                right--;
            }
        }
    }
    fout << "Nu exista\n";
    return 0;
}