/*
 * AtribuicaoBitmask (emparelhamento com popcount como índice)
 * O que resolve: N pessoas e N tarefas (N <= 20 ou 21): menor custo de atribuição, ou
 *   quantas atribuições perfeitas existem (Matching: homens x mulheres compatíveis).
 * Ideia: a máscara guarda as TAREFAS já usadas; a próxima pessoa é popcount(mask)
 *   (se já usei k tarefas, as pessoas 0..k-1 já foram atendidas). Economiza uma dimensão.
 *   Contar: dp[0] = 1, dp[mask | 1<<t] += dp[mask] se compatível.
 *   Custo mínimo: dp[mask | 1<<t] = min(..., dp[mask] + c[p][t]).
 * Complexidade: O(n * 2^n).
 * Cuidados: % MOD na contagem. Se N > 21, não é bitmask: Húngaro ou fluxo.
 *   Lados de tamanhos diferentes: faça a máscara sobre o lado MENOR.
 * Origem: Homework_6/M.cpp (Matching, AtCoder DP O) e relatório Contest_7 (seção 5).
 */
#include <bits/stdc++.h>
using namespace std;
#define endl '\n'
#define ll long long

const int MOD = 1e9 + 7;
const ll INF = 1e18;

// menor custo: c[p][t] = custo da pessoa p fazer a tarefa t
ll atribuicaoMinima(int n, const vector<vector<ll>>& c){
    vector<ll> dp(1 << n, INF);
    dp[0] = 0;
    for (int mask = 0; mask < (1 << n) - 1; mask++){
        if (dp[mask] == INF) continue;
        int p = __builtin_popcount(mask);              // próxima pessoa
        for (int t = 0; t < n; t++){
            if (mask & (1 << t)) continue;             // tarefa já usada
            dp[mask | (1 << t)] = min(dp[mask | (1 << t)], dp[mask] + c[p][t]);
        }
    }
    return dp[(1 << n) - 1];
}

int main(){

    ios_base::sync_with_stdio(false);
    cin.tie(0);

    int n; cin >> n;
    vector<vector<int>> matriz(n, vector<int>(n)); // matriz[homem][mulher] = 1 se compatíveis
    for (auto& linha : matriz) for (auto& x : linha) cin >> x;

    vector<int> dp(1 << n, 0);
    dp[0] = 1;
    for (int mask = 0; mask < (1 << n); mask++){
        if (!dp[mask]) continue;
        int homem = __builtin_popcount(mask);          // próximo homem a emparelhar
        if (homem >= n) continue;
        for (int mulher = 0; mulher < n; mulher++){
            if (!((mask >> mulher) & 1) && matriz[homem][mulher]){ // livre e compatível
                int prox_mask = mask | (1 << mulher);
                dp[prox_mask] = (dp[prox_mask] + dp[mask]) % MOD;
            }
        }
    }
    cout << dp[(1 << n) - 1] << endl;

    return 0;
}
