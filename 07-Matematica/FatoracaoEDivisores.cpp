/*
 * FatoracaoEDivisores (divisão até √n)
 * O que resolve: listar/contar/somar os divisores de um n até ~10^12; fatorar n em primos;
 *   testar primalidade de um n isolado; quantos fatores primos (com repetição) n tem.
 * Ideia: divisores vêm em pares (i, n / i) com i <= √n, então basta testar i até √n
 *   (cuidado com quadrado perfeito: i == n / i conta uma vez só).
 *   Fatoração: divide por i enquanto der, para i = 2, 3, ... com i * i <= n; o que sobrar > 1
 *   no final é um primo (o único fator maior que √n).
 * Complexidade: O(√n) (10^12 -> 10^6 passos).
 * Cuidados: i * i <= n com long long. Para MUITOS números até 10^6/10^7, use o Crivo (spf).
 * Onde apareceu: Homework_7/R.cpp (conta fatores primos até um limite; se sobrar fator maior
 *   que o limite, a resposta é especial), Aula 7 (seções 2 e 3).
 */
#include <bits/stdc++.h>
using namespace std;
#define endl '\n'
#define ll long long

vector<ll> divisores(ll n){
    vector<ll> d;
    for (ll i = 1; i * i <= n; i++){
        if (n % i == 0){
            d.push_back(i);
            if (i != n / i) d.push_back(n / i); // o par (não duplica em quadrado perfeito)
        }
    }
    sort(d.begin(), d.end());
    return d;
}

vector<pair<ll,int>> fatora(ll n){ // {primo, expoente}
    vector<pair<ll,int>> f;
    for (ll i = 2; i * i <= n; i++){
        if (n % i == 0){
            int e = 0;
            while (n % i == 0){ n /= i; e++; }
            f.push_back({i, e});
        }
    }
    if (n > 1) f.push_back({n, 1}); // sobrou um primo maior que √n original
    return f;
}

bool ehPrimoSimples(ll n){
    if (n < 2) return false;
    for (ll i = 2; i * i <= n; i++) if (n % i == 0) return false;
    return true;
}

// A partir da fatoração p1^e1 * ... * pk^ek:
//   quantidade de divisores = (e1+1)(e2+1)...(ek+1)
//   soma dos divisores = prod (p^(e+1) - 1) / (p - 1)

int main(){

    ios_base::sync_with_stdio(false);
    cin.tie(0);

    ll n; cin >> n;
    for (auto [p, e] : fatora(n)) cout << p << "^" << e << " ";
    cout << endl;
    auto d = divisores(n);
    cout << d.size() << " divisores:";
    for (ll x : d) cout << " " << x;
    cout << endl;

    return 0;
}
