/*
 * MedianaJanelaDeslizante (dois multisets)
 * O que resolve: mediana de cada janela de tamanho k (Sliding Window Median, CSES).
 *   Serve também para "mediana dinâmica" com inserções e remoções.
 * Ideia: lim_esq guarda a metade menor (tamanho (k+1)/2) e lim_dir a metade maior.
 *   A mediana é o maior elemento de lim_esq. A cada passo: insere o novo no lado certo,
 *   remove o que saiu (de onde ele estiver) e rebalanceia os tamanhos.
 * Complexidade: O(n log k).
 * Cuidados: em multiset, erase(valor) apaga TODAS as cópias; use erase(find(valor)) para apagar uma.
 *   Para k par, esta versão devolve a menor das duas medianas.
 * Origem: Homework_1/H.cpp.
 */
#include <bits/stdc++.h>
using namespace std;
#define endl '\n'
#define ll long long

int main(){

    ios_base::sync_with_stdio(false);
    cin.tie(0);

    int n, k; cin >> n >> k;
    vector<ll> arr(n);
    multiset<ll> lim_esq, lim_dir; // metade menor | metade maior
    for (int i = 0; i < n; i++){
        cin >> arr[i];
        if (i < k) lim_esq.insert(arr[i]);
    }
    // Primeira janela: passa os k/2 maiores para a direita
    for (int i = 0; i < k / 2; i++){
        auto num = prev(lim_esq.end());
        lim_dir.insert(*num);
        lim_esq.erase(num);
    }
    cout << *lim_esq.rbegin();

    int meta = (k + 1) / 2; // tamanho ideal da metade esquerda
    for (int i = k; i < n; i++){
        ll entrou = arr[i], saiu = arr[i - k];

        // Adiciona o número que entrou
        if (!lim_esq.empty() && entrou <= *lim_esq.rbegin()) lim_esq.insert(entrou);
        else lim_dir.insert(entrou);

        // Remove UMA cópia do número que saiu (de onde ele estiver)
        auto it = lim_esq.find(saiu);
        if (it != lim_esq.end()) lim_esq.erase(it);
        else lim_dir.erase(lim_dir.find(saiu));

        // Rebalanceia os tamanhos
        while ((int)lim_esq.size() > meta){
            auto num = prev(lim_esq.end());
            lim_dir.insert(*num);
            lim_esq.erase(num);
        }
        while ((int)lim_esq.size() < meta){
            auto num = lim_dir.begin();
            lim_esq.insert(*num);
            lim_dir.erase(num);
        }
        cout << " " << *lim_esq.rbegin();
    }
    cout << endl;

    return 0;
}
