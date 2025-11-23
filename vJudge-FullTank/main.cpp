#include <bits/stdc++.h>
using namespace std;

using ll = long long;
const ll INF = (ll)4e18;

ll dijkstra(int capacidade, int inicio, int destino,
            const vector<int>& preco,
            const vector<vector<pair<int,int>>>& grafo) {
    int n = (int)grafo.size();
    vector<vector<ll>> dist(n, vector<ll>(capacidade + 1, INF));
    priority_queue< tuple<ll,int,int>, vector<tuple<ll,int,int>>, greater<tuple<ll,int,int>> > fila;

    dist[inicio][0] = 0;
    fila.push({0, inicio, 0});

    while (!fila.empty()) {
        auto [custo, cidade, combustivel] = fila.top();
        fila.pop();
        if (custo != dist[cidade][combustivel]) continue;

        if (cidade == destino) return custo;

        if (combustivel < capacidade) {
            ll novo_custo = custo + preco[cidade];
            if (novo_custo < dist[cidade][combustivel + 1]) {
                dist[cidade][combustivel + 1] = novo_custo;
                fila.push({novo_custo, cidade, combustivel + 1});
            }
        }

        for (auto [vizinho, distancia] : grafo[cidade]) {
            if (distancia <= combustivel && custo < dist[vizinho][combustivel - distancia]) {
                dist[vizinho][combustivel - distancia] = custo;
                fila.push({custo, vizinho, combustivel - distancia});
            }
        }
    }
    return -1;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    if (!(cin >> n >> m)) return 0;

    vector<int> preco(n);
    for (int i = 0; i < n; ++i) cin >> preco[i];

    vector<vector<pair<int,int>>> grafo(n);
    for (int i = 0; i < m; ++i) {
        int u, v, d;
        cin >> u >> v >> d;
        grafo[u].push_back({v, d});
        grafo[v].push_back({u, d});
    }

    int q;
    cin >> q;
    while (q--) {
        int capacidade, inicio, destino;
        cin >> capacidade >> inicio >> destino;
        ll resposta = dijkstra(capacidade, inicio, destino, preco, grafo);
        if (resposta < 0) cout << "impossible\n";
        else cout << resposta << "\n";
    }
    return 0;
}
