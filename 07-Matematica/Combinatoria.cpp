/*
 * Combinatoria (binomial modular com fatoriais pré-calculados)
 * O que resolve: C(n, k) mod p para muitas consultas (Binomial Coefficients); contagens como
 *   "distribuir m maçãs iguais entre n crianças" = C(n + m - 1, m) (estrelas e barras,
 *   Distributing Apples, Homework_7/K.cpp); caminhos em grade sem obstáculos = C(a + b, a).
 * Ideia: C(n, k) = n! / (k! (n-k)!). Pré-calcula fact[i] e invFact[i]; invFact[MAX] com um único
 *   fexp e os outros de trás para frente: invFact[i-1] = invFact[i] * i.
 * Complexidade: O(MAXN) pré-cálculo (+ um O(log MOD)), O(1) por consulta.
 * Cuidados: MAXN tem que cobrir o maior n usado (em estrelas e barras é n + m - 1!).
 *   Só funciona com MOD primo e n < MOD. Chame precompute() antes de tudo.
 *   Fórmulas úteis: permutações com repetição n! / (c1! c2! ...);
 *   C(n, k) = C(n-1, k-1) + C(n-1, k) (triângulo de Pascal, sem módulo primo, n <= ~5000).
 * Origem: Homework_7/1_Uteis.cpp (segunda parte, só comentada) e Homework_7/K.cpp.
 */
#include <bits/stdc++.h>
using namespace std;
#define endl '\n'
#define ll long long

const ll MOD = 1e9 + 7;
ll mod_mul(ll a, ll b) { return (a % MOD) * (b % MOD) % MOD; }
ll fexp(ll a, ll exp){
    ll ans = 1; a %= MOD;
    while (exp){ if (exp & 1) ans = mod_mul(a, ans); a = mod_mul(a, a); exp >>= 1; }
    return ans;
}

const int MAXN = 2e6 + 5;
ll fact[MAXN], invFact[MAXN];   // globais (vetores grandes não cabem na pilha)

void precompute() {
    fact[0] = 1;
    for (int i = 1; i < MAXN; i++)
        fact[i] = mod_mul(fact[i - 1], i);

    invFact[MAXN - 1] = fexp(fact[MAXN - 1], MOD - 2); // um único inverso
    for (int i = MAXN - 1; i >= 1; i--)
        invFact[i - 1] = mod_mul(invFact[i], i);       // 1/(i-1)! = i / i!
}

ll binomial(int n, int k) {
    if (k < 0 || k > n) return 0;
    return mod_mul(mod_mul(fact[n], invFact[k]), invFact[n - k]);
}

int main(){

    ios_base::sync_with_stdio(false);
    cin.tie(0);

    precompute();
    // Binomial Coefficients: q consultas "a b" -> C(a, b)
    int q; cin >> q;
    while (q--){
        int a, b; cin >> a >> b;
        cout << binomial(a, b) << endl;
    }
    // Distributing Apples (n crianças, m maçãs): binomial(n + m - 1, m)

    return 0;
}
