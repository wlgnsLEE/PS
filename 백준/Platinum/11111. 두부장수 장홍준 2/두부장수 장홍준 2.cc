#include <bits/stdc++.h>
using namespace std;

const int MAX = 2505;
const int INF = 1e9;
int N, M, Sour = 2501, Sink = 2502;
int capacity[MAX][MAX], flow[MAX][MAX], sin_cost[MAX][MAX];
vector<int> line[MAX];
vector<vector<char>> game_map;

int map_to_cost[6][6] = {
    {10, 8, 7, 5, 0, 1},
    {8, 6, 4, 3, 0, 1},
    {7, 4, 3, 2, 0, 1},
    {5, 3, 2, 2, 0, 1},
    {0, 0, 0, 0, 0, 0},
    {1, 1, 1, 1, 0, 0}
};

void add_line(int frm, int to) {
    line[frm].push_back(to);
    line[to].push_back(frm);
    capacity[frm][to] = 1;
    
    if (frm <= 2500 && to <= 2500) {
        int cost = -map_to_cost[game_map[(frm - 1) / M][(frm - 1) % M] - 'A']
                              [game_map[(to - 1) / M][(to - 1) % M] - 'A'];
        sin_cost[frm][to] = cost;
        sin_cost[to][frm] = -cost;
    }
}

int mcmf() {
    int cost_sum = 0;
    while (true) {
        vector<int> parent(MAX, -1), cost(MAX, INF);
        vector<bool> in_queue(MAX, false);
        queue<int> q;
        cost[Sour] = 0;
        q.push(Sour);
        in_queue[Sour] = true;
        
        while (!q.empty()) {
            int curr = q.front(); q.pop();
            in_queue[curr] = false;
            
            for (int nxt : line[curr]) {
                if (capacity[curr][nxt] - flow[curr][nxt] > 0 && cost[curr] + sin_cost[curr][nxt] < cost[nxt]) {
                    cost[nxt] = cost[curr] + sin_cost[curr][nxt];
                    parent[nxt] = curr;
                    if (!in_queue[nxt]) {
                        q.push(nxt);
                        in_queue[nxt] = true;
                    }
                }
            }
        }
        
        if (parent[Sink] == -1) break;
        
        int amount = INF, v = Sink;
        while (v != Sour) {
            amount = min(amount, capacity[parent[v]][v] - flow[parent[v]][v]);
            v = parent[v];
        }
        
        v = Sink;
        while (v != Sour) {
            cost_sum += amount * sin_cost[parent[v]][v];
            flow[parent[v]][v] += amount;
            flow[v][parent[v]] -= amount;
            v = parent[v];
        }
    }
    return cost_sum;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    cin >> N >> M;
    game_map.resize(N, vector<char>(M));
    for (int i = 0; i < N; ++i)
        for (int j = 0; j < M; ++j)
            cin >> game_map[i][j];
    
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < M; ++j) {
            int node = i * M + j + 1;
            if ((i + j) % 2 == 0) {
                add_line(Sour, node);
                if (i > 0) add_line(node, node - M);
                if (i < N - 1) add_line(node, node + M);
                if (j > 0) add_line(node, node - 1);
                if (j < M - 1) add_line(node, node + 1);
            }
            add_line(node, Sink);
        }
    }
    
    cout << -mcmf() << '\n';
    return 0;
}
