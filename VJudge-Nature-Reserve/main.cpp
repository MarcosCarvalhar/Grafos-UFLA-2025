#include <iostream>
#include <vector>
#include <queue>

using namespace std;

int main() {

    int T;
    if (!(cin >> T)) return 0;

    while (T--) {
        int N, M, L, S;
        cin >> N >> M >> L >> S;

        vector<int> raizes(S);
        for (int i = 0; i < S; ++i) cin >> raizes[i];

        vector<vector<pair<int,int>>> adj(N + 1);
        adj.reserve(N + 1);

        for (int k = 0; k < M; ++k) {
            int u, v, Eij;
            cin >> u >> v >> Eij;
            int w = Eij + L;                 
            adj[u].push_back({v, w});
            adj[v].push_back({u, w});
        }

        vector<char> vis(N + 1, 0);
        using P = pair<int,int>;             
        priority_queue<P, vector<P>, greater<P>> pq;

        long long total = 0;
        int visitedCount = 0;

        for (int s : raizes) {
            if (!vis[s]) {
                vis[s] = 1;
                ++visitedCount;
                for (auto [to, w] : adj[s]) {
                    if (!vis[to]) pq.push({w, to});
                }
            }
        }

        while (visitedCount < N && !pq.empty()) {
            auto [w, v] = pq.top(); pq.pop();
            if (vis[v]) continue;           

            vis[v] = 1;
            total += (long long)w;
            ++visitedCount;

            for (auto [to, w2] : adj[v]) {
                if (!vis[to]) pq.push({w2, to});
            }
        }

        cout << total << '\n';
    }
    return 0;
}
