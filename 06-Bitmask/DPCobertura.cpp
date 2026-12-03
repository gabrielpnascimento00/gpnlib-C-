/*
 * DPCobertura (dp[mask] = custo para cobrir um conjunto)
 * O que resolve: itens com custo cobrem subconjuntos de B propriedades (vitaminas, habilidades);
 *   menor custo para ter todas (Vitamins, CF 1042B). N pode ser enorme, B pequeno.
 *   Também: menor número de "ações" (retas, grupos) para cobrir N <= 20 objetos (set cover pequeno).
 * Ideia: dp[mask] = menor custo para ter (pelo menos) as propriedades de mask. dp[0] = 0.
 *   Para cada item (custo, m): dp[j | m] = min(dp[j | m], dp[j] + custo) para todo j.
 *   O OR é idempotente, então atualizar no próprio vetor não usa o item duas vezes com ganho.
 * Complexidade: O(2^B * N).
 * Truque do "menor descoberto" (cobrir N objetos, report Contest_7, problema Gabmei):
 *   a ordem das ações não importa, então toda transição cobre o menor objeto ainda descoberto
 *   i = __builtin_ctz(~mask). Cai de O(2^n * n²) para O(2^n * n). (função coberturaMinima abaixo)
 * Cuidados: INF + custo estoura int: long long e "if (dp[j] == INF) continue".
 * Origem: Homework_6/A (Sem bitmask).cpp (testava as 7 combinações à mão; aqui a versão com bitmask)
 *   e Contest_7/relatorio-dp-bitmasks.md (seções 4 e 7).
 */
#include <bits/stdc++.h>
using namespace std;
#define endl '\n'
#define ll long long

const ll INF = 1e18;

// acoes[i][j] = máscara dos objetos cobertos pela ação definida por (i, j) (ex.: reta pelos pontos i e j,
// com acoes[i][i] = 1 << i). Devolve o menor número de ações para cobrir os n objetos.
int coberturaMinima(int n, const vector<vector<int>>& acoes){
    int cheia = (1 << n) - 1;
    vector<int> dp(1 << n, INT_MAX);
    dp[0] = 0;
    for (int mask = 0; mask < cheia; mask++){
        if (dp[mask] == INT_MAX) continue;
        int i = __builtin_ctz(~mask);              // menor objeto descoberto (existe pois mask < cheia)
        for (int j = 0; j < n; j++){
            int nova = mask | acoes[i][j];
            dp[nova] = min(dp[nova], dp[mask] + 1);
        }
    }
    return dp[cheia];
}

int main(){

    ios_base::sync_with_stdio(false);
    cin.tie(0);

    // Vitamins: n sucos "preço vitaminas" (vitaminas A, B, C)
    int n; cin >> n;
    vector<ll> dp(8, INF); // 3 vitaminas -> 2^3 máscaras
    dp[0] = 0;
    for (int i = 0; i < n; i++){
        ll custo; string s; cin >> custo >> s;
        int m = 0;
        for (char v : s) m |= 1 << (v - 'A');
        for (int j = 0; j < 8; j++){
            if (dp[j] == INF) continue;
            dp[j | m] = min(dp[j | m], dp[j] + custo);
        }
    }
    cout << (dp[7] == INF ? -1 : dp[7]) << endl;

    return 0;
}
