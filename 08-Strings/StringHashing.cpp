/*
 * StringHashing (hash polinomial duplo de prefixos)
 * O que resolve: comparar QUALQUER par de substrings em O(1) depois de O(n). Aplicações:
 *   contar ocorrências de um padrão (String Matching), "s[l..r] é palíndromo?", LCP de dois
 *   sufixos (com busca binária), menor período da string, comparar substrings em ordem
 *   lexicográfica (LCP + próximo caractere).
 * Ideia: hash(s) = s0*P^(n-1) + s1*P^(n-2) + ... + s(n-1) (mod M), um "número na base P".
 *   Prefixos como no prefix sum: h[i+1] = h[i]*P + v. Substring [i..j]:
 *   h[j+1] - h[i] * P^(j-i+1)  (tira o prefixo "deslocado", igual 1234 - 1*10^3 = 234).
 *   Dois pares (P, M) independentes: colisão ~ 1/(M1*M2) ~ 10^-18 (um só colide fácil: aniversário).
 * Complexidade: O(n) para construir, O(1) por comparação.
 * Corolários (funções abaixo):
 *   - Palíndromo: s[l..r] == reverso <=> A.get(l, r) == R.get(n-1-r, n-1-l), R = hash da reversa.
 *   - LCP de sufixos i e j: busca binária no tamanho (prefixo igual é monótono). O(log n).
 *   - Menor período p: s[0..n-p-1] == s[p..n-1] (prefixo == sufixo). Repetição exata: só p que divide n.
 *   - Rotação (Contest_8/A.cpp): t é rotação de s <=> |s| == |t| e t aparece em s + s
 *     (hash de t comparado com as janelas de s + s, ou (s + s).find(t) != npos).
 * Cuidados: valores 'a' -> 1 ... 'z' -> 26 (NUNCA 0: "a", "aa" teriam o mesmo hash); somar M na
 *   subtração; long long nos produtos; não use overflow natural de unsigned (2^64): Thue-Morse quebra.
 *   Para caracteres quaisquer use v = (unsigned char)s[i] e P > 256 (ex.: 257 e 263).
 * Origem: PDF Aula 9 (Strings), seções 1.3 a 1.7, 4.2, 4.3 e 6.
 */
#include <bits/stdc++.h>
using namespace std;
#define endl '\n'
#define ll long long

struct Hasher {
    static const ll P1 = 31, P2 = 37, M1 = 1000000033LL, M2 = 1000000093LL;
    vector<ll> h1, h2, pw1, pw2;
    Hasher(const string& s){
        int n = s.size();
        h1.assign(n + 1, 0); h2.assign(n + 1, 0);
        pw1.assign(n + 1, 1); pw2.assign(n + 1, 1);
        for (int i = 0; i < n; i++){
            ll v = s[i] - 'a' + 1;                 // 'a' -> 1 ... 'z' -> 26
            h1[i + 1] = (h1[i] * P1 + v) % M1;
            h2[i + 1] = (h2[i] * P2 + v) % M2;
            pw1[i + 1] = pw1[i] * P1 % M1;          // P1^(i+1)
            pw2[i + 1] = pw2[i] * P2 % M2;
        }
    }
    // hash da substring s[i..j] (inclusivo), como par
    pair<ll,ll> get(int i, int j){
        int len = j - i + 1;
        ll a = ((h1[j + 1] - h1[i] * pw1[len]) % M1 + M1) % M1;
        ll b = ((h2[j + 1] - h2[i] * pw2[len]) % M2 + M2) % M2;
        return {a, b};
    }
};

// s[l..r] (0-indexado) é palíndromo? A = Hasher(s), R = Hasher(reverso de s)
bool ehPalindromo(Hasher& A, Hasher& R, int n, int l, int r){
    return A.get(l, r) == R.get(n - 1 - r, n - 1 - l);
}

// maior prefixo comum entre os sufixos que começam em i e em j
int lcp(Hasher& H, int n, int i, int j){
    int lo = 0, hi = n - max(i, j), ans = 0;
    while (lo <= hi){
        int mid = (lo + hi) / 2;
        if (mid == 0 || H.get(i, i + mid - 1) == H.get(j, j + mid - 1)){ ans = mid; lo = mid + 1; }
        else hi = mid - 1;
    }
    return ans;
}

// menor período: menor p com s[i] == s[i+p] para todo i
int menorPeriodo(Hasher& H, int n){
    for (int p = 1; p < n; p++)
        if (H.get(0, n - p - 1) == H.get(p, n - 1)) return p;
    return n;
}

int main(){

    ios_base::sync_with_stdio(false);
    cin.tie(0);

    // String Matching (CSES): quantas vezes p aparece em s
    string s, p; cin >> s >> p;
    int n = s.size(), m = p.size();
    if (m > n){ cout << 0 << endl; return 0; }
    Hasher HS(s), HP(p);
    auto alvo = HP.get(0, m - 1);                  // hash do padrão inteiro
    int ans = 0;
    for (int i = 0; i + m <= n; i++)
        if (HS.get(i, i + m - 1) == alvo) ans++;   // O(1) por janela
    cout << ans << endl;

    return 0;
}
