/*
 * MdcMmc (MDC/GCD, MMC/LCM e maior MDC de um par)
 * O que resolve: MDC e MMC de dois números ou de uma lista; coprimos (gcd == 1);
 *   maior MDC entre dois elementos de um vetor com valores até 10^6 (Common Divisors).
 * Ideia: Euclides: gcd(a, b) = gcd(b, a % b), parando em gcd(a, 0) = a. O(log min(a, b)).
 *   lcm(a, b) = a / gcd(a, b) * b (divide ANTES de multiplicar para não estourar).
 *   Maior MDC de um par (Homework_7/L.cpp): conta quantas vezes cada valor aparece; para d do
 *   maior valor para baixo, conta quantos elementos são múltiplos de d; o primeiro d com
 *   pelo menos 2 múltiplos é a resposta. O(MAX log MAX) (série harmônica).
 * Cuidados: em C++17 já existem gcd e lcm (<numeric>), passe os dois do mesmo tipo (gcd(a, 0LL)...).
 *   __gcd(a, b) também funciona. Para listas, comece com g = 0 e l = 1 (elementos neutros).
 * Onde apareceu: Homework_7/L.cpp (Common Divisors), Homework_7/G.cpp (mesma contagem de
 *   múltiplos comparando com o MDC geral), Contest_1/G.py (MDC de dois números).
 */
#include <bits/stdc++.h>
using namespace std;
#define endl '\n'
#define ll long long

ll mdc(ll a, ll b){
    while (b){ ll r = a % b; a = b; b = r; }
    return a;
}

ll mmc(ll a, ll b){ return a / mdc(a, b) * b; } // divide ANTES de multiplicar

const int MAXV = 1e6 + 1;
int cont[MAXV]; // cont[v] = quantas vezes v aparece

int maiorMdcPar(const vector<int>& a){
    int nmax = 0;
    for (int x : a){ cont[x]++; nmax = max(nmax, x); }
    for (int d = nmax; d > 0; d--){
        int conta = 0;
        for (int j = d; j <= nmax; j += d){   // múltiplos de d
            conta += cont[j];
            if (conta >= 2) return d;          // dois elementos divisíveis por d
        }
    }
    return 1;
}

int main(){

    ios_base::sync_with_stdio(false);
    cin.tie(0);

    // Common Divisors: n e o vetor -> maior gcd(a_i, a_j), i != j
    int n; cin >> n;
    vector<int> a(n);
    for (auto& x : a) cin >> x;
    cout << maiorMdcPar(a) << endl;

    // MDC/MMC de uma lista: ll g = 0, l = 1; for (x) { g = mdc(g, x); l = mmc(l, x); }

    return 0;
}
