/*
 * Mochila (Knapsack 0/1)
 * O que resolve: escolher itens (cada um no máximo uma vez) com peso total <= W maximizando valor.
 *   Versão 1 (peso pequeno, W <= ~10^5): dp sobre o PESO.
 *   Versão 2 (W enorme, até 10^9, mas soma dos valores pequena ~10^5): dp sobre o VALOR,
 *   guardando o MENOR peso para atingir cada valor (Knapsack 2).
 * Ideia: para cada item, pegar ou não pegar.
 *   V1: dp[w] = max(dp[w], dp[w - peso] + valor), w DECRESCENTE (senão usa o item 2 vezes).
 *   V2: dp[v] = menor peso com valor exatamente v; resposta = maior v com dp[v] <= W.
 * Complexidade: V1 O(N * W); V2 O(N * soma dos valores).
 * Cuidados: para itens ilimitados (unbounded), percorra w CRESCENTE.
 *   A versão recursiva do Homework (dp[item][peso]) gasta N * W de memória (100 * 10^5 ll = 80 MB);
 *   a iterativa 1D abaixo gasta só W.
 * Recursiva original (Homework_5/E.cpp):
 *   solve(item, cap) = max(solve(item+1, cap), valor[item] + solve(item+1, cap - peso[item]))
 * Origem: Homework_5/E.cpp (Knapsack 1) e Homework_5/G.cpp (Knapsack 2).
 */
#include <bits/stdc++.h>
using namespace std;
#define endl '\n'
#define ll long long

const ll INF = 1e18;

// V1: dp sobre o peso
ll mochilaPeso(const vector<ll>& pesos, const vector<ll>& valores, int W){
    vector<ll> dp(W + 1, 0); // dp[w] = maior valor com peso <= w
    for (int i = 0; i < (int)pesos.size(); i++)
        for (int w = W; w >= pesos[i]; w--)          // decrescente: item usado no máximo 1 vez
            dp[w] = max(dp[w], dp[w - pesos[i]] + valores[i]);
    return dp[W];
}

// V2: dp sobre o valor
ll mochilaValor(const vector<ll>& pesos, const vector<ll>& valores, ll W){
    ll soma = accumulate(valores.begin(), valores.end(), 0LL);
    vector<ll> dp(soma + 1, INF); // dp[v] = menor peso para valor exatamente v
    dp[0] = 0;
    for (int i = 0; i < (int)pesos.size(); i++)
        for (ll v = soma; v >= valores[i]; v--)
            if (dp[v - valores[i]] != INF) dp[v] = min(dp[v], dp[v - valores[i]] + pesos[i]);
    for (ll v = soma; v >= 0; v--) if (dp[v] <= W) return v;
    return 0;
}

int main(){

    ios_base::sync_with_stdio(false);
    cin.tie(0);

    // Entrada AtCoder: N W, depois N linhas "peso valor"
    int N; ll W; cin >> N >> W;
    vector<ll> pesos(N), valores(N);
    for (int i = 0; i < N; i++) cin >> pesos[i] >> valores[i];
    if (W <= 100000) cout << mochilaPeso(pesos, valores, W) << endl;
    else cout << mochilaValor(pesos, valores, W) << endl;

    return 0;
}
