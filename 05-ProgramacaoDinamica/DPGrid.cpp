/*
 * DPGrid (caminhos em grade)
 * O que resolve: quantos caminhos do canto (0,0) ao (n-1,n-1) andando só para baixo/direita,
 *   evitando armadilhas '*' (Grid Paths); mesma estrutura para menor/maior soma de caminho.
 * Ideia: dp[i][j] = dp[i-1][j] + dp[i][j-1] (de onde dá para ter vindo); armadilha = 0.
 *   Duas formas: iterativa (bottom-up, preferível) e recursiva com memo (top-down).
 * Complexidade: O(n²).
 * Cuidados: % MOD; se a casa inicial for armadilha a resposta é 0 (a iterativa abaixo trata);
 *   na recursiva, memo = -1 significa "não calculado".
 * Origem: Homework_5/D (iterativo).cpp e Homework_5/D (recursivo).cpp.
 */
#include <bits/stdc++.h>
using namespace std;
#define endl '\n'
#define ll long long

const ll MOD = 1e9 + 7;
int n;
vector<string> mapa;
vector<vector<ll>> memo;

// Versão recursiva (top-down): caminhos de (lin, col) até o fim
ll caminhos(int lin, int col){
    if (lin >= n || col >= n || mapa[lin][col] == '*') return 0;
    if (lin == n - 1 && col == n - 1) return 1;
    if (memo[lin][col] != -1) return memo[lin][col];
    return memo[lin][col] = (caminhos(lin + 1, col) + caminhos(lin, col + 1)) % MOD;
}

int main(){

    ios_base::sync_with_stdio(false);
    cin.tie(0);

    cin >> n;
    mapa.resize(n);
    for (auto& linha : mapa) cin >> linha;

    // Versão iterativa (bottom-up)
    vector<vector<ll>> dp(n, vector<ll>(n, 0));
    dp[0][0] = 1;
    for (int i = 0; i < n; i++){
        for (int j = 0; j < n; j++){
            if (mapa[i][j] == '*'){ dp[i][j] = 0; continue; }
            if (i > 0) dp[i][j] += dp[i - 1][j]; // veio de cima
            if (j > 0) dp[i][j] += dp[i][j - 1]; // veio da esquerda
            dp[i][j] %= MOD;
        }
    }
    cout << dp[n - 1][n - 1] << endl;

    // memo.assign(n, vector<ll>(n, -1)); cout << caminhos(0, 0) << endl;

    return 0;
}
