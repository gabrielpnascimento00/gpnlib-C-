/*
 * NRainhas (backtracking)
 * O que resolve: contar/achar formas de colocar 8 (ou N) rainhas sem ataques, com casas
 *   bloqueadas (Chessboard and Queens, CSES). Modelo geral de backtracking:
 *   escolhe -> testa se é válido -> recursão -> desfaz a escolha.
 * Ideia: uma rainha por linha. Na linha l tenta cada coluna c livre e segura
 *   (sem rainha na mesma coluna nem nas duas diagonais das linhas anteriores).
 * Complexidade: O(N!) no pior caso, bem menos com a poda (8 rainhas é instantâneo).
 * Otimização: guardar col[c], diag1[l + c] e diag2[l - c + N - 1] em vetores bool deixa
 *   PossoColocar O(1) (em vez de O(l)).
 * Origem: Homework_2/F.cpp.
 */
#include <bits/stdc++.h>
using namespace std;
#define endl '\n'
#define ll long long

const int N = 8;

bool PossoColocar(int l, int c, vector<vector<bool>>& tabuleiro){
    for (int i = 0; i < l; i++){ //Percorre todas as linhas antes da linha atual
        if (tabuleiro[i][c]) return false; //Mesma coluna
        int diag = l - i; //Quantas casas andar (pra esq e pra dir) para achar uma rainha na diagonal
        if ((c + diag < N) && (tabuleiro[i][c + diag])) return false; //Diagonal da direita
        if ((c - diag >= 0) && (tabuleiro[i][c - diag])) return false; //Diagonal da esquerda
    }
    return true;
}

int Solve(int l, vector<vector<bool>>& tabuleiro, vector<string>& bloq){
    if (l == N) return 1; //Passou da última linha: achou uma solução
    int total = 0;
    for (int c = 0; c < N; c++){
        if (bloq[l][c] == '*') continue;               //Casa bloqueada
        if (!PossoColocar(l, c, tabuleiro)) continue;  //Coluna não segura
        tabuleiro[l][c] = true;                        //Escolhe
        total += Solve(l + 1, tabuleiro, bloq);        //Recursão na próxima linha
        tabuleiro[l][c] = false;                       //Desfaz (backtrack)
    }
    return total;
}

int main(){

    ios_base::sync_with_stdio(false);
    cin.tie(0);

    vector<vector<bool>> tabuleiro(N, vector<bool>(N, false));
    vector<string> bloq(N);
    for (int i = 0; i < N; i++) cin >> bloq[i]; // '.' livre, '*' bloqueada
    cout << Solve(0, tabuleiro, bloq) << endl;

    return 0;
}
