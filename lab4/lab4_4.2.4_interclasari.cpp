#include <iostream>
#include <vector>
#include <queue>
#include <fstream>

using namespace std;

ifstream fin("interclasari.in");
ofstream fout("interclasari.out");

int main() {
    int n;
    fin >> n;
    priority_queue<long long, vector<long long>, greater<long long>> pq;
    for(int i = 0; i < n; i++) {
        int x; fin >> x;
        pq.push(x);
    }
    long long cost = 0;
    while(pq.size() > 1) {
        long long a = pq.top(); pq.pop();
        long long b = pq.top(); pq.pop();
        cost += a + b;
        pq.push(a + b);
    }
    fout << cost << '\n';
    return 0;
}
