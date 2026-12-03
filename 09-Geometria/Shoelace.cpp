/*
 * Shoelace (área de polígono) + consultas de área com prefix sum
 * O que resolve: área de qualquer polígono SIMPLES (convexo ou não) dado em ordem (Polygon Area);
 *   orientação do polígono (sinal da área); área de "pedaços" p[l..r] em O(1) por consulta.
 * Ideia: 2 * área = | Σ cross(p[i], p[(i+1) % n]) |. Cada termo é a área orientada do triângulo
 *   (origem, p[i], p[i+1]); as partes de fora se cancelam. Soma > 0: anti-horário; < 0: horário.
 *   Prefix sum: ps[k] = Σ_{i<k} cross(p[i], p[i+1]). Dobro da área do polígono p[l], ..., p[r]:
 *     l <= r: ps[r] - ps[l] + cross(p[r], p[l])
 *     l >  r: ps[n] - ps[l] + ps[r] + cross(p[r], p[l])   (dá a volta; o slide errava esse caso)
 * Complexidade: O(n); consultas O(1) após O(n).
 * Cuidados: a função devolve o DOBRO da área (inteiro): só divida por 2 no fim (área termina em .5
 *   se for ímpar). Não esqueça o % n que fecha o polígono. Com coordenadas 10^9 e n grande use
 *   __int128 no acumulador. A consulta parcial só tem sentido geométrico em polígono convexo.
 * Origem: PDF Aula 10 (Geometria), seção 3.
 */
#include <bits/stdc++.h>
using namespace std;
#define endl '\n'
#define ll long long

struct P { ll x, y; };
ll cross(P a, P b){ return a.x * b.y - a.y * b.x; }

ll shoelace(const vector<P>& poly){ // DOBRO da área
    ll area2 = 0;
    int n = poly.size();
    for (int i = 0; i < n; i++) area2 += cross(poly[i], poly[(i + 1) % n]);
    return llabs(area2);
}

// consultas de área (polígono convexo, circular)
int n;
vector<P> p;
vector<ll> ps;
void build(){
    ps.assign(1, 0);
    for (int i = 0; i < n; i++) ps.push_back(ps.back() + cross(p[i], p[(i + 1) % n]));
}
ll query(int l, int r){ // dobro da área (com sinal) de p[l], p[l+1], ..., p[r]
    ll val;
    if (l <= r) val = ps[r] - ps[l];
    else val = ps[n] - ps[l] + ps[r];
    return val + cross(p[r], p[l]);   // aresta r -> l fecha o polígono
}

int main(){

    ios_base::sync_with_stdio(false);
    cin.tie(0);

    // Polygon Area (CSES): imprime o dobro da área
    cin >> n;
    p.resize(n);
    for (auto& v : p) cin >> v.x >> v.y;
    cout << shoelace(p) << endl;

    return 0;
}
