/*
 * DiametroArvore (duas BFS)
 * O que resolve: maior distância entre dois vértices de uma árvore (diâmetro); para cada
 *   vértice, a distância até o vértice mais longe dele (Tree Distances I); escolher 3 vértices
 *   cujos caminhos cobrem o máximo de arestas.
 * Ideia: BFS de qualquer vértice -> o mais longe (A) é ponta de um diâmetro. BFS de A -> o mais
 *   longe (B) é a outra ponta; dist(A, B) é o diâmetro. O vértice mais longe de qualquer v é
 *   sempre A ou B, então resposta(v) = max(distA[v], distB[v]).
 * Complexidade: O(n) (três BFS).
 * Cuidados: só vale para ÁRVORE (n - 1 arestas, conexa). Com pesos, troque a BFS por DFS somando pesos.
 * Onde apareceu:
 *   - Homework_3/F.cpp (Tree Distances I): este main.
 *   - Homework_3/J.cpp (3 vértices, máximo de arestas cobertas): vértices do diâmetro são os i com
 *     distA[i] + distB[i] == diâmetro; BFS multi-origem a partir deles; o terceiro vértice é o
 *     mais longe do caminho (fora A e B); resposta = diâmetro + essa distância (função abaixo).
 */
#include <bits/stdc++.h>
using namespace std;
#define endl '\n'
#define all(x) x.begin(), x.end()

vector<vector<int>> adj;

vector<int> BFS(const vector<int>& origens, int n){ // várias origens possíveis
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

int maisLonge(const vector<int>& dist){ return max_element(all(dist)) - dist.begin(); }

// Homework_3/J.cpp: devolve {arestas cobertas, {A, B, C}}
pair<int, vector<int>> tresVertices(int n){
    int A = maisLonge(BFS({1}, n));
    auto distA = BFS({A}, n);
    int B = maisLonge(distA);
    auto distB = BFS({B}, n);
    int diam = distA[B];
    vector<int> noDiametro;
    for (int i = 1; i <= n; i++) if (distA[i] + distB[i] == diam) noDiametro.push_back(i);
    auto d = BFS(noDiametro, n);
    int C = -1;
    for (int v = 1; v <= n; v++){
        if (v == A || v == B) continue;            // trata a árvore inteira ser o diâmetro
        if (C == -1 || d[v] > d[C]) C = v;
    }
    return {diam + d[C], {A, B, C}};
}

int main(){

    ios_base::sync_with_stdio(false);
    cin.tie(0);

    int n; cin >> n;
    adj.assign(n + 1, {});
    for (int i = 0; i < n - 1; i++){
        int x, y; cin >> x >> y;
        adj[x].push_back(y);
        adj[y].push_back(x);
    }
    int A = maisLonge(BFS({1}, n));     // ponta 1 do diâmetro
    auto distA = BFS({A}, n);
    int B = maisLonge(distA);            // ponta 2 do diâmetro
    auto distB = BFS({B}, n);
    // diâmetro = distA[B]
    for (int i = 1; i <= n; i++) cout << max(distA[i], distB[i]) << (i < n ? " " : "\n");

    return 0;
}
