/*
 * PrefixSum (soma de prefixos) + Subarray com soma K
 * O que resolve: soma de qualquer intervalo [a, b] em O(1) depois de O(n) de pré-cálculo;
 *   e "quantos subarrays têm soma exatamente K" (com map de prefixos).
 * Ideia: psum[i] = a[0] + ... + a[i-1] (psum[0] = 0). Soma de [a..b] (1-indexado) = psum[b] - psum[a-1].
 *   Subarray com soma K: um subarray (l, r] tem soma K se psum[r] - psum[l] = K, ou seja,
 *   para cada prefixo atual basta contar quantos prefixos anteriores valem (atual - K).
 * Complexidade: O(n) pré-cálculo, O(1) por consulta. Subarray soma K: O(n log n) com map.
 * Cuidados: psum em long long; sums[0] = 1 trata o subarray que começa no índice 0.
 * Variações: XOR de intervalo (troque + e - por ^); prefix sum 2D:
 *   P[i][j] = a[i][j] + P[i-1][j] + P[i][j-1] - P[i-1][j-1]
 *   soma(x1,y1,x2,y2) = P[x2][y2] - P[x1-1][y2] - P[x2][y1-1] + P[x1-1][y1-1]
 * Onde mais apareceu:
 *   - Contest_4/A.cpp: quantas vezes "AC" aparece em s[l..r]. Com s 1-indexada (s = " " + s):
 *     cnt[i] = cnt[i-1] + (s[i-1]=='A' && s[i]=='C'); resposta cnt[r] - cnt[l]
 *     (O(1) por consulta, em vez de percorrer a lista de posições).
 *   - Contest_2/K.cpp: em qual bloco cai a posição x? prefixo dos tamanhos + upper_bound.
 * Origem: Homework_1/I.cpp (Static Range Sum) e Homework_1/M.cpp (Subarray Sums II).
 */
#include <bits/stdc++.h>
using namespace std;
#define endl '\n'
#define ll long long

vector<ll> montaPrefixo(const vector<ll>& a){
    vector<ll> psum(a.size() + 1, 0);
    for (int i = 0; i < (int)a.size(); i++){
        psum[i + 1] = psum[i] + a[i];
    }
    return psum;
}

// soma de a[l..r] com l, r 1-indexados
ll somaIntervalo(const vector<ll>& psum, int l, int r){
    return psum[r] - psum[l - 1];
}

// quantos subarrays têm soma exatamente k
ll contaSubarraysSomaK(const vector<ll>& a, ll k){
    map<ll, int> sums;
    sums[0] = 1; // prefixo vazio: trata o subarray que começa no índice 0
    ll soma_atual = 0, ans = 0;
    for (ll x : a){
        soma_atual += x;
        if (sums.count(soma_atual - k)) ans += sums[soma_atual - k];
        sums[soma_atual]++;
    }
    return ans;
}

int main(){

    ios_base::sync_with_stdio(false);
    cin.tie(0);

    // Entrada: n q, o array, e q consultas "a b" (1-indexadas)
    int n, q; cin >> n >> q;
    vector<ll> a(n);
    for (auto& x : a) cin >> x;
    auto psum = montaPrefixo(a);
    while (q--){
        int l, r; cin >> l >> r;
        cout << somaIntervalo(psum, l, r) << endl;
    }

    return 0;
}
