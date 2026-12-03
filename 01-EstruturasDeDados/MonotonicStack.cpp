/*
 * MonotonicStack (pilha monótona)
 * O que resolve: para cada elemento, o primeiro menor (ou maior) à esquerda e à direita.
 *   Exemplos: soma dos mínimos de todos os subarrays, maior retângulo no histograma,
 *   "próximo elemento maior".
 * Ideia: a pilha guarda índices com valores crescentes. Quando chega um valor menor ou igual,
 *   os do topo saem; para quem sai (meio), o novo topo é o menor à esquerda (lim_e)
 *   e o índice atual i é o primeiro menor à direita (lim_d).
 *   O elemento meio é o mínimo de (meio - lim_e) * (lim_d - meio) subarrays.
 * Complexidade: O(n) (cada índice entra e sai da pilha uma vez).
 * Cuidados: o sentinela (valor 0 no fim, ou -INF se houver negativos) esvazia a pilha.
 *   Use >= de um lado e > do outro para não contar duas vezes valores repetidos.
 * Origem: Homework_1/L.cpp (soma dos mínimos de todos os subarrays).
 */
#include <bits/stdc++.h>
using namespace std;
#define endl '\n'
#define ll long long

int main(){

    ios_base::sync_with_stdio(false);
    cin.tie(0);

    int n; cin >> n;
    vector<ll> arr(n);
    for (auto& x : arr) cin >> x;

    stack<int> ind;
    ll resultado_soma = 0;
    for (int i = 0; i <= n; i++){
        ll curr_valor = (i == n ? LLONG_MIN : arr[i]); // sentinela no fim esvazia a pilha
        while (!ind.empty() && arr[ind.top()] >= curr_valor){
            int meio = ind.top(); ind.pop();
            int lim_e = ind.empty() ? -1 : ind.top(); // primeiro menor à esquerda (-1 = nenhum)
            int lim_d = i;                            // primeiro menor ou igual à direita
            ll sub_esq = meio - lim_e;  // escolhas de começo
            ll sub_dir = lim_d - meio;  // escolhas de fim
            resultado_soma += sub_esq * sub_dir * arr[meio];
        }
        ind.push(i);
    }
    cout << resultado_soma << endl;

    // Variação "próximo menor à esquerda" de cada i:
    //   while(!st.empty() && a[st.top()] >= a[i]) st.pop();
    //   esq[i] = st.empty() ? -1 : st.top();  st.push(i);

    return 0;
}
