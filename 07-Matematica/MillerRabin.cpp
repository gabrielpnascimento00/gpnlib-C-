/*
 * MillerRabin (teste de primalidade para números até ~10^18)
 * O que resolve: "n é primo?" para n grande (o O(√n) não roda com n = 10^18);
 *   próximo primo depois de n (Next Prime, Homework_7/Q.cpp e este main).
 * Ideia: escreve n - 1 = d * 2^s (d ímpar). Para cada base a, calcula x = a^d mod n e eleva ao
 *   quadrado até s - 1 vezes. Se n é primo, a sequência tem que conter 1 logo de cara ou n - 1 em
 *   algum ponto; se não tiver, n é composto com certeza. Com as 12 bases primas até 37 o teste é
 *   DETERMINÍSTICO para todo n < 3,3 * 10^24 (cobre unsigned long long inteiro).
 * Complexidade: O(12 * log n) multiplicações modulares.
 * Cuidados: a * b mod n com n ~ 10^18 estoura long long: o __int128 no mulmod resolve.
 *   Para n <= 10^12 um teste por divisão até √n também serve (FatoracaoEDivisores.cpp);
 *   para muitos n <= 10^7 use o Crivo.
 * Origem: Homework_7/1_Miller-Rabin.cpp (código original, só comentado).
 */
#include <bits/stdc++.h>
using namespace std;
#define endl '\n'
#define ll long long
#define ull unsigned long long

ull mulmod(ull a, ull b, ull m){
    return (__int128)a * b % m;   // __int128 evita overflow em a*b
}

ull powmod(ull a, ull e, ull m){   // exponenciação rápida com mulmod
    ull r = 1;
    a %= m;
    while (e > 0){
        if (e & 1) r = mulmod(r, a, m);
        a = mulmod(a, a, m);
        e >>= 1;
    }
    return r;
}

bool ehPrimo(ull n){
    if (n < 2) return false;
    for (ull p : {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37}){
        if (n % p == 0) return n == p;   // divisível por primo pequeno: só é primo se for ele
    }

    // escreve n-1 = d * 2^s, com d ímpar
    ull d = n - 1; int s = 0;
    while (d % 2 == 0){ d /= 2; s++; }

    for (ull a : {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37}){
        ull x = powmod(a, d, n);
        if (x == 1 || x == n - 1) continue;  // passa nesta base
        bool composto = true;
        for (int r = 1; r < s; r++){
            x = mulmod(x, x, n);
            if (x == n - 1){ composto = false; break; }
        }
        if (composto) return false;          // testemunha: n é composto com certeza
    }
    return true;
}

int main(){

    ios_base::sync_with_stdio(false);
    cin.tie(0);

    int t; cin >> t;
    while (t--){
        ll num; cin >> num;
        num++;
        while (!ehPrimo(num)) num++;   // primos são densos (~1 a cada ln n), então é rápido
        cout << num << endl;
    }

    return 0;
}
