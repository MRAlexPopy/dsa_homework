#include <iostream>
#include <vector>
#include <fstream>
#include <random>

using namespace std;

ifstream fin("permutare.in");
ofstream fout("permutare.out");

int main() {
    int n, q;
    fin >> n >> q;
    vector<int> a(n);
    for(int i = 0; i < n; i++)
        fin >> a[i];
    mt19937_64 rng(42);
    vector<long long> rval(n + 1);
    for(int i = 0; i <= n; i++)
        rval[i] = rng();
    vector<long long> prefix(n + 1, 0);
    for(int i = 0; i < n; i++)
        prefix[i + 1] = prefix[i] ^ rval[a[i]];
    vector<long long> expect(n + 1, 0);
    for(int i = 0; i <= n; i++)
        expect[i] = expect[i > 0 ? i - 1 : 0] ^ (i > 0 ? rval[i - 1] : 0);
    expect[0] = 0;
    for(int i = 1; i <= n; i++)
        expect[i] = expect[i - 1] ^ rval[i - 1];
    while(q--) {
        int l, r;
        fin >> l >> r;
        int len = r - l + 1;
        long long hash_seg = prefix[r] ^ prefix[l - 1];
        long long hash_perm = expect[len];
        fout << (hash_seg == hash_perm ? "yes" : "no") << '\n';
    }
    return 0;
}
