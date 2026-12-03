/*
 * DPLinear (DP em sequência: custo mínimo e DP com estados)
 * O que resolve:
 *   (1) Frog: sapo pula 1 ou 2 pedras, custo |h[i] - h[j]|, menor custo até a última.
 *   (2) Vacation: a cada dia escolhe uma de 3 atividades, sem repetir a do dia anterior,
 *       maximizando a felicidade. Modelo de "DP com estado = última escolha".
 * Ideia: (1) ans[i] = min(ans[i-1] + |h[i]-h[i-1]|, ans[i-2] + |h[i]-h[i-2]|).
 *        (2) esc_a = a + max(ant_b, ant_c) (e igual para b e c); só o dia anterior importa,
 *            então bastam 3 variáveis (memória O(1)).
 * Complexidade: O(n) (Frog com k pulos: O(n * k)).
 * Origem: Homework_5/B.cpp (Frog 1) e Homework_5/C.cpp (Vacation), AtCoder DP Contest.
 */
#include <bits/stdc++.h>
using namespace std;
#define endl '\n'
#define ll long long

const ll INF = 1e18;

// (1) Frog com até k pulos (k = 2 no Frog 1). h é 1-indexado.
ll frog(const vector<ll>& h, int n, int k){
    vector<ll> ans(n + 1, INF);
    ans[1] = 0;
    for (int i = 2; i <= n; i++)
        for (int j = 1; j <= k && i - j >= 1; j++)
            ans[i] = min(ans[i], ans[i - j] + abs(h[i] - h[i - j]));
    return ans[n];
}

int main(){

    ios_base::sync_with_stdio(false);
    cin.tie(0);

    // (2) Vacation: n dias, cada um com a b c
    int n; cin >> n;
    ll ant_a = 0, ant_b = 0, ant_c = 0;
    for (int i = 0; i < n; i++){
        ll a, b, c; cin >> a >> b >> c;
        ll esc_a = a + max(ant_b, ant_c); // hoje a: ontem foi b ou c
        ll esc_b = b + max(ant_a, ant_c);
        ll esc_c = c + max(ant_a, ant_b);
        ant_a = esc_a; ant_b = esc_b; ant_c = esc_c;
    }
    cout << max({ant_a, ant_b, ant_c}) << endl;

    return 0;
}
