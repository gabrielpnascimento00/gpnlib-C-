/*
 * Sudoku (backtracking com marcação)
 * O que resolve: completar um Sudoku 9x9 (0 = vazio) ou dizer que não tem solução.
 *   Serve de modelo para qualquer "preencher células respeitando restrições".
 * Ideia: percorre as 81 posições em ordem. Em cada vazia tenta os dígitos 1..9 que ainda não
 *   estão na linha, na coluna e na caixa 3x3 (três tabelas bool deixam o teste O(1)).
 *   Se a recursão falhar, desfaz a marcação e tenta o próximo dígito.
 * Complexidade: exponencial no pior caso, rápido na prática para 9x9.
 * Cuidados: valide a entrada antes (dígito repetido já na entrada = "No solution");
 *   limpe as tabelas entre casos de teste.
 * Caixa (índices de 1 a 9): caixa = (ceil(lin/3) - 1) * 3 + ceil(col/3)  ==  ((lin-1)/3)*3 + (col-1)/3 + 1
 * Origem: Homework_2/H.cpp.
 */
#include <bits/stdc++.h>
using namespace std;
#define endl '\n'
#define ll long long

int tab[10][10];
bool linhas[10][10], colunas[10][10], caixas[10][10]; // [qual linha/coluna/caixa][dígito]

int caixaDe(int lin, int col){ return ((lin - 1) / 3) * 3 + (col - 1) / 3 + 1; }

bool Solve(int posicao){ // posições de 1 a 81
    if (posicao == 82) return true; //Preencheu tudo
    int linha = (posicao - 1) / 9 + 1;
    int coluna = (posicao - 1) % 9 + 1;
    int caixa = caixaDe(linha, coluna);
    if (tab[linha][coluna] != 0) return Solve(posicao + 1); //Já veio preenchida

    for (int a = 1; a <= 9; a++){
        if (linhas[linha][a] || colunas[coluna][a] || caixas[caixa][a]) continue; //Dígito já usado
        tab[linha][coluna] = a;
        linhas[linha][a] = colunas[coluna][a] = caixas[caixa][a] = true;
        if (Solve(posicao + 1)) return true;
        tab[linha][coluna] = 0; //Desfaz para as próximas tentativas
        linhas[linha][a] = colunas[coluna][a] = caixas[caixa][a] = false;
    }
    return false;
}

int main(){

    ios_base::sync_with_stdio(false);
    cin.tie(0);

    int t; cin >> t;
    while (t--){
        memset(tab, 0, sizeof tab); memset(linhas, 0, sizeof linhas);
        memset(colunas, 0, sizeof colunas); memset(caixas, 0, sizeof caixas);
        bool invalido = false;
        for (int lin = 1; lin <= 9; lin++){
            for (int col = 1; col <= 9; col++){
                int a; cin >> a;
                tab[lin][col] = a;
                if (a == 0) continue;
                int caixa = caixaDe(lin, col);
                if (linhas[lin][a] || colunas[col][a] || caixas[caixa][a]) invalido = true;
                linhas[lin][a] = colunas[col][a] = caixas[caixa][a] = true;
            }
        }
        if (!invalido && Solve(1)){
            for (int i = 1; i <= 9; i++){
                for (int j = 1; j <= 9; j++) cout << tab[i][j] << (j < 9 ? " " : "");
                cout << endl;
            }
        } else {
            cout << "No solution" << endl;
        }
    }

    return 0;
}
