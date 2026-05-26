#include <iostream>
#include <fstream>

using namespace std;

ifstream fin("sqrt.in");
ofstream fout("sqrt.out");

int main() {
    long long n;
    if (!(fin >> n)) return 0;
    long long left = 0, right = n, ans = 0;
    while (left <= right) {
        long long mid = left + (right - left) / 2;
        if (mid * mid <= n) {
            ans = mid;
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }
    fout << ans << '\n';
    return 0;
}