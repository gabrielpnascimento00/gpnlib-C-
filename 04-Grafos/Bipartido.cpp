/*
 * Bipartido (2-coloração com DFS)
 * O que resolve: dividir os vértices em 2 grupos sem aresta dentro do mesmo grupo
 *   (Building Teams); qualquer problema de "cada conflito tem que ficar em lados diferentes".
 *   Um grafo é bipartido <=> não tem ciclo ímpar.
 * Ideia: pinta a origem com 1; cada vizinho recebe a cor oposta. Se um vizinho já tem a
 *   MESMA cor do vértice atual, é impossível. Rode a partir de todo vértice ainda sem cor
 *   (o grafo pode ser desconexo).
 * Complexidade: O(n + m).
 * Onde apareceu:
 *   - Homework_3/C.cpp (Building Teams): este código.
 *   - Homework_3/K.cpp (estradas dentro/fora do círculo): monta um GRAFO DE CONFLITOS
 *     (aresta entre estradas i e j que se cruzam: a < c < b < d) e 2-colore:
 *     cor 0 = dentro ('i'), cor 1 = fora ('o').
 * Origem: Homework_3/C.cpp.
 */
#include <bits/stdc++.h>
using namespace std;
#define endl '\n'
#define ll long long

vector<vector<int>> adj;
vector<int> cor; // -1 = sem cor, 0 ou 1

bool DFS_check(int a){
    for (int v : adj[a]){
        if (cor[v] == -1){
            cor[v] = !cor[a];               // cor oposta
            if (!DFS_check(v)) return false;
        } else if (cor[v] == cor[a]){       // vizinho com a mesma cor: ciclo ímpar
            return false;
        }
    }
    return true;
}

int main(){

    ios_base::sync_with_stdio(false);
    cin.tie(0);

    int n, m; cin >> n >> m;
    adj.assign(n + 1, {});
    cor.assign(n + 1, -1);
    for (int i = 0; i < m; i++){
        int a, b; cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    for (int i = 1; i <= n; i++){
        if (cor[i] == -1){                  // componente ainda não pintada
            cor[i] = 0;
            if (!DFS_check(i)){ cout << "IMPOSSIBLE" << endl; return 0; }
        }
    }
    for (int i = 1; i <= n; i++) cout << cor[i] + 1 << " "; // time 1 ou 2
    cout << endl;

    return 0;
}
