#include <iostream>
#include <vector>
#include <queue>
#include <fstream>

using namespace std;

ifstream fin("vase.in");
ofstream fout("vase.out");

int main() {
    int a, b, t;
    fin >> a >> b >> t;
    vector<vector<int>> visited(a + 1, vector<int>(b + 1, 0));
    vector<vector<pair<int,int>>> parent(a + 1, vector<pair<int,int>>(b + 1, {-1, -1}));
    queue<pair<int,int>> q;
    q.push({0, 0});
    visited[0][0] = 1;
    while(!q.empty()) {
        auto [x, y] = q.front();
        q.pop();
        if(x == t || y == t) {
            vector<pair<int,int>> path;
            int cx = x, cy = y;
            while(cx != -1) {
                path.push_back({cx, cy});
                auto [px, py] = parent[cx][cy];
                cx = px; cy = py;
            }
            for(int i = path.size() - 1; i >= 0; i--)
                fout << path[i].first << ' ' << path[i].second << '\n';
            return 0;
        }
        vector<pair<int,int>> nexts = {
            {a, y}, {x, b},
            {0, y}, {x, 0},
            {max(0, x + y - b), min(b, x + y)},
            {min(a, x + y), max(0, x + y - a)}
        };
        for(auto [nx, ny] : nexts) {
            if(!visited[nx][ny]) {
                visited[nx][ny] = 1;
                parent[nx][ny] = {x, y};
                q.push({nx, ny});
            }
        }
    }
    fout << -1 << '\n';
    return 0;
}
