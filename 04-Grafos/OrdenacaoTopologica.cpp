/*
 * OrdenacaoTopologica (algoritmo de Kahn)
 * O que resolve: ordenar tarefas com dependências (a antes de b) num grafo DIRECIONADO;
 *   detectar ciclo em grafo direcionado; DP em DAG (contar caminhos, maior caminho);
 *   descobrir uma ordem de letras a partir de palavras ordenadas (dicionário alienígena).
 * Ideia: grau[v] = quantas arestas chegam em v. Começa com todos de grau 0 na fila; ao tirar
 *   um vértice, "apaga" suas arestas (grau dos filhos--) e quem chega a 0 entra na fila.
 *   Se no fim a ordem tiver menos de n vértices, sobrou um ciclo (IMPOSSIBLE).
 * Complexidade: O(n + m).
 * Variações:
 *   - Menor ordem lexicográfica: troque queue por priority_queue<int, vector<int>, greater<int>>.
 *   - Ordem ÚNICA? (Homework_3/I.cpp): em todo passo a fila precisa ter exatamente 1 vértice;
 *     se tiver 2 ou mais, existem duas ordens válidas.
 *   - Dicionário alienígena (Homework_3/P.cpp): para palavras consecutivas, a primeira letra
 *     diferente dá a aresta p1[i] -> p2[i]; se p2 é prefixo de p1 e é menor, é impossível.
 *     Rode Kahn nas 26 letras; se a ordem tiver menos de 26, há ciclo (Impossible).
 *   - DP em DAG (Homework_5/J.cpp): processando na ordem topológica, ways[filho] += ways[pai]
 *     (contar caminhos), ou best[filho] = max(best[filho], best[pai] + 1) (maior caminho).
 * Origem: Homework_3/I.cpp, Homework_3/P.cpp, Homework_5/J.cpp.
 */
#include <bits/stdc++.h>
using namespace std;
#define endl '\n'
#define ll long long

const ll MOD = 1e9 + 7;
vector<vector<int>> adj;
vector<int> grau;

vector<int> kahn(int n){
    vector<int> g = grau, ordem;           // cópia: kahn pode ser chamado de novo
    queue<int> fila;
    for (int i = 1; i <= n; i++) if (g[i] == 0) fila.push(i);
    while (!fila.empty()){
        int a = fila.front(); fila.pop();
        ordem.push_back(a);
        for (int v : adj[a]){
            g[v]--;
            if (g[v] == 0) fila.push(v);    // todas as dependências de v já saíram
        }
    }
    return ordem;                           // ordem.size() < n => tem ciclo
}

// DP em DAG: número de caminhos de 1 até cada vértice (mod)
vector<ll> contaCaminhos(int n, const vector<int>& ordem){
    vector<ll> ways(n + 1, 0);
    ways[1] = 1;
    for (int a : ordem)
        for (int v : adj[a]) ways[v] = (ways[v] + ways[a]) % MOD;
    return ways;
}

int main(){

    ios_base::sync_with_stdio(false);
    cin.tie(0);

    // Course Schedule: n cursos, m requisitos "a antes de b"
    int n, m; cin >> n >> m;
    adj.assign(n + 1, {});
    grau.assign(n + 1, 0);
    for (int i = 0; i < m; i++){
        int a, b; cin >> a >> b;
        adj[a].push_back(b);
        grau[b]++;
    }
    auto ordem = kahn(n);
    if ((int)ordem.size() < n){ cout << "IMPOSSIBLE" << endl; return 0; }
    for (int v : ordem) cout << v << " ";
    cout << endl;

    return 0;
}
