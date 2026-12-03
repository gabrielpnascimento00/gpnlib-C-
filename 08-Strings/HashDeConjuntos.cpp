/*
 * HashDeConjuntos (XOR de valores aleatórios)
 * O que resolve: comparar CONJUNTOS (ordem e repetição não importam) de prefixos ou intervalos
 *   muitas vezes. Ex. (AtCoder): o conjunto dos x primeiros de A é igual ao dos y primeiros de B?
 * Ideia: cada valor distinto ganha um número aleatório de 64 bits (mt19937_64); o hash do conjunto
 *   é o XOR desses números. Somar os valores não serve ({1,4} e {2,3} somam 5).
 *   Como X ^ X = 0, repetir um valor apagaria ele: por isso só a PRIMEIRA aparição conta
 *   (depois de usar o valor aleatório de um número, zere-o).
 *   Mesmo número em A e B precisa do MESMO valor aleatório (valorB é cópia de valorA).
 * Complexidade: O(n log n) por causa do map; O(1) por consulta.
 * Variação: multiconjunto (repetição importa) -> some (mod 2^64) os valores aleatórios em vez de XOR;
 *   intervalos [l, r] de multiconjunto -> prefixo de somas: pref[r] - pref[l-1].
 * Origem: PDF Aula 9 (Strings), seção 1.2.
 */
#include <bits/stdc++.h>
using namespace std;
#define endl '\n'
#define ll long long
#define ull unsigned long long

int main(){

    ios_base::sync_with_stdio(false);
    cin.tie(0);

    mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count()); // semente imprevisível

    int n, q; cin >> n >> q;
    vector<ll> a(n), b(n);
    for (auto& x : a) cin >> x;
    for (auto& x : b) cin >> x;

    map<ll, ull> valorA;                     // um valor aleatório por número distinto (de A e de B)
    for (int i = 0; i < n; i++){
        if (!valorA.count(a[i])) valorA[a[i]] = rng();
        if (!valorA.count(b[i])) valorA[b[i]] = rng();
    }
    map<ll, ull> valorB = valorA;            // mesmos valores para A e B

    vector<ull> xa(n + 1, 0), xb(n + 1, 0);  // xa[i] = hash do conjunto dos i primeiros de A
    for (int i = 1; i <= n; i++){
        xa[i] = xa[i - 1] ^ valorA[a[i - 1]];
        valorA[a[i - 1]] = 0;                // só a primeira aparição conta
        xb[i] = xb[i - 1] ^ valorB[b[i - 1]];
        valorB[b[i - 1]] = 0;
    }
    while (q--){
        int x, y; cin >> x >> y;
        cout << (xa[x] == xb[y] ? "Yes" : "No") << endl;
    }

    return 0;
}
