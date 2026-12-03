/*
 * EditDistance (distância de edição / Levenshtein)
 * O que resolve: menor número de operações (inserir, remover, trocar um caractere) para
 *   transformar a em b.
 * Ideia: dp[i][j] = custo para igualar os prefixos a[0..i) e b[0..j).
 *   Letras iguais: dp[i][j] = dp[i-1][j-1].
 *   Diferentes: 1 + min(dp[i-1][j-1] (troca), dp[i-1][j] (remove de a), dp[i][j-1] (insere em a)).
 *   Base: dp[k][0] = k e dp[0][l] = l (contra a string vazia).
 * Complexidade: O(|a| * |b|) tempo e memória (dá para guardar só 2 linhas).
 * Cuidados: dp em índices 1..n, string em 0..n-1 (por isso a[i-1]).
 * Origem: Homework_5/H.cpp.
 */
#include <bits/stdc++.h>
using namespace std;
#define endl '\n'
#define ll long long

int editDistance(const string& a, const string& b){
    int tam1 = a.size(), tam2 = b.size();
    vector<vector<int>> dp(tam1 + 1, vector<int>(tam2 + 1));
    for (int k = 0; k <= tam1; k++) dp[k][0] = k; // prefixo de a contra vazio
    for (int l = 0; l <= tam2; l++) dp[0][l] = l; // vazio contra prefixo de b
    for (int i = 1; i <= tam1; i++){
        for (int j = 1; j <= tam2; j++){
            if (a[i - 1] == b[j - 1]) dp[i][j] = dp[i - 1][j - 1];
            else dp[i][j] = 1 + min({dp[i - 1][j - 1], dp[i - 1][j], dp[i][j - 1]});
        }
    }
    return dp[tam1][tam2];
}

int main(){

    ios_base::sync_with_stdio(false);
    cin.tie(0);

    string a, b; cin >> a >> b;
    cout << editDistance(a, b) << endl;

    return 0;
}
