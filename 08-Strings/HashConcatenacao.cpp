/*
 * HashConcatenacao (hash de concatenação e de string repetida k vezes)
 * O que resolve: hash de A + B sem montar a string; hash de A repetida k vezes com k até 10^18
 *   (comparar A^k com B^t), juntar pedaços de strings de forma associativa.
 * Ideia: H(A + B) = H(A) * P^|B| + H(B). Cada pedaço vira o par (hash, P^tamanho mod M), assim o
 *   tamanho real (que pode passar de 10^18) nunca é guardado:
 *   (h, p) + (h', p') = (h * p' + h', p * p').  A string vazia (0, 1) é o elemento neutro e a
 *   operação é associativa, então dá para usar a mesma ideia da exponenciação rápida (dobrar).
 * Complexidade: O(|A| + log k).
 * Cuidados: compare os TAMANHOS antes (|A| * k pode passar de 10^18: use __int128).
 * Origem: PDF Aula 9 (Strings), seção 4.1.
 */
#include <bits/stdc++.h>
using namespace std;
#define endl '\n'
#define ll long long
#define ull unsigned long long

const ll P1 = 31, P2 = 37, M1 = 1000000033LL, M2 = 1000000093LL;

struct Frag {   // um pedaço de string
    ll h1, h2;  // hashes (módulos M1 e M2)
    ll p1, p2;  // P^tamanho nos dois módulos
};

Frag junta(const Frag& a, const Frag& b){ // H(A+B) = H(A) * P^|B| + H(B)
    return { (a.h1 * b.p1 + b.h1) % M1,
             (a.h2 * b.p2 + b.h2) % M2,
             a.p1 * b.p1 % M1,
             a.p2 * b.p2 % M2 };
}

Frag repete(Frag base, ull k){ // base repetida k vezes, O(log k)
    Frag res = {0, 0, 1, 1};   // string vazia
    while (k){
        if (k & 1) res = junta(res, base);
        base = junta(base, base); // dobra a string
        k >>= 1;
    }
    return res;
}

Frag hashDe(const string& s){
    Frag f = {0, 0, 1, 1};
    for (char c : s){
        ll v = c - 'a' + 1;
        f = junta(f, Frag{v, v, P1, P2}); // um caractere: hash v, P^1
    }
    return f;
}

int main(){

    ios_base::sync_with_stdio(false);
    cin.tie(0);

    // A k B t: A repetida k vezes é igual a B repetida t vezes?
    string a, b; ull k, t;
    cin >> a >> k >> b >> t;
    if ((__int128)a.size() * k != (__int128)b.size() * t){ cout << "NAO" << endl; return 0; }
    Frag fa = repete(hashDe(a), k), fb = repete(hashDe(b), t);
    cout << ((fa.h1 == fb.h1 && fa.h2 == fb.h2) ? "SIM" : "NAO") << endl;

    return 0;
}
