#include <bits/stdc++.h>
using namespace std;

pair<int,int> bfs_mais_distante(int inicio, const vector<vector<int>>& grafo) {
    int n = (int)grafo.size();
    vector<int> dist(n, -1);
    queue<int> fila;
    dist[inicio] = 0;
    fila.push(inicio);

    int mais_longe = inicio;
    while (!fila.empty()) {
        int u = fila.front(); fila.pop();
        if (dist[u] > dist[mais_longe]) mais_longe = u;
        for (int v : grafo[u]) {
            if (dist[v] == -1) {
                dist[v] = dist[u] + 1;
                fila.push(v);
            }
        }
    }
    return {mais_longe, dist[mais_longe]};
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    if (!(cin >> T)) return 0;

    while (T--) {
        int N;
        cin >> N;

        vector<vector<int>> grafo(N);
        for (int i = 0; i < N; ++i) {
            int M; 
            cin >> M;
            for (int k = 0; k < M; ++k) {
                int v; 
                cin >> v;
                --v;
                if (v == i) continue;
                if (v > i) {
                    grafo[i].push_back(v);
                    grafo[v].push_back(i);
                }
            }
        }

        if (N == 1) {
            cout << 0 << "\n";
            continue;
        }

        auto [a, _d1] = bfs_mais_distante(0, grafo);
        auto [b, diametro] = bfs_mais_distante(a, grafo);

        long long tm = 2LL * (N - 1) - diametro;
        cout << tm << "\n";
    }

    return 0;
}
