/*
 * FormulasUteis (contas que resolvem questões ad hoc em O(1) ou O(n log n))
 *   - Soma 1..n = n(n+1)/2 -> número que falta numa sequência 1..n = n(n+1)/2 - soma (Contest_1/A.py).
 *   - Soma de PA: (primeiro + último) * qtde / 2. Quantos termos k até a soma passar de S:
 *     k(k+1)/2 >= S, resolve com busca binária ou k ~ sqrt(2S) (Contest_2/L.cpp, Contest_3/C.cpp).
 *   - Teto da divisão sem double: (a + b - 1) / b, com a, b > 0 (Contest_3/I.cpp).
 *   - Mediana minimiza soma |x_i - m| (Stick Lengths, Contest_3/D.cpp): ordene e use a[n/2].
 *     (A MÉDIA minimiza a soma dos QUADRADOS.)
 *   - Raiz digital (somar dígitos até sobrar 1 dígito): 1 + (n - 1) % 9 para n > 0 (Contest_1/K.py
 *     contava quantas somas eram feitas: aí simule, a cada passo o número cai para <= 9 * dígitos).
 *   - Arredondar para o múltiplo de 5 mais próximo quando está a 1 de distância (Contest_6/L.cpp):
 *     teste (x + 1) % 5 == 0 e (x - 1) % 5 == 0.
 *   - Contagem de pares: n(n-1)/2. Potência de 2 / bits: 06-Bitmask/OperacoesDeBits.cpp.
 * Cuidados: tudo em long long (n(n+1) estoura int com n ~ 10^5).
 */
#include <bits/stdc++.h>
using namespace std;
#define endl '\n'
#define ll long long

ll somaAteN(ll n){ return n * (n + 1) / 2; }
ll tetoDiv(ll a, ll b){ return (a + b - 1) / b; }
ll raizDigital(ll n){ return n == 0 ? 0 : 1 + (n - 1) % 9; }

// menor k com 1 + 2 + ... + k >= s (busca binária na fórmula)
ll menorKSoma(ll s){
    ll lo = 0, hi = 2e9;
    while (lo < hi){
        ll mid = (lo + hi) / 2;
        if (mid * (mid + 1) / 2 >= s) hi = mid; else lo = mid + 1;
    }
    return lo;
}

// Stick Lengths: custo mínimo para deixar todos iguais (mudar 1 unidade custa 1)
ll custoMediana(vector<ll> a){
    sort(a.begin(), a.end());
    ll med = a[a.size() / 2], ans = 0;
    for (ll x : a) ans += llabs(x - med);
    return ans;
}

int main(){

    ios_base::sync_with_stdio(false);
    cin.tie(0);

    int n; cin >> n;
    vector<ll> a(n);
    for (auto& x : a) cin >> x;
    cout << custoMediana(a) << endl;

    return 0;
}
