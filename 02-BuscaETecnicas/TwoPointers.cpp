/*
 * TwoPointers (dois ponteiros / janela variável)
 * O que resolve: maior/menor subarray que respeita uma condição monótona (soma <= t,
 *   diferença <= 5...), pares/triplas com soma alvo em vetor ordenado, intercalar sequências.
 * Ideia: r avança sempre; l só avança quando a janela [l, r] fica inválida. Como l e r
 *   só andam para frente, o total é O(n). Em vetor ordenado, para "soma = alvo", um ponteiro
 *   começa em cada ponta: soma grande -> r--, soma pequena -> l++.
 * Complexidade: O(n) (mais O(n log n) se precisar ordenar). 3SUM: O(n²).
 * Cuidados: a condição precisa ser monótona (só funciona com números não negativos no caso da soma).
 *   Em 3SUM guarde o índice original antes de ordenar (pair<valor, índice>).
 * Onde apareceu:
 *   - Homework_2/K.cpp: maior subarray com soma <= t (janela variável).
 *   - Homework_2/C.cpp: maior grupo com max - min <= 5 (ordena + janela).
 *   - Contest_3/H.cpp (Sum of Three Values): fixa i e usa dois ponteiros no resto.
 *   - Contest_5/K.cpp: ponteiros nas duas pontas da string (p1++, p2--).
 *   - Contest_1/C.cpp, Contest_7/H.cpp: intercalar sequências (merge) com um ponteiro em cada.
 *   - Two sum sem ordenar: map (01-EstruturasDeDados/STLDicas.cpp, Homework_2/L.cpp).
 */
#include <bits/stdc++.h>
using namespace std;
#define endl '\n'
#define ll long long
#define all(x) x.begin(), x.end()

// Maior janela com soma <= t (valores não negativos)
int maiorJanelaSoma(const vector<ll>& arr, ll t){
    int l = 0, max_ans = 0;
    ll soma = 0;
    for (int r = 0; r < (int)arr.size(); r++){
        soma += arr[r];
        while (soma > t){ soma -= arr[l]; l++; } // janela inválida: encolhe pela esquerda
        max_ans = max(max_ans, r - l + 1);
    }
    return max_ans;
}

// 3SUM: três posições (1-indexadas) com soma k, ou {} se impossível
vector<int> tresSoma(const vector<ll>& a, ll k){
    int n = a.size();
    vector<pair<ll,int>> num_pos(n);
    for (int i = 0; i < n; i++) num_pos[i] = {a[i], i + 1};
    sort(all(num_pos));
    for (int i = 0; i < n; i++){                 // ponteiro 1 fixo
        int l = i + 1, r = n - 1;                // ponteiros 2 e 3
        ll falta = k - num_pos[i].first;
        while (l < r){
            ll soma_atual = num_pos[l].first + num_pos[r].first;
            if (soma_atual == falta) return {num_pos[i].second, num_pos[l].second, num_pos[r].second};
            if (soma_atual > falta) r--; else l++;
        }
    }
    return {};
}

int main(){

    ios_base::sync_with_stdio(false);
    cin.tie(0);

    // Exemplo: Sum of Three Values (n, k e o vetor)
    int n; ll k; cin >> n >> k;
    vector<ll> a(n);
    for (auto& x : a) cin >> x;
    auto r = tresSoma(a, k);
    if (r.empty()) cout << "IMPOSSIBLE" << endl;
    else cout << r[0] << " " << r[1] << " " << r[2] << endl;

    return 0;
}
