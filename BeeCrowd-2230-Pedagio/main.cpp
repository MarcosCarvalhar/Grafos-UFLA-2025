#include <iostream>
#include <vector>
#include <queue>

using namespace std;

const int INF = 1e9;

enum Cor { BRANCO, CINZA, PRETO };
vector<vector<int>> listaAdjascencia;

vector<int> BFS(int inicio, int nmrCidades, int pedagio) {
    vector<int> distancia(nmrCidades+1, INF);
    vector<int> cor(nmrCidades+1, BRANCO);

    queue<int> fila;
    fila.push(inicio);
    distancia[inicio] = 0;

    while (!fila.empty()) {
        int verticeAtual = fila.front();
        fila.pop();
        
        for (int vizinho : listaAdjascencia[verticeAtual])
        {
            if(cor[vizinho] == BRANCO) {
                cor[vizinho] = CINZA;
                distancia[vizinho] = distancia[verticeAtual] + 1;
                fila.push(vizinho);
            }

        }
        
        cor[verticeAtual] = PRETO;
    }

    return distancia;
}

int main() {
    int C, E, L, P;
    int contadorTeste = 1;

    cin >> C >> E >> L >> P;

    while (C != 0 && E != 0 && L != 0 && P != 0)
    {
        
        listaAdjascencia.assign(C + 1, vector<int>()); 

        for (int i = 0; i < E; i++)
        {
            int X, Y;
            cin >> X >> Y;

            listaAdjascencia[X].push_back(Y);
            listaAdjascencia[Y].push_back(X);
        }

        vector<int> distancia = BFS(L, C, P);

        contadorTeste++;

        cout << "Teste " << contadorTeste << endl;

        for (int cidade = 1; cidade <= C; cidade++)
        {
            if(distancia[cidade] <= P && distancia[cidade] != 0) {
                cout << cidade << " ";
            }
        }

        cout << endl << endl;

        cin >> C >> E >> L >> P;

    }
    

    return 0;
}