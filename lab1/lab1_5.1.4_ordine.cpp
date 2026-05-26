#include <iostream>
#include <vector>
#include <fstream>

using namespace std;

ifstream fin("ordine.in");
ofstream fout("ordine.out");

int partition(vector<int>& a, int l, int r) {
    int pivot = a[r], i = l;
    for(int j = l; j < r; j++) {
        if(a[j] <= pivot) {
            swap(a[i], a[j]);
            i++;
        }
    }
    swap(a[i], a[r]);
    return i;
}

int quickselect(vector<int>& a, int l, int r, int k) {
    if(l == r)
        return a[l];
    int p = partition(a, l, r);
    if(p == k)
        return a[p];
    else if(p > k)
        return quickselect(a, l, p - 1, k);
    else
        return quickselect(a, p + 1, r, k);
}

int main() {
    int n, k;
    fin >> n;
    vector<int> a(n);
    for(int i = 0; i < n; i++)
        fin >> a[i];
    fin >> k;
    fout << quickselect(a, 0, n - 1, k - 1) << '\n';
    return 0;
}
