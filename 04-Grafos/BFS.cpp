/*
 * BFS (busca em largura)
 * O que resolve: menor número de arestas (grafo SEM peso) de uma origem até todos;
 *   reconstruir o menor caminho (vetor pai); alcançabilidade; menor caminho em grid;
 *   grafos implícitos (estados + operações); BFS com várias origens ao mesmo tempo.
 * Ideia: fila. Quem sai da fila descobre os vizinhos ainda não vistos com dist + 1.
 *   Como a fila processa por camadas, a primeira vez que um vértice é visto é pelo menor caminho.
 * Complexidade: O(n + m).
 * Cuidados: dist = -1 serve de "não visitado"; marque ao COLOCAR na fila (não ao tirar).
 *   Com pesos diferentes use Dijkstra. O caminho reconstruído sai invertido (reverse).
 * Onde apareceu (variações, todas abaixo do main original):
 *   - Homework_3/B(BFS).cpp: grafo implícito (número -> 2*número ou número-1).
 *   - Homework_3/F.cpp e J.cpp: distâncias numa árvore (ver DiametroArvore.cpp); J usa multi-origem.
 *   - Homework_4/P.cpp: alcançabilidade a partir de 1 e, no grafo reverso, até n.
 * Origem: Homework_3/Estudos/BFS.cpp (código original, só comentado) = CSES Message Route.
 */
#include <bits/stdc++.h>
using namespace std;
#define endl '\n'
#define all(n) n.begin(), n.end()

// ---------- Variação 1: BFS com várias origens (todas começam com distância 0) ----------
// dist[v] = distância até a origem MAIS PRÓXIMA (Homework_3/J.cpp)
vector<int> bfsMultiOrigem(const vector<int>& origens, int n, const vector<vector<int>>& adj){
    vector<int> dist(n + 1, -1);
    queue<int> fila;
    for (int v : origens){ dist[v] = 0; fila.push(v); }
    while (!fila.empty()){
        int a = fila.front(); fila.pop();
        for (int v : adj[a]){
            if (dist[v] == -1){ dist[v] = dist[a] + 1; fila.push(v); }
        }
    }
    return dist;
}

// ---------- Variação 2: BFS em grid ('#' = parede) ----------
int dx[] = {1, -1, 0, 0}, dy[] = {0, 0, 1, -1};
vector<vector<int>> bfsGrid(const vector<string>& g, int sx, int sy){
    int L = g.size(), C = g[0].size();
    vector<vector<int>> d(L, vector<int>(C, -1));
    queue<pair<int,int>> q;
    d[sx][sy] = 0; q.push({sx, sy});
    while (!q.empty()){
        auto [x, y] = q.front(); q.pop();
        for (int k = 0; k < 4; k++){
            int nx = x + dx[k], ny = y + dy[k];
            if (nx < 0 || ny < 0 || nx >= L || ny >= C) continue; // fora do mapa
            if (g[nx][ny] == '#' || d[nx][ny] != -1) continue;    // parede ou já visto
            d[nx][ny] = d[x][y] + 1;
            q.push({nx, ny});
        }
    }
    return d;
}

// ---------- Variação 3: grafo implícito (Homework_3/B(BFS).cpp) ----------
// Os vértices são estados (aqui, números até MAXN) e as arestas são as operações permitidas:
//   if (top*2 <= MAXN && dist[top*2] == -1) { dist[top*2] = dist[top] + 1; fila.push(top*2); }
//   if (top-1 >= 1   && dist[top-1] == -1) { dist[top-1] = dist[top] + 1; fila.push(top-1); }
// Resposta: dist[alvo]. Lembre de limitar o espaço de estados (MAXN) para não explodir.

int main(){

    ios_base::sync_with_stdio(false);
    cin.tie(0);

    int n, m; cin >> n >> m;

    vector<int> adj[n + 1];      // lista de adjacência (vetor de tamanho variável: extensão do g++)
    vector<int> dist(n + 1, -1); // -1 = ainda não visitado

    for (int i = 0; i < m; i++){
        int u, v; cin >> u >> v;

        adj[u].push_back(v);
        adj[v].push_back(u);     // não direcionado: nos dois sentidos
    }

    dist[1] = 0; //ORIGEM
    queue<int> an_dist;

    an_dist.push(1);

    vector<int> pai(n + 1, 0);   // pai[v] = de quem v foi descoberto (para reconstruir o caminho)

    while (!an_dist.empty()){
        int b = an_dist.front();
        an_dist.pop();

        for (int v : adj[b]){
            if (dist[v] == -1){      // primeira vez que v aparece = menor distância
                dist[v] = dist[b] + 1;
                an_dist.push(v);
                pai[v] = b;
            }
        }
    }

    if (dist[n] == -1){
        cout << "IMPOSSIBLE" << endl;
        return 0;
    }

    vector<int> caminho;             // volta de n até 1 pelos pais (pai da origem = 0 para o laço)
    for (int v = n; v != 0; v = pai[v]){
        caminho.push_back(v);
    }

    reverse(all(caminho));           // estava de trás para frente

    // Atenção: caminho.size() é a quantidade de VÉRTICES do caminho (= dist[n] + 1), que é o que o
    // Message Route pede. O número de arestas (distância) é dist[n].
    cout << "Distância até N: " << caminho.size() << endl;
    cout << "Caminho até N: "; for (int v : caminho) {cout << v << " ";}; cout << endl;

    return 0;
}
