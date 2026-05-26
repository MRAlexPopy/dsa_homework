#include <iostream>
#include <vector>
#include <queue>
#include <fstream>
#include <iomanip>

using namespace std;

ifstream fin("median.in");
ofstream fout("median.out");

int main() {
    int q;
    if (!(fin >> q)) return 0;
    priority_queue<int> left_half; 
    priority_queue<int, vector<int>, greater<int>> right_half;
    while (q--) {
        string op;
        fin >> op;
        if (op == "insert") {
            int x; fin >> x;
            if (left_half.empty() || x <= left_half.top()) {
                left_half.push(x);
            } else {
                right_half.push(x);
            }
            if (left_half.size() > right_half.size() + 1) {
                right_half.push(left_half.top());
                left_half.pop();
            } else if (right_half.size() > left_half.size()) {
                left_half.push(right_half.top());
                right_half.pop();
            }
        } else if (op == "get_median") {
            if (left_half.size() > right_half.size()) {
                fout << left_half.top() << '\n';
            } else {
                fout << fixed << setprecision(1) << (left_half.top() + right_half.top()) / 2.0 << '\n';
            }
        }
    }
    return 0;
}