/*
 * DifferenceArray (vetor de diferenças) com map
 * O que resolve: máximo de intervalos sobrepostos ao mesmo tempo (clientes num restaurante,
 *   salas necessárias); somar +v em vários intervalos e só depois consultar os valores.
 * Ideia: marca +1 no começo do intervalo e -1 no fim. Percorrendo em ordem (prefix sum),
 *   o valor acumulado em cada ponto é a quantidade de intervalos abertos ali.
 *   Usar map evita compressão de coordenadas quando os valores vão até 10^9.
 * Complexidade: O(n log n) com map; O(n + MAX) com vetor quando as posições são pequenas.
 * Cuidados: o -1 no ponto b faz o intervalo ser [a, b) (quem sai em b não conta com quem entra em b).
 *   Se intervalos que se encostam contam como sobrepostos, marque o -1 em b + 1.
 * Ver também: 09-Geometria/SweepLine.cpp (mesma ideia com eventos ordenados).
 * Origem: Homework_2/D.cpp (Restaurant Customers).
 */
#include <bits/stdc++.h>
using namespace std;
#define endl '\n'
#define ll long long

int main(){

    ios_base::sync_with_stdio(false);
    cin.tie(0);

    int t; cin >> t;
    map<int, int> intervalos;
    // Marca os começos do intervalo com +1 e o final com -1
    while (t--){
        int a, b; cin >> a >> b;
        intervalos[a] += 1;
        intervalos[b] -= 1;
    }
    // Soma acumulada em ordem de posição = intervalos abertos naquele ponto
    int atual = 0, maior = 0;
    for (const auto& c : intervalos){
        atual += c.second;
        maior = max(atual, maior);
    }
    cout << maior << endl;

    // Versão com vetor (posições pequenas, somando v em [l, r] inclusivo):
    //   diff[l] += v; diff[r + 1] -= v;  depois  valor[i] = valor[i-1] + diff[i]

    return 0;
}
