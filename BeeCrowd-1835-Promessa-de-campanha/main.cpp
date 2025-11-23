#include <iostream>
#include <vector>

using namespace std;

void dfs(int pontoCidade, vector<vector<int>>& listaAdjascencia, vector<bool>& visitado) {
    visitado[pontoCidade] = true;

    for(int vizinho : listaAdjascencia[pontoCidade]) {
        if(!visitado[vizinho]) {
            dfs(vizinho, listaAdjascencia, visitado);
        }
    }
}

int main() {
    int T;
    cin >> T; // le o numero de casos de teste

    for (int caso=1; caso <= T; caso++) 
    {
        int N, M; // N = numero de cidades (vertices) M = numero de estradas (arestas)

        cin >> N >> M;

        vector<vector<int>> listaAdjascencia(N + 1); 
        vector<bool> visitado(N + 1, false); 

        // for para ler as conexões entre as cidades
        for (int i=0; i < M; i++) {
            int X, Y;
            cin >> X >> Y;

            listaAdjascencia[X].push_back(Y);
            listaAdjascencia[Y].push_back(X);
        }

        int nmr_cidades_desconexas = 0;

        for (int i=1; i <= N; i++) {
            if(!visitado[i]) {
                nmr_cidades_desconexas++;
                dfs(i, listaAdjascencia, visitado);
            }
        }

        nmr_cidades_desconexas--;

        cout << "Caso #" << caso << ":";

        if(nmr_cidades_desconexas == 0) {
            cout << " a promessa foi cumprida" << endl;
        } else {
            cout << " ainda falta(m) " << nmr_cidades_desconexas << " estrada(s)" << endl;
        }
    }
    

    return 0;
}