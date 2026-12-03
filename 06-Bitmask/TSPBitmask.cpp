/*
 * TSPBitmask (dp[mask][last]: caixeiro viajante e caminhos hamiltonianos)
 * O que resolve: melhor ordem de visitar N <= 20 lugares (ciclo ou caminho), contar caminhos
 *   hamiltonianos (Hamiltonian Flights), escolher a melhor sequência de m itens com bônus entre
 *   consecutivos (Kefa and Dishes).
 * Ideia: dois caminhos que visitaram o MESMO conjunto e terminam no MESMO vértice têm o mesmo
 *   futuro. Estado (conjunto visitado, último vértice): n * 2^n estados, n transições cada.
 * Complexidade: O(n² * 2^n) tempo; memória n * 2^n (int dp[1<<20][20] = 80 MB; ll = 160 MB).
 * Adaptações:
 *   - caminho sem voltar: resposta = min(dp[cheia][last]) sem somar g[last][0];
 *   - começo livre: dp[1 << i][i] = custo inicial de i, para todo i;
 *   - contar: min vira soma (mod), base dp[1][0] = 1 (função hamiltonianos abaixo);
 *   - maximizar com exatamente m itens (Homework_6/K.cpp): dp[1<<i][i] = a[i],
 *     transição dp[mask | 1<<p][p] = max(..., dp[mask][a] + a[p] + regra[a][p]),
 *     resposta = max sobre masks com popcount == m.
 *   - reconstruir a rota: guarde pai[mask][last].
 * Cuidados: pule estados inalcançáveis (INF ou 0); com n <= 10, next_permutation basta.
 * Origem: Homework_6/E.cpp (Hamiltonian Flights), Homework_6/K.cpp, relatório Contest_7 (seção 6).
 */
#include <bits/stdc++.h>
using namespace std;
#define endl '\n'
#define ll long long

const int INF = 1e9;
const int MOD = 1e9 + 7;

// Menor ciclo que começa e termina no vértice 0 visitando todos (g = matriz de custos)
int tsp(int n, const vector<vector<int>>& g){
    int cheia = (1 << n) - 1;
    vector<vector<int>> dp(1 << n, vector<int>(n, INF));
    dp[1][0] = 0;                                     // só o 0 visitado, parado nele
    for (int mask = 1; mask <= cheia; mask++){
        if (!(mask & 1)) continue;                    // todo caminho contém o 0
        for (int last = 0; last < n; last++){
            if (!(mask & (1 << last)) || dp[mask][last] >= INF) continue;
            for (int nxt = 0; nxt < n; nxt++){
                if (mask & (1 << nxt)) continue;
                int& alvo = dp[mask | (1 << nxt)][nxt];
                alvo = min(alvo, dp[mask][last] + g[last][nxt]);
            }
        }
    }
    int ans = INF;
    for (int last = 0; last < n; last++) ans = min(ans, dp[cheia][last] + g[last][0]);
    return ans;
}

int dp[1 << 20][20]; // global: não cabe na pilha

int main(){

    ios_base::sync_with_stdio(false);
    cin.tie(0);

    // Hamiltonian Flights: rotas de 1 até n passando por todas as cidades uma vez
    int n, q; cin >> n >> q;
    vector<vector<int>> adj(n);
    for (int i = 0; i < q; i++){
        int a, b; cin >> a >> b;
        adj[a - 1].push_back(b - 1);                  // 0-indexado
    }
    dp[1][0] = 1;
    for (int mask = 1; mask < (1 << n); mask++){
        if (!(mask & 1)) continue;                                        // tem que conter a origem
        if ((mask & (1 << (n - 1))) && mask != (1 << n) - 1) continue;    // destino só no final
        for (int cid = 0; cid < n; cid++){
            if (dp[mask][cid] == 0 || !(mask & (1 << cid))) continue;     // inalcançável
            for (int v : adj[cid]){
                if (mask & (1 << v)) continue;                            // já visitada
                int prox_mask = mask | (1 << v);
                dp[prox_mask][v] = (dp[prox_mask][v] + dp[mask][cid]) % MOD;
            }
        }
    }
    cout << dp[(1 << n) - 1][n - 1] << endl;

    return 0;
}
