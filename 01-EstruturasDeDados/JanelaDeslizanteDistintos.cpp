/*
 * JanelaDeslizanteDistintos (sliding window com mapa de frequência)
 * O que resolve: para cada janela de tamanho k, quantos valores distintos ela tem
 *   (ou qualquer informação que dá para atualizar quando 1 elemento entra e 1 sai).
 * Ideia: calcula a primeira janela; depois, a cada passo, tira a[i-k] e coloca a[i].
 *   freq[x] guarda quantas vezes x aparece na janela; quando freq vira 0 um distinto sai,
 *   quando sai de 0 para 1 um distinto entra.
 * Complexidade: O(n log n) com map (O(n) com unordered_map ou vetor se os valores forem pequenos).
 * Origem: Homework_1/E.cpp (Distinct Values in Subarrays / janela de tamanho k).
 */
#include <bits/stdc++.h>
using namespace std;
#define endl '\n'
#define ll long long

int main(){

    ios_base::sync_with_stdio(false);
    cin.tie(0);

    int n, k; cin >> n >> k;
    vector<int> arr(n);
    for (int i = 0; i < n; i++) cin >> arr[i];

    map<int, int> freq; // ocorrências de cada número na janela atual
    int diferentes = 0;

    // Primeira janela [0, k)
    for (int i = 0; i < k; i++){
        if (freq[arr[i]] == 0) diferentes++;
        freq[arr[i]]++;
    }
    cout << diferentes;

    // Desliza: sai arr[i-k], entra arr[i]
    for (int i = k; i < n; i++){
        int saindo = arr[i - k];
        freq[saindo]--;
        if (freq[saindo] == 0) diferentes--;

        int entrando = arr[i];
        if (freq[entrando] == 0) diferentes++;
        freq[entrando]++;

        cout << " " << diferentes;
    }
    cout << endl;

    return 0;
}
