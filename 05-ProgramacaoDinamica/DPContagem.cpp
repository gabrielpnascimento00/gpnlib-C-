/*
 * DPContagem (contar maneiras de formar uma soma)
 * O que resolve: quantas sequências de jogadas de dado (1..6) somam n (Dice Combinations);
 *   quantas formas de pagar x com moedas (ordem importa ou não).
 * Ideia: dp[s] = maneiras de formar a soma s. dp[0] = 1 (soma vazia).
 *   dp[s] = soma de dp[s - i] para cada valor i possível como ÚLTIMO passo.
 * Complexidade: O(n * k), k = quantidade de valores possíveis.
 * Cuidados: % MOD a cada soma. Ordem dos laços:
 *   - ordem IMPORTA (1+2 != 2+1): for s { for moeda }     (é o caso do dado)
 *   - ordem NÃO importa (só o multiconjunto): for moeda { for s = moeda..x }
 *   Com n até 10^18 a recorrência é linear: use exponenciação de matrizes
 *   (07-Matematica/ExponenciacaoMatrizes.cpp, Homework_7/D.cpp).
 * Origem: Homework_5/A.cpp.
 */
#include <bits/stdc++.h>
using namespace std;
#define endl '\n'
#define ll long long

const ll MOD = 1e9 + 7;

// ordem importa (Coin Combinations I)
ll contaOrdenado(int x, const vector<int>& moedas){
    vector<ll> dp(x + 1, 0);
    dp[0] = 1;
    for (int s = 1; s <= x; s++)
        for (int c : moedas) if (c <= s) dp[s] = (dp[s] + dp[s - c]) % MOD;
    return dp[x];
}

// ordem não importa (Coin Combinations II)
ll contaSemOrdem(int x, const vector<int>& moedas){
    vector<ll> dp(x + 1, 0);
    dp[0] = 1;
    for (int c : moedas)
        for (int s = c; s <= x; s++) dp[s] = (dp[s] + dp[s - c]) % MOD;
    return dp[x];
}

int main(){

    ios_base::sync_with_stdio(false);
    cin.tie(0);

    // Dice Combinations
    ll n; cin >> n;
    vector<ll> dp(n + 1, 0);
    dp[0] = 1;
    for (int soma = 1; soma <= n; soma++){
        for (int i = 1; i <= 6 && i <= soma; i++){ // último dado deu i
            dp[soma] = (dp[soma] + dp[soma - i]) % MOD;
        }
    }
    cout << dp[n] << endl;

    return 0;
}
