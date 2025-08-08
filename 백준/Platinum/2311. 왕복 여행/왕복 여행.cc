#include <bits/stdc++.h>
using namespace std;

const int MAX = 2005;
const int INF = 1e9;

int capacity[MAX][MAX], flow[MAX][MAX], sin_cost[MAX][MAX];
vector<int> line[MAX];

void add_line(int frm, int to, int cap, int cost) {
    line[frm].push_back(to);
    line[to].push_back(frm);
    capacity[frm][to] = cap;
    sin_cost[frm][to] = cost;
    sin_cost[to][frm] = -cost;
}

int mcmf(int sour, int sink) {
    vector<int> prev(MAX, -1), cost(MAX, INF);
    vector<bool> in_queue(MAX, false);
    queue<int> q;
    
    cost[sour] = 0;
    q.push(sour);
    in_queue[sour] = true;
    
    while (!q.empty()) {
        int curr = q.front(); q.pop();
        in_queue[curr] = false;
        
        for (int nxt : line[curr]) {
            if (capacity[curr][nxt] - flow[curr][nxt] > 0 && cost[curr] + sin_cost[curr][nxt] < cost[nxt]) {
                cost[nxt] = cost[curr] + sin_cost[curr][nxt];
                prev[nxt] = curr;
                if (!in_queue[nxt]) {
                    q.push(nxt);
                    in_queue[nxt] = true;
                }
            }
        }
    }
    
    if (prev[sink] == -1) return 0;
    
    int cost_sum = 0, v = sink;
    while (v != sour) {
        cost_sum += sin_cost[prev[v]][v];
        flow[prev[v]][v] += 1;
        flow[v][prev[v]] -= 1;
        v = prev[v];
    }
    
    return cost_sum;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int n, m;
    cin >> n >> m;
    int sour = 1 * 2 + 1, sink = n * 2;
    
    for (int i = 1; i <= n; i++) {
        line[i * 2].push_back(i * 2 + 1);
        line[i * 2 + 1].push_back(i * 2);
        capacity[i * 2][i * 2 + 1] = INF;
    }
    
    for (int i = 0; i < m; i++) {
        int frm, to, cost;
        cin >> frm >> to >> cost;
        add_line(frm * 2 + 1, to * 2, 1, cost);
        add_line(to * 2 + 1, frm * 2, 1, cost);
    }
    
    cout << mcmf(sour, sink) + mcmf(sour, sink) << "\n";
    return 0;
}
