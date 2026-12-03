/*
 * EmpacotamentoBitmask (dp[mask] = par (viagens, peso da viagem atual))
 * O que resolve: menor número de viagens de um elevador com capacidade X levando N <= 20 pessoas
 *   (Elevator Rides); bin packing pequeno; "menor número de turnos/caixas".
 * Ideia: dp[mask] = melhor estado depois de levar as pessoas de mask, comparando
 *   lexicograficamente: menos viagens primeiro, depois menos peso na última viagem
 *   (mesmo número de viagens com a última mais leve deixa mais espaço).
 *   Para colocar a pessoa i: se cabe, soma na viagem atual; senão abre uma nova viagem só com ela.
 * Complexidade: O(2^n * n).
 * Cuidados: dp[0] = {1, 0} (uma viagem aberta e vazia); pair<int, ll> compara na ordem certa.
 * Origem: Homework_6/B.cpp.
 */
#include <bits/stdc++.h>
using namespace std;
#define endl '\n'
#define ll long long

int main(){

    ios_base::sync_with_stdio(false);
    cin.tie(0);

    int n; ll peso_max; cin >> n >> peso_max;
    vector<ll> pesos(n);
    for (auto& p : pesos) cin >> p;

    int total = 1 << n; // quantidade de subconjuntos
    vector<pair<int, ll>> dp(total, {n + 1, 0}); // {qte_viagens, peso_na_viagem_atual}
    dp[0] = {1, 0};
    for (int mask = 0; mask < total; mask++){
        for (int i = 0; i < n; i++){
            if (mask & (1 << i)) continue;           // pessoa i já foi levada
            int nova_mask = mask | (1 << i);
            pair<int, ll> tentativa;
            if (dp[mask].second + pesos[i] <= peso_max)
                tentativa = {dp[mask].first, dp[mask].second + pesos[i]}; // cabe na viagem atual
            else
                tentativa = {dp[mask].first + 1, pesos[i]};               // nova viagem só com ela
            dp[nova_mask] = min(dp[nova_mask], tentativa);
        }
    }
    cout << dp[total - 1].first << endl;

    return 0;
}
