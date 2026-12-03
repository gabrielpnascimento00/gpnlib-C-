/*
 * InclusaoExclusao (com subconjuntos em bitmask)
 * O que resolve: quantos números em [1, n] são divisíveis por PELO MENOS UM dos k primos dados
 *   (Prime Multiples); contar elementos na união de vários conjuntos quando as interseções são fáceis.
 * Ideia: |A1 ∪ ... ∪ Ak| = soma dos tamanhos - soma das interseções 2 a 2 + 3 a 3 - ...
 *   Cada máscara não vazia é uma interseção; para primos, os múltiplos do produto são n / prod.
 *   Tamanho ímpar soma, tamanho par subtrai.
 * Complexidade: O(2^k * k).
 * Cuidados: o produto pode estourar: pare quando prod > n / p[i] (aí n / prod seria 0).
 *   Com números que não são primos, use o MMC no lugar do produto.
 *   Complemento: "não divisíveis por nenhum" = n - resposta.
 * Origem: Homework_7/1_Uteis.cpp (main original, só comentado).
 */
#include <bits/stdc++.h>
using namespace std;
#define endl '\n'
#define ll long long

int main() {

    ios_base::sync_with_stdio(false);
    cin.tie(0);

    ll n; int k;
    cin >> n >> k;
    vector<ll> p(k);
    for (auto &x : p) cin >> x;

    ll ans = 0;
    for (int mask = 1; mask < (1 << k); mask++) {   // cada subconjunto não vazio de primos
        ll prod = 1;
        bool estourou = false;
        for (int i = 0; i < k; i++) {
            if (mask & (1 << i)) {
                if (prod > n / p[i]) { estourou = true; break; }   // prod*p[i] > n
                prod *= p[i];
            }
        }
        if (estourou) continue;          // n/prod seria 0

        ll cnt = n / prod;               // múltiplos de todos os primos da máscara
        if (__builtin_popcount(mask) % 2 == 1) ans += cnt;   // tamanho ímpar: soma
        else                                   ans -= cnt;   // tamanho par: subtrai
    }
    cout << ans << endl;

    return 0;
}
