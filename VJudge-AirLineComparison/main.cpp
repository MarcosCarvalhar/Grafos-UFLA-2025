#include <iostream>
using namespace std;

static inline int idx(char c) { return c - 'A'; }
// tentativa 2
void floyd_warshall_reach(bool alc[26][26]) {
    for (int k = 0; k < 26; ++k) {
        for (int i = 0; i < 26; ++i) if (alc[i][k]) {
            for (int j = 0; j < 26; ++j) if (alc[k][j]) {
                alc[i][j] = true;
            }
        }
    }
}

void construir_alcance(int qtd_voos, bool alc[26][26]) {

    for (int i = 0; i < 26; ++i) {
        for (int j = 0; j < 26; ++j) alc[i][j] = false;
        alc[i][i] = true; 
    }

    for (int k = 0; k < qtd_voos; ++k) {
        char a, b;
        cin >> a >> b;
        int u = idx(a), v = idx(b);
        if (u >= 0 && u < 26 && v >= 0 && v < 26) {
            alc[u][v] = true; 
        }
    }

    floyd_warshall_reach(alc);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int T;
    if (!(cin >> T)) return 0;

    for (int caso = 0; caso < T; ++caso) {
        int N, M;
        bool alc1[26][26], alc2[26][26];

        cin >> N;
        construir_alcance(N, alc1);

        cin >> M;
        construir_alcance(M, alc2);

        bool equivalentes = true;
        for (int i = 0; i < 26 && equivalentes; ++i) {
            for (int j = 0; j < 26; ++j) {
                if (alc1[i][j] != alc2[i][j]) { equivalentes = false; break; }
            }
        }

        if (caso) cout << "\n";
        cout << (equivalentes ? "YES" : "NO") << "\n";
    }
    return 0;
}
