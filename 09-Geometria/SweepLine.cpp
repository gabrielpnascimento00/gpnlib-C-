/*
 * SweepLine (varredura com eventos)
 * O que resolve: máximo de intervalos abertos ao mesmo tempo (Restaurant Customers, salas de reunião),
 *   quantos intervalos cobrem cada ponto, tamanho da união de intervalos; qualquer problema em que
 *   "ordenar por posição e atualizar um estado" simplifica.
 * Ideia: cada intervalo [l, r] vira dois eventos: (l, abre) e (r, fecha). Ordena os 2n eventos e
 *   percorre mantendo o estado (quantos estão abertos). A resposta é lida durante a varredura.
 * Complexidade: O(n log n) (o sort domina).
 * Cuidados: empate! Com fecha = 0 e abre = 1, o sort de pair coloca o FECHA antes do ABRE no mesmo
 *   instante: intervalos que só se encostam NÃO contam como sobrepostos. Se devem contar, inverta
 *   os códigos (abre = 0, fecha = 1).
 * Mesmo resultado do vetor de diferenças (01-EstruturasDeDados/DifferenceArray.cpp), mas a versão com
 *   eventos generaliza melhor (dá para misturar tipos de eventos na mesma ordenação).
 * Origem: PDF Aula 10 (Geometria), seção 1.
 */
#include <bits/stdc++.h>
using namespace std;
#define endl '\n'
#define ll long long

int main(){

    ios_base::sync_with_stdio(false);
    cin.tie(0);

    int n; cin >> n;
    vector<pair<int,int>> events;
    for (int i = 0; i < n; i++){
        int l, r; cin >> l >> r;
        events.push_back({l, 1});   // 1 = abre (chegada)
        events.push_back({r, 0});   // 0 = fecha (saída)
    }
    sort(events.begin(), events.end());
    int atual = 0, melhor = 0;
    for (auto [tempo, tipo] : events){
        if (tipo == 1) atual++;
        else atual--;
        melhor = max(melhor, atual);
    }
    cout << melhor << endl;

    return 0;
}
