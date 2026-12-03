/*
 * Dijkstra
 * O que resolve: menor distância (soma de pesos NÃO negativos) de uma origem até todos os vértices.
 * Ideia: fila de prioridade com (distância, vértice); sempre expande o vértice de menor
 *   distância ainda não finalizado e tenta melhorar (relaxar) os vizinhos.
 *   "if (peso_total > dist[vert]) continue;" pula entradas velhas da fila (lazy deletion).
 * Complexidade: O((n + m) log m).
 * Cuidados: pesos negativos -> Bellman-Ford. dist em long long com INF = 1e18.
 *   CORRIGIDO em relação ao Estudos/dijkstra.cpp: faltava dist[inicio] = 0 e dist era vector<int>.
 * Variações:
 *   - Dijkstra com estados (Homework_4/E.cpp, Flight Discount): o vértice vira (v, cupons usados);
 *     dist[v][c]. De cada aresta sai a transição normal e, se c < max, a com custo/2 e c + 1.
 *   - Produto de pesos >= 1 (Contest_5/E.cpp): minimizar produto = minimizar soma de log(peso)
 *     (use long double).
 *   - Caminho: guarde pai[vizinho] = vert ao relaxar e volte do destino (como na BFS).
 * Origem: Homework_4/Estudos/dijkstra.cpp (código original comentado e corrigido).
 */
#include <bits/stdc++.h>
using namespace std;
#define endl '\n'
#define ll long long

//Resolve: Distancia de todos os vertices ate o inicio com o menor peso

const ll INF = 1e18;

// adj[v] = lista de (peso, vizinho)
void dijkstra(int inicio, vector<vector<pair<ll, int>>>& adj, vector<ll>& dist){

    priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<>> fila; // menor distância no topo

    dist[inicio] = 0;
    fila.push({0, inicio});

    while (!fila.empty()){
        auto [peso_total, vert] = fila.top();
        fila.pop();

        if (peso_total > dist[vert]){continue;} // entrada desatualizada

        for (auto [peso, vizinho] : adj[vert]){
            if (dist[vizinho] > peso_total + peso){ // achou caminho melhor
                dist[vizinho] = peso_total + peso;
                fila.push({dist[vizinho], vizinho});
            }
        }
    }
}

// Variação: Flight Discount (Homework_4/E.cpp). adj2[v] = (vizinho, custo). qte_max cupons.
ll dijkstraCupom(int n, vector<vector<pair<int, ll>>>& adj2, int qte_max){
    vector<vector<ll>> dist(n + 1, vector<ll>(qte_max + 1, INF)); // dist[vértice][cupons usados]
    priority_queue<tuple<ll,int,int>, vector<tuple<ll,int,int>>, greater<>> fila;
    dist[1][0] = 0;
    fila.push({0, 1, 0}); // (total, vértice, cupons)
    while (!fila.empty()){
        auto [total, ver, cupons] = fila.top(); fila.pop();
        if (total > dist[ver][cupons]) continue;
        for (auto [viz, custo] : adj2[ver]){
            if (dist[viz][cupons] > total + custo){                       // sem cupom
                dist[viz][cupons] = total + custo;
                fila.push({dist[viz][cupons], viz, cupons});
            }
            if (cupons < qte_max && dist[viz][cupons + 1] > total + custo / 2){ // usa cupom
                dist[viz][cupons + 1] = total + custo / 2;
                fila.push({dist[viz][cupons + 1], viz, cupons + 1});
            }
        }
    }
    return *min_element(dist[n].begin(), dist[n].end());
}

int main(){

    ios_base::sync_with_stdio(false);
    cin.tie(0);

    // Shortest Routes I: n cidades, m voos direcionados a -> b com custo c
    int n, m; cin >> n >> m;
    vector<vector<pair<ll, int>>> adj(n + 1);
    for (int i = 0; i < m; i++){
        int a, b; ll c; cin >> a >> b >> c;
        adj[a].push_back({c, b});
    }
    vector<ll> dist(n + 1, INF);
    dijkstra(1, adj, dist);
    for (int i = 1; i <= n; i++) cout << dist[i] << " ";
    cout << endl;

    return 0;
}
