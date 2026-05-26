#include <iostream>
#include <vector>
#include <deque>
#include <fstream>

using namespace std;

ifstream fin("deque.in");
ofstream fout("deque.out");

int main() {
    int n, k;
    fin >> n >> k;
    vector<int> a(n);
    for(int i = 0; i < n; i++)
        fin >> a[i];
    deque<int> dq;
    for(int i = 0; i < n; i++) {
        while(!dq.empty() && dq.front() < i - k + 1)
            dq.pop_front();
        while(!dq.empty() && a[dq.back()] >= a[i])
            dq.pop_back();
        dq.push_back(i);
        if(i >= k - 1)
            fout << a[dq.front()] << ' ';
    }
    fout << '\n';
    return 0;
}
