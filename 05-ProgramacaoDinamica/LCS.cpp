/*
 * LCS (maior subsequência comum) com reconstrução
 * O que resolve: maior subsequência (não precisa ser contígua) presente em duas sequências,
 *   e qual é ela. Base de diff, alinhamentos e "menor supersequência comum".
 * Ideia: solve(i1, i2) = LCS dos sufixos a[i1..] e b[i2..].
 *   Iguais: 1 + solve(i1+1, i2+1). Diferentes: max(solve(i1+1, i2), solve(i1, i2+1)).
 *   Reconstrução: anda a partir de (0,0): se iguais, pega e avança os dois; senão avança o
 *   lado que mantém o maior valor de solve.
 * Complexidade: O(n * m) tempo e memória.
 * Cuidados: a memo precisa caber (1000 x 1000 ll = 8 MB ok; 10^4 x 10^4 não cabe).
 *   Versão iterativa: dp[i][j] = (a[i-1]==b[j-1]) ? dp[i-1][j-1]+1 : max(dp[i-1][j], dp[i][j-1]).
 * Origem: Homework_5/I.cpp (Longest Common Subsequence, CSES).
 */
#include <bits/stdc++.h>
using namespace std;
#define endl '\n'
#define ll long long

vector<ll> n1, n2;
vector<vector<int>> dp;

int solve(int i1, int i2){
    if (i1 == (int)n1.size() || i2 == (int)n2.size()) return 0;
    if (dp[i1][i2] != -1) return dp[i1][i2];
    if (n1[i1] == n2[i2]) return dp[i1][i2] = 1 + solve(i1 + 1, i2 + 1);
    return dp[i1][i2] = max(solve(i1 + 1, i2), solve(i1, i2 + 1));
}

int main(){

    ios_base::sync_with_stdio(false);
    cin.tie(0);

    int n, k; cin >> n >> k;
    n1.resize(n); n2.resize(k);
    for (auto& x : n1) cin >> x;
    for (auto& x : n2) cin >> x;
    dp.assign(n + 1, vector<int>(k + 1, -1));

    cout << solve(0, 0) << endl;

    vector<ll> seq_igual;
    int i1 = 0, i2 = 0;
    while (i1 < n && i2 < k){ // reconstrução
        if (n1[i1] == n2[i2]){ seq_igual.push_back(n1[i1]); i1++; i2++; }
        else if (solve(i1 + 1, i2) >= solve(i1, i2 + 1)) i1++; // pular em n1 perde menos
        else i2++;
    }
    for (int i = 0; i < (int)seq_igual.size(); i++) cout << (i ? " " : "") << seq_igual[i];
    cout << endl;

    return 0;
}
