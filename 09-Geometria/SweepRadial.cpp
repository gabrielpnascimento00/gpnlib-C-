/*
 * SweepRadial (ordenar pontos por ângulo)
 * O que resolve: ordenar pontos em volta de um centro (sentido anti-horário); contar/maximizar pontos
 *   dentro de um setor ou semiplano pela origem (farol, câmera, antena); visibilidade.
 * Ideia (exata, sem double): divide o plano em duas metades: half = 0 para ângulos em [0°, 180°) e
 *   half = 1 para [180°, 360°). Metades diferentes: compara a metade. Mesma metade: o ângulo entre os
 *   dois é < 180°, então cross(p, q) > 0 diz que p vem antes de q.
 *   (Só com cross falha: p a 10° e q a 200° dão cross negativo.)
 *   Jeito fácil e impreciso: sort por atan2(y, x) (double, em (-π, π]).
 * Farol (semiplano [θ, θ+180°) com mais pontos): ordena por ângulo; para cada i como primeiro ponto,
 *   avança j (dois ponteiros, circular com j % n) enquanto v[j] estiver a menos de 180° de v[i].
 * Complexidade: O(n log n).
 * Cuidados: tire a origem (0,0) da lista (não tem ângulo). Pontos na mesma direção empatam (cross 0):
 *   desempate por distância (dot(p,p) < dot(q,q)) se precisar.
 * Origem: PDF Aula 10 (Geometria), seção 2.
 */
#include <bits/stdc++.h>
using namespace std;
#define endl '\n'
#define ll long long

struct P { ll x, y; };
ll cross(P a, P b){ return a.x * b.y - a.y * b.x; }
ll dot(P a, P b){ return a.x * b.x + a.y * b.y; }

int half(P p){ return (p.y < 0 || (p.y == 0 && p.x < 0)); } // 0: [0°,180°)  1: [180°,360°)
bool cmp_ang(const P& p, const P& q){
    if (half(p) != half(q)) return half(p) < half(q);
    return cross(p, q) > 0;
}

int main(){

    ios_base::sync_with_stdio(false);
    cin.tie(0);

    // Farol na origem: maior quantidade de pontos num semiplano [θ, θ+180°)
    int n; cin >> n;
    vector<P> v(n);
    for (auto& p : v) cin >> p.x >> p.y;
    sort(v.begin(), v.end(), cmp_ang);
    int ans = 0, j = 0;
    for (int i = 0; i < n; i++){
        if (j < i + 1) j = i + 1;
        while (j < i + n){
            P w = v[j % n];
            ll c = cross(v[i], w);
            if (c > 0 || (c == 0 && dot(v[i], w) > 0)) j++; // ainda dentro de [ângulo de i, +180°)
            else break;
        }
        ans = max(ans, j - i);
    }
    cout << ans << endl;

    return 0;
}
