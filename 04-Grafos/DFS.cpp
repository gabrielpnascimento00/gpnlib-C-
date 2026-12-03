/*
 * DFS (busca em profundidade)
 * O que resolve: quem é alcançável a partir de um vértice; componentes conexas e quantas
 *   arestas faltam para ligar tudo; detectar ciclo em grafo não direcionado ("é árvore?");
 *   flood fill em grid; caminhar num grafo funcional até sair ou entrar em loop.
 * Ideia: recursão: marca o vértice e chama a DFS em cada vizinho ainda não visitado.
 * Complexidade: O(n + m).
 * Cuidados: recursão profunda (n ~ 10^5 a 10^6 numa linha) pode estourar a pilha em alguns
 *   juízes; aí use pilha explícita (stack) ou BFS. Zere visitado entre casos de teste.
 * Onde apareceu (variações abaixo):
 *   - Homework_3/A.cpp (Building Roads): conta componentes; resposta = componentes - 1,
 *     ligando o representante de cada componente ao do próximo.
 *   - Contest_4/E.cpp: é árvore? <=> conexo e sem ciclo (equivale a conexo e m == n - 1).
 *   - Homework_3/D.cpp: DFS em grid (flood fill).
 *   - Homework_3/E.cpp: robô seguindo setas no grid = grafo funcional (cada casa tem 1 saída).
 * Ver também: Bipartido.cpp (DFS colorindo), BFS.cpp, OrdenacaoTopologica.cpp.
 * Origem: Homework_3/Estudos/DFS.cpp (código original, só comentado).
 */
#include <bits/stdc++.h>
using namespace std;
#define endl '\n'

const int MAXN = 2e5 + 5; // CORRIGIDO: era 2e5, e o vértice 2*10^5 (1-indexado) ficava fora do vetor
vector<int> adj[MAXN];
bool visitado[MAXN];
int alcancados = 0;

void prox(int a){
    visitado[a] = true;
    alcancados++;

    for (int v : adj[a]){
        if (!visitado[v]){
            prox(v);
        }
    }
}

// ---------- Variação 1: componentes conexas (Homework_3/A.cpp) ----------
// Devolve um representante por componente. Arestas faltando = representantes - 1.
vector<int> componentes(int n){
    vector<int> repr;
    for (int i = 1; i <= n; i++){
        if (!visitado[i]){ prox(i); repr.push_back(i); }
    }
    return repr; // ligue repr[i] com repr[i+1]
}

// ---------- Variação 2: ciclo em grafo NÃO direcionado (Contest_4/E.cpp) ----------
// Achar um vizinho já visitado que não é o pai = ciclo. (Com arestas repetidas, conte multiplicidade.)
bool temCiclo(int v, int pai){
    visitado[v] = true;
    for (int u : adj[v]){
        if (!visitado[u]){ if (temCiclo(u, v)) return true; }
        else if (u != pai) return true;
    }
    return false;
}

// ---------- Variação 3: flood fill em grid (Homework_3/D.cpp) ----------
int L, C;
vector<string> mapa;
vector<vector<bool>> vis;
void dfsGrid(int x, int y){
    if (x < 0 || y < 0 || x >= L || y >= C) return;  // fora
    if (vis[x][y] || mapa[x][y] == '#') return;       // já visto ou parede
    vis[x][y] = true;
    dfsGrid(x + 1, y); dfsGrid(x - 1, y); dfsGrid(x, y + 1); dfsGrid(x, y - 1);
}

// ---------- Variação 4: grafo funcional (cada vértice tem UMA saída) (Homework_3/E.cpp) ----------
// nxt[v] = próximo vértice, ou -1 se sai do mapa. Guarda em que passo cada vértice foi visto:
// ao rever um vértice v, os passos antes do loop = ordem[v] e o loop tem passo_atual - ordem[v].
pair<int,int> caminhaFuncional(int ini, const vector<int>& nxt){
    map<int,int> ordem; // vértice -> passo em que foi visitado
    int v = ini, passo = 0;
    while (v != -1 && !ordem.count(v)){ ordem[v] = passo++; v = nxt[v]; }
    if (v == -1) return {passo, 0};                  // saiu depois de 'passo' passos
    return {ordem[v], passo - ordem[v]};             // {passos antes do loop, tamanho do loop}
}

int main(){
    
    ios_base::sync_with_stdio(false);
    cin.tie(0);

    int n, m, a, b; cin >> n >> m >> a >> b; //a = inicio, b = fim, n = vertices, m = arestas

    for (int i = 0; i < m; i++){
        int u, v; cin >> u >> v;

        adj[u].push_back(v);
        adj[v].push_back(u); //Como é não direcionado se adiciona nos dois sentidos
    }

    prox(a);

    cout << b << " foi visitado? ";
    if (visitado[b]){cout << "Sim" << endl;} else {cout << "Não" << endl;};
    cout << "Quantos foram alcançados: " << alcancados << endl;

    return 0;
}
