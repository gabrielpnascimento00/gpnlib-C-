/*
 * Kadane (maior soma de subarray contíguo)
 * O que resolve: maior soma de um subarray não vazio (Maximum Subarray Sum); variações com
 *   consultas "maior subarray começando a partir da posição q".
 * Ideia: cur = melhor soma de subarray que TERMINA em i = max(a[i], a[i] + cur).
 *   A resposta é o maior cur visto. (Começar de novo quando a soma acumulada fica negativa.)
 * Complexidade: O(n).
 * Cuidados: long long; com todos negativos a resposta é o maior elemento (não 0), por isso
 *   ans começa em a[0].
 * Variação (Contest_6/E.cpp): de trás para frente, soma[i] = a[i] + max(0, soma[i+1]) é o melhor
 *   subarray que COMEÇA em i; ans[i] = max(soma[i], ans[i+1]) é o melhor dentro do sufixo i.
 *   Responde cada consulta "a partir de q" em O(1).
 * Origem: Contest_6/E.cpp.
 */
#include <bits/stdc++.h>
using namespace std;
#define endl '\n'
#define ll long long

ll kadane(const vector<ll>& arr){
    ll ans = arr[0], cur = arr[0];
    for (int i = 1; i < (int)arr.size(); i++){
        cur = max(arr[i], arr[i] + cur); // continua o subarray ou começa de novo em i
        ans = max(ans, cur);
    }
    return ans;
}

// melhorSufixo[i] = maior soma de subarray contido em arr[i..n-1]
vector<ll> melhorSufixo(const vector<ll>& arr){
    int n = arr.size();
    vector<ll> soma(n), ans(n);
    soma[n - 1] = ans[n - 1] = arr[n - 1];
    for (int i = n - 2; i >= 0; i--){
        soma[i] = arr[i] + max(0LL, soma[i + 1]);
        ans[i] = max(soma[i], ans[i + 1]);
    }
    return ans;
}

int main(){

    ios_base::sync_with_stdio(false);
    cin.tie(0);

    int n; cin >> n;
    vector<ll> arr(n);
    for (auto& x : arr) cin >> x;
    cout << kadane(arr) << endl;

    return 0;
}
