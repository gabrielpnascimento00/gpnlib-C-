/*
 * PontoEmPoligonoConvexo (ponto em triângulo, O(n) e O(log n))
 * O que resolve: "o ponto A está dentro do polígono CONVEXO?" para muitas consultas (borda conta
 *   como dentro); ponto dentro de triângulo; base de colisão e localização de pontos.
 * Ideias:
 *   - Triângulo ABC: M está dentro <=> área(MAB) + área(MBC) + área(MCA) == área(ABC)
 *     (com valores ABSOLUTOS dos crosses; fora, a soma fica maior). Tudo em inteiros.
 *   - O(n): mesma ideia com os triângulos (A, p[i], p[i+1]) de todas as arestas.
 *   - O(log n): leque a partir de p0. Fora se estiver à direita de p0->p1 ou à esquerda de p0->p(n-1).
 *     Senão, busca binária pela fatia (a pergunta "A está à esquerda de p0->p[i]?" é esq...esq dir...dir)
 *     e teste final na aresta p[l] -> p[l+1].
 *   - ConvexPoly (versão do slide): translada p0 para a origem e aceita polígono horário (inverte),
 *     então recebe direto a saída do ConvexHull.cpp.
 * Complexidade: O(n) por ponto (n * q <= ~10^8) ou O(log n) por ponto após O(n).
 * Cuidados: SÓ vale para polígono convexo (côncavo: PontoEmPoligono.cpp). Funções dentro_n e dentro
 *   esperam vértices em sentido ANTI-HORÁRIO e n >= 3, sem três vértices colineares seguidos.
 * Origem: PDF Aula 10 (Geometria), seção 4.
 */
#include <bits/stdc++.h>
using namespace std;
#define endl '\n'
#define ll long long

struct P { ll x, y; };
P operator-(P a, P b){ return {a.x - b.x, a.y - b.y}; }
ll cross(P a, P b){ return a.x * b.y - a.y * b.x; }
ll dot(P a, P b){ return a.x * b.x + a.y * b.y; }
int sgn(ll v){ return (v > 0) - (v < 0); }

bool ptInTriangle(P a, P b, P c, P p){ // borda conta como dentro
    ll s1    = llabs(cross(b - a, c - b));   // 2 * área de ABC
    ll area1 = llabs(cross(p - a, p - b));   // 2 * área de (p, a, b)
    ll area2 = llabs(cross(p - b, p - c));   // 2 * área de (p, b, c)
    ll area3 = llabs(cross(p - c, p - a));   // 2 * área de (p, c, a)
    return s1 == area1 + area2 + area3;
}

bool dentro_n(const vector<P>& p, P a){ // O(n)
    int n = p.size();
    ll area2 = 0, soma = 0;
    for (int i = 0; i < n; i++){
        P u = p[i], w = p[(i + 1) % n];
        area2 += cross(u, w);
        soma += llabs(cross(u - a, w - a)); // dobro da área do triângulo (a, u, w)
    }
    return soma == llabs(area2);
}

bool dentro(const vector<P>& p, P a){ // O(log n), anti-horário
    int n = p.size();
    if (cross(p[1] - p[0], a - p[0]) < 0) return false;     // à direita de p0->p1
    if (cross(p[n - 1] - p[0], a - p[0]) > 0) return false; // à esquerda de p0->p(n-1)
    int l = 1, r = n - 1;                                    // l: esquerda/sobre; r: direita ou fim
    while (r - l > 1){
        int m = (l + r) / 2;
        if (cross(p[m] - p[0], a - p[0]) >= 0) l = m;
        else r = m;
    }
    return cross(p[l + 1] - p[l], a - p[l]) >= 0;            // lado certo da aresta p[l] -> p[l+1]
}

struct ConvexPoly {
    vector<P> seq; // vértices 1..n-1 relativos a p0
    P tr;          // p0 (a translação)
    int n;
    ConvexPoly(vector<P> p){
        ll a2 = 0;
        for (int i = 0; i < (int)p.size(); i++) a2 += cross(p[i], p[(i + 1) % p.size()]);
        if (a2 < 0) reverse(p.begin(), p.end());             // garante anti-horário
        tr = p[0];
        seq.assign(p.begin() + 1, p.end());
        for (auto& v : seq) v = v - tr;
        n = seq.size();
    }
    bool inside(P q){ // borda conta como dentro
        q = q - tr;
        if (cross(seq[0], q) != 0 && sgn(cross(seq[0], q)) != sgn(cross(seq[0], seq[n - 1]))) return false;
        if (cross(seq[n - 1], q) != 0 && sgn(cross(seq[n - 1], q)) != sgn(cross(seq[n - 1], seq[0]))) return false;
        if (cross(seq[0], q) == 0) return dot(seq[0], seq[0]) >= dot(q, q); // na reta de seq[0]
        int l = 0, r = n - 1;
        while (r - l > 1){
            int mid = (l + r) / 2;
            if (cross(seq[mid], q) >= 0) l = mid;
            else r = mid;
        }
        return ptInTriangle(seq[l], seq[l + 1], P{0, 0}, q);
    }
};

int main(){

    ios_base::sync_with_stdio(false);
    cin.tie(0);

    // Polígono convexo anti-horário com n vértices e q pontos: DENTRO (inclui borda) ou FORA
    int n; cin >> n;
    vector<P> p(n);
    for (auto& v : p) cin >> v.x >> v.y;
    int q; cin >> q;
    while (q--){
        P a; cin >> a.x >> a.y;
        cout << (dentro(p, a) ? "DENTRO" : "FORA") << endl;
    }

    return 0;
}
