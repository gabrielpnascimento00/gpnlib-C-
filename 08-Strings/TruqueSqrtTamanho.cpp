/*
 * TruqueSqrtTamanho (poucos tamanhos distintos) — Word Combinations
 * O que resolve: de quantas formas montar uma string s (n <= 5000) concatenando palavras de um
 *   dicionário (k <= 10^5 palavras, soma dos tamanhos S <= 10^6), mod 10^9+7.
 * Ideia: dp[i] = formas de montar os i primeiros caracteres; dp[0] = 1;
 *   dp[i] += dp[i - |w|] para cada palavra w igual a s[i-|w|..i-1].
 *   Testar cada palavra em cada posição é n * k = 5 * 10^8 (lento). Mas como a soma dos tamanhos é S,
 *   só existem O(√S) TAMANHOS distintos (1 + 2 + ... + d <= S -> d <= ~1414). Agrupe as palavras por
 *   tamanho (hashes ordenados) e, para cada posição e cada tamanho L, faça UMA busca binária pelo
 *   hash de s[i-L..i-1].
 * Complexidade: O(n * √S * log k).
 * Padrão geral: soma dos tamanhos limitada por S => no máximo √S tamanhos distintos e no máximo
 *   √S objetos maiores que √S. Itere sobre os tamanhos, não sobre os objetos.
 * Alternativa com Trie (Trie.cpp): para cada i, desça na trie por s[i], s[i+1], ...; cada nó terminal
 *   na profundidade d soma dp[i] em dp[i + d]. O(n²) passos, mas ~100 MB de trie.
 * Cuidados: o par de hashes vira um número só: a * M2 + b (cabe em long long).
 * Origem: PDF Aula 9 (Strings), seção 5.
 */
#include <bits/stdc++.h>
using namespace std;
#define endl '\n'
#define ll long long

struct Hasher { // mesmo de StringHashing.cpp
    static const ll P1 = 31, P2 = 37, M1 = 1000000033LL, M2 = 1000000093LL;
    vector<ll> h1, h2, pw1, pw2;
    Hasher(const string& s){
        int n = s.size();
        h1.assign(n + 1, 0); h2.assign(n + 1, 0); pw1.assign(n + 1, 1); pw2.assign(n + 1, 1);
        for (int i = 0; i < n; i++){
            ll v = s[i] - 'a' + 1;
            h1[i + 1] = (h1[i] * P1 + v) % M1; h2[i + 1] = (h2[i] * P2 + v) % M2;
            pw1[i + 1] = pw1[i] * P1 % M1;     pw2[i + 1] = pw2[i] * P2 % M2;
        }
    }
    pair<ll,ll> get(int i, int j){
        int len = j - i + 1;
        return {((h1[j + 1] - h1[i] * pw1[len]) % M1 + M1) % M1,
                ((h2[j + 1] - h2[i] * pw2[len]) % M2 + M2) % M2};
    }
};

const ll MOD = 1e9 + 7;

int main(){

    ios_base::sync_with_stdio(false);
    cin.tie(0);

    string s; int k; cin >> s >> k;
    int n = s.size();
    Hasher H(s);

    map<int, vector<ll>> porTamanho;  // tamanho -> hashes (combinados) das palavras desse tamanho
    for (int i = 0; i < k; i++){
        string w; cin >> w;
        Hasher W(w);
        auto [a, b] = W.get(0, (int)w.size() - 1);
        porTamanho[w.size()].push_back(a * Hasher::M2 + b);
    }
    for (auto& [L, v] : porTamanho) sort(v.begin(), v.end());

    vector<ll> dp(n + 1, 0);
    dp[0] = 1;
    for (int i = 1; i <= n; i++){
        for (auto& [L, v] : porTamanho){  // só O(√S) tamanhos distintos
            if (L > i) break;              // o map está ordenado por tamanho
            auto [a, b] = H.get(i - L, i - 1);
            if (binary_search(v.begin(), v.end(), a * Hasher::M2 + b))
                dp[i] = (dp[i] + dp[i - L]) % MOD;
        }
    }
    cout << dp[n] << endl;

    return 0;
}
