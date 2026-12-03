/*
 * BellmanFord
 * O que resolve: menor distância com pesos NEGATIVOS; detectar ciclo negativo (e imprimir ele);
 *   maior caminho (troque o sinal dos pesos) detectando ciclo positivo.
 * Ideia: relaxa TODAS as arestas n - 1 vezes (um menor caminho simples tem no máximo n - 1
 *   arestas). Se na n-ésima rodada ainda melhorar alguma distância, existe ciclo negativo.
 *   Parar cedo quando uma rodada não muda nada deixa bem mais rápido na prática.
 * Complexidade: O(n * m).
 * Cuidados: "if (dist[a] == INF) continue" evita relaxar a partir de quem não foi alcançado
 *   (INF + peso negativo daria um valor falso). Para achar ciclo em QUALQUER lugar do grafo,
 *   comece com dist = 0 para todos (como uma origem virtual ligada a todos).
 * Variações:
 *   - Homework_4/M.cpp (Cycle Finding): achaCicloNegativo abaixo. Guarda pai[] e o último vértice
 *     relaxado x na n-ésima rodada; anda n vezes x = pai[x] (garante estar DENTRO do ciclo) e
 *     segue os pais até voltar em x.
 *   - Homework_4/P.cpp (High Score, maior caminho de 1 a n): pesos com sinal trocado; mantenha só
 *     arestas cujos dois vértices são alcançáveis a partir de 1 (BFS) E chegam em n (BFS no grafo
 *     reverso). Se ainda houver ciclo negativo -> -1; senão resposta = -dist[n].
 * Origem: Homework_4/Estudos/bellman_ford.cpp (código original, só comentado) e Homework_4/M.cpp.
 */
#include <bits/stdc++.h>
using namespace std;
#define endl '\n'
#define ll long long

const ll INF = 1e18;
vector<tuple<int, int, ll>> arestas; // (a, b, peso) a -> b

// true se existe ciclo negativo alcançável a partir da origem; dist recebe as distâncias
bool bellman_ford(int origem, int tamanho, vector<ll>& dist){
    dist.assign(tamanho + 1, INF);
    dist[origem] = 0;

    for (int i = 1; i <= tamanho - 1; i++){ //n - 1 rodadas
        bool mudou = false;

        for (auto [a, b, peso] : arestas){
            
            if (dist[a] == INF){continue;} //Nao chegou em 'a' ainda

            if (dist[a] + peso < dist[b]){ //Achou caminho melhor ate b
                dist[b] = dist[a] + peso;
                mudou = true;
            }
        }

        if (!mudou){return false;} //Estabilizou: nao tem ciclo negativo
    }

    for (auto [a, b, peso] : arestas){
        if ((dist[a] != INF) && (dist[a] + peso < dist[b])){ //Ainda melhora depois de n-1 rodadas: ciclo negativo
            return true;
        }
    }
    return false; //Se nao tem como melhorar a distancia, quer dizer que nao tem o ciclo
}

// Homework_4/M.cpp: devolve os vértices de um ciclo negativo (fechando no primeiro) ou vazio
vector<int> achaCicloNegativo(int n){
    vector<ll> dist(n + 1, 0);       // origem virtual: todos começam com 0
    vector<int> pai(n + 1, -1);
    int x = -1;
    for (int i = 1; i <= n; i++){
        x = -1;
        for (auto [a, b, peso] : arestas){
            if (dist[a] + peso < dist[b]){ dist[b] = dist[a] + peso; pai[b] = a; x = b; }
        }
        if (x == -1) return {};      // rodada sem mudança: sem ciclo
    }
    for (int i = 0; i < n; i++) x = pai[x]; // agora x está dentro do ciclo
    vector<int> ciclo;
    for (int v = x; ; v = pai[v]){
        ciclo.push_back(v);
        if (v == x && ciclo.size() > 1) break;
    }
    reverse(ciclo.begin(), ciclo.end());
    return ciclo;
}

int main(){

    ios_base::sync_with_stdio(false);
    cin.tie(0);

    // Cycle Finding: imprime YES e um ciclo negativo, ou NO
    int n, m; cin >> n >> m;
    for (int i = 0; i < m; i++){
        int a, b; ll c; cin >> a >> b >> c;
        arestas.push_back({a, b, c});
    }
    auto ciclo = achaCicloNegativo(n);
    if (ciclo.empty()){ cout << "NO" << endl; return 0; }
    cout << "YES" << endl;
    for (int v : ciclo) cout << v << " ";
    cout << endl;

    return 0;
}
