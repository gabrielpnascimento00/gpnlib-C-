/*
 * GulosoComHeap (escolha gulosa com "arrependimento")
 * O que resolve: escolher o máximo de itens mantendo uma soma acumulada >= 0
 *   (poções: beber o máximo de poções sem a vida ficar negativa, Codeforces 1526C).
 * Ideia: pega tudo. Quando a soma fica negativa, desfaz a pior escolha feita até agora
 *   (o item mais negativo), que está no topo de uma heap de mínimo. Trocar a pior escolha
 *   nunca piora o futuro, então o guloso é ótimo.
 * Complexidade: O(n log n).
 * Padrão geral: "pegue sempre e, se estourar uma restrição, devolva o pior que pegou" (heap).
 * Origem: Homework_1/D.cpp.
 */
#include <bits/stdc++.h>
using namespace std;
#define endl '\n'
#define ll long long

int main(){

    ios_base::sync_with_stdio(false);
    cin.tie(0);

    int n; cin >> n;
    int ans = 0;
    ll vida = 0;
    priority_queue<ll, vector<ll>, greater<ll>> neg; // escolhas negativas, menor no topo
    while (n--){
        ll valor_a; cin >> valor_a;
        if (valor_a < 0) neg.push(valor_a);
        vida += valor_a;
        ans++;
        if (vida < 0){ // estourou: desfaz a pior escolha
            vida -= neg.top();
            ans--;
            neg.pop();
        }
    }
    cout << ans << endl;

    return 0;
}
