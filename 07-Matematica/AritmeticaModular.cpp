/*
 * AritmeticaModular (operações mod, exponenciação rápida, inverso modular)
 * O que resolve: respostas "módulo 10^9 + 7"; a^b mod m com b até 10^18 (Exponentiation);
 *   divisão modular; a^(b^c) mod p (Exponentiation II).
 * Ideia:
 *   - (a + b), (a - b + MOD), (a * b): reduza com % MOD a CADA operação.
 *   - fexp: escreve o expoente em binário; a cada passo a vira a², a⁴, a⁸... e só multiplica
 *     no resultado quando o bit do expoente está ligado. O(log exp).
 *   - Inverso (MOD primo, pequeno teorema de Fermat): b^(-1) = b^(MOD-2) mod MOD.
 *     a / b mod MOD = a * b^(MOD-2) mod MOD.
 *   - a^(b^c) mod p (p primo, a não múltiplo de p): o expoente pode ser reduzido mod (p - 1):
 *     calcule e = b^c mod (p-1) e depois a^e mod p (Homework_7/N.cpp).
 * Complexidade: O(1) por operação; fexp e inverso O(log).
 * Cuidados: produto de dois valores < 10^9+7 cabe em long long (~10^18), mas não em int.
 *   Subtração pode ficar negativa: some MOD. Nunca divida direto: multiplique pelo inverso.
 *   Se o módulo NÃO for primo, o inverso precisa do Euclides estendido (e só existe se gcd = 1).
 *   Para módulo até ~10^18 use __int128 no produto (ver MillerRabin.cpp).
 *   CORRIGIDO em relação ao 1_Uteis.cpp: faltava "using namespace std" e fexp recebia int
 *   (truncava a base long long).
 * Origem: Homework_7/1_Uteis.cpp (primeira parte), Homework_7/M.cpp e N.cpp.
 */
#include <bits/stdc++.h>
using namespace std;
#define endl '\n'
#define ll long long

const ll MOD = 1e9 + 7;

ll mod_add(ll a, ll b) { return (a % MOD + b % MOD) % MOD; }
ll mod_sub(ll a, ll b) { return ((a % MOD - b % MOD) + MOD) % MOD; }
ll mod_mul(ll a, ll b) { return (a % MOD) * (b % MOD) % MOD; }

ll fexp(ll a, ll exp, ll m = MOD){ // a^exp mod m
    ll ans = 1;
    a %= m;
    while (exp > 0){
        if (exp & 1){ans = ans * a % m;} // bit ligado: entra no resultado
        a = a * a % m;                    // a, a^2, a^4, a^8, ...
        exp >>= 1;
    }
    return ans;
}

ll inv(ll b) { return fexp(b, MOD - 2); }   // só se MOD for primo
ll mod_div(ll a, ll b) { return mod_mul(a, inv(b)); }

// Homework_7/N.cpp: a^(b^c) mod MOD (MOD primo). Expoente reduzido mod (MOD - 1) por Fermat.
ll torre(ll a, ll b, ll c){ return fexp(a, fexp(b, c, MOD - 1), MOD); }

int main(){

    ios_base::sync_with_stdio(false);
    cin.tie(0);

    // Exponentiation (CSES): n consultas a b -> a^b mod 1e9+7 (0^0 = 1)
    int t; cin >> t;
    while (t--){
        ll a, b; cin >> a >> b;
        cout << fexp(a, b) << endl;
    }

    return 0;
}
