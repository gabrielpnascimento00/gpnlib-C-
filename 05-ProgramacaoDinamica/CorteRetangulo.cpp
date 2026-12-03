/*
 * CorteRetangulo (DP de cortes / intervalos em 2D)
 * O que resolve: menor número de cortes retos para dividir um retângulo a x b em quadrados
 *   (Rectangle Cutting). Modelo de "DP que tenta todos os pontos de divisão".
 * Ideia: dp[x][y] = menor número de cortes para o retângulo x por y. Quadrado: dp[x][x] = 0.
 *   Corte vertical na posição i: 1 + dp[i][y] + dp[x-i][y]. Horizontal em j: 1 + dp[x][j] + dp[x][y-j].
 *   Os subproblemas são sempre menores, então a ordem crescente de x e y funciona.
 * Complexidade: O(a * b * (a + b)) (500 x 500 x 1000 = 2,5 * 10^8, passa em C++).
 * Mesma estrutura de DP de intervalos: dp[l][r] = min sobre k de dp[l][k] + dp[k+1][r] + custo.
 * Origem: Homework_5/L.cpp.
 */
#include <bits/stdc++.h>
using namespace std;
#define endl '\n'
#define ll long long

int main(){

    ios_base::sync_with_stdio(false);
    cin.tie(0);

    const int INF = 1e9;
    int a, b; cin >> a >> b;
    vector<vector<int>> dp(a + 1, vector<int>(b + 1, INF));
    for (int x = 1; x <= a; x++){
        for (int y = 1; y <= b; y++){
            if (x == y){ dp[x][y] = 0; continue; }       // já é quadrado
            for (int i = 1; i <= x - 1; i++)             // corte no lado x
                dp[x][y] = min(dp[x][y], 1 + dp[i][y] + dp[x - i][y]);
            for (int j = 1; j <= y - 1; j++)             // corte no lado y
                dp[x][y] = min(dp[x][y], 1 + dp[x][j] + dp[x][y - j]);
        }
    }
    cout << dp[a][b] << endl;

    return 0;
}
