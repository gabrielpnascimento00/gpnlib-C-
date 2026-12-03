/*
 * FloydWarshall
 * O que resolve: menor distância entre TODOS os pares de vértices (n pequeno, até ~500;
 *   n = 1000 só com tempo folgado). Também detecta ciclo negativo (dist[i][i] < 0).
 * Ideia: DP sobre o vértice intermediário: depois de processar a, dist[b][c] já considera
 *   caminhos que passam por qualquer um dos vértices 1..a. O laço do intermediário é o de FORA.
 * Complexidade: O(n³) tempo, O(n²) memória.
 * Cuidados: dist[i][i] = 0; com arestas repetidas fique com a menor (min); não direcionado =
 *   preencher os dois sentidos. Com INF = 1e18, INF + INF = 2e18 ainda cabe em long long, mas
 *   com pesos negativos teste "if (dist[b][a] < INF && dist[a][c] < INF)" antes de somar.
 *   CORRIGIDO em relação ao Estudos/floyd_warshall.cpp: o "#define for(i, x)" quebrava qualquer
 *   outro for do arquivo, e o main lia n e m sem inicializar.
 * Onde apareceu:
 *   - Homework_4/G.cpp (Shortest Routes II): este main (-1 quando não existe caminho).
 *   - Homework_4/A.cpp: contar vértices i com dist[i][saida] <= tempo (grafo direcionado).
 * Origem: Homework_4/Estudos/floyd_warshall.cpp.
 */
#include <bits/stdc++.h>
using namespace std;
#define endl '\n'
#define ll long long

//Menor distancia entre dois vertices em geral (n pequeno)

const ll INF = 1e18;

void floyd_warshall(int n_ver, vector<vector<ll>>& dist){
    for (int a = 1; a <= n_ver; a++){         //O intermediario (sempre o laco de fora)
        for (int b = 1; b <= n_ver; b++){
            for (int c = 1; c <= n_ver; c++){
                dist[b][c] = min(dist[b][c], dist[b][a] + dist[a][c]);
            }
        }
    }
}

int main(){

    ios_base::sync_with_stdio(false);
    cin.tie(0);

    //Processo de inicializacao do floyd_warshall
    int n, m, q; cin >> n >> m >> q; //vertices, caminhos, consultas

    vector<vector<ll>> dist (n + 1, vector<ll> (n + 1, INF));
    for (int i = 1; i <= n; i++) dist[i][i] = 0;

    for (int i = 0; i < m; i++){
        int vertice1, vertice2; ll peso;
        cin >> vertice1 >> vertice2 >> peso;
        dist[vertice1][vertice2] = min(dist[vertice1][vertice2], peso);
        //Se for sem direcao
        dist[vertice2][vertice1] = min(dist[vertice2][vertice1], peso);
    }

    floyd_warshall(n, dist);

    while (q--){
        int a, b; cin >> a >> b;
        cout << (dist[a][b] == INF ? -1 : dist[a][b]) << endl;
    }

    return 0;
}
