/*
 * FibonacciFastDoubling
 * O que resolve: F(n) mod p com n até 10^18 sem matriz; sequências tipo Fibonacci com termos
 *   iniciais quaisquer: f(1) = a, f(2) = b, f(n) = f(n-1) + f(n-2) => f(n) = F(n-2)*a + F(n-1)*b.
 * Ideia: fórmulas de duplicação:
 *   F(2k)   = F(k) * (2F(k+1) - F(k))
 *   F(2k+1) = F(k)² + F(k+1)²
 *   fib(n) devolve o par {F(n), F(n+1)} usando fib(n / 2). Recursão de profundidade log n.
 * Complexidade: O(log n).
 * Cuidados: (2F(k+1) - F(k)) pode ficar negativo: some MOD antes do %.
 *   Alternativa geral para qualquer recorrência linear: ExponenciacaoMatrizes.cpp.
 * Origem: Homework_7/E.cpp.
 */
#include <bits/stdc++.h>
using namespace std;
#define endl '\n'
#define ll long long

const ll MOD = 1e9 + 7;

pair<ll, ll> fib(ll n){ // {F(n), F(n+1)}, F(0) = 0, F(1) = 1
    if (n == 0) return {0, 1};
    auto [x, y] = fib(n / 2);                         // x = F(k), y = F(k+1)
    ll n1 = x * ((2 * y % MOD - x + MOD) % MOD) % MOD; // F(2k)
    ll n2 = (x * x % MOD + y * y % MOD) % MOD;          // F(2k+1)
    if (n % 2 == 0) return {n1, n2};
    return {n2, (n1 + n2) % MOD};
}

int main(){

    ios_base::sync_with_stdio(false);
    cin.tie(0);

    ll n; cin >> n;
    cout << fib(n).first << endl;

    // Homework_7/E.cpp: f(1) = a, f(2) = b  =>  f(n) = F(n-2)*a + F(n-1)*b  (n >= 2)
    //   auto [f1, f2] = fib(n - 2); ans = (f1 * a + f2 * b) % MOD;

    return 0;
}
