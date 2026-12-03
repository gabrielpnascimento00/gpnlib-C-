/*
 * ForcaBrutaSubconjuntos (enumerar subconjuntos com bitmask)
 * O que resolve: "teste todas as escolhas" com N <= 20: dividir em dois grupos com menor
 *   diferença (Apple Division), contar subconjuntos com soma/condição, escolher exatamente k itens.
 * Ideia: cada mask de 0 a 2^n - 1 é um subconjunto; o bit i diz se o elemento i entrou.
 *   Diferença entre os dois grupos = |total - 2 * soma| (não precisa somar o outro grupo).
 * Complexidade: O(2^n * n); com soma incremental O(2^n):
 *   soma[mask] = soma[mask & (mask - 1)] + a[__builtin_ctz(mask)].
 * Extras (no fim do arquivo):
 *   - Submáscaras: for (sub = mask; sub > 0; sub = (sub - 1) & mask). Somando sobre todas as
 *     máscaras custa O(3^n). Ex.: particionar em grupos (Grouping, Homework_6/L.cpp: a versão do
 *     repositório estava incompleta; a função grouping abaixo é a solução completa).
 *   - Meet in the middle (N até ~40): enumera 2^(n/2) somas de cada metade, ordena uma e combina
 *     com busca binária / dois ponteiros.
 *   - Máscara na base 3 (cada item com 3 estados): dígito i = (m / p3[i]) % 3, até n ~ 13.
 * Onde apareceu:
 *   - Homework_2/M.cpp (Apple Division): este main.
 *   - Homework_2/O.cpp: contar subconjuntos com soma em [l, r] e (maior - menor) >= x.
 *   - Contest_3/H.cpp (variação): filtrar __builtin_popcount(mask) == 3.
 */
#include <bits/stdc++.h>
using namespace std;
#define endl '\n'
#define ll long long

// Homework_2/O.cpp: quantos subconjuntos com soma em [l, r] e max - min >= x
int contaSubconjuntos(const vector<ll>& arr, ll l, ll r, ll x){
    int n = arr.size(), ans = 0;
    for (int mask = 1; mask < (1 << n); mask++){
        ll soma = 0, menor = LLONG_MAX, maior = LLONG_MIN;
        for (int bit = 0; bit < n; bit++){
            if (mask & (1 << bit)){
                soma += arr[bit];
                menor = min(menor, arr[bit]);
                maior = max(maior, arr[bit]);
            }
        }
        if (soma >= l && soma <= r && maior - menor >= x) ans++;
    }
    return ans;
}

// Grouping (Homework_6/L.cpp): particionar n <= 16 itens em grupos maximizando a soma de
// a[i][j] para todo par i < j no mesmo grupo. dp[mask] = melhor para os itens de mask.
ll grouping(const vector<vector<ll>>& a){
    int n = a.size();
    vector<ll> pont(1 << n, 0); // pontuação de um grupo = soma dos pares dentro dele
    for (int mask = 1; mask < (1 << n); mask++){
        int i = __builtin_ctz(mask), resto = mask & (mask - 1);
        pont[mask] = pont[resto];
        for (int j = 0; j < n; j++) if (resto & (1 << j)) pont[mask] += a[i][j];
    }
    vector<ll> dp(1 << n, LLONG_MIN);
    dp[0] = 0;
    for (int mask = 1; mask < (1 << n); mask++)
        for (int sub = mask; sub > 0; sub = (sub - 1) & mask) // todas as submáscaras: O(3^n)
            if (dp[mask ^ sub] != LLONG_MIN) dp[mask] = max(dp[mask], dp[mask ^ sub] + pont[sub]);
    return dp[(1 << n) - 1];
}

int main(){

    ios_base::sync_with_stdio(false);
    cin.tie(0);

    // Apple Division
    int n; cin >> n;
    vector<ll> nums(n);
    ll soma_total = 0;
    for (auto& x : nums){ cin >> x; soma_total += x; }
    ll menor_diff = LLONG_MAX;
    for (int mask = 0; mask < (1 << n); mask++){
        ll soma_atual = 0;
        for (int bit = 0; bit < n; bit++)
            if (mask & (1 << bit)) soma_atual += nums[bit];
        menor_diff = min(menor_diff, llabs(soma_total - 2 * soma_atual)); // grupo testado vs resto
    }
    cout << menor_diff << endl;

    return 0;
}
