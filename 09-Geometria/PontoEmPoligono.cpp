/*
 * PontoEmPoligono (qualquer polígono simples: ray casting e winding number)
 * O que resolve: classificar pontos como DENTRO, FORA ou na BORDA de um polígono que pode ser
 *   côncavo (Point in Polygon). Também serve para convexos.
 * Ideia (raio): dispara uma semirreta de q para a direita e conta quantas arestas ela cruza.
 *   Ímpar = dentro, par = fora (cada cruzamento troca fora/dentro; no infinito estamos fora).
 *   Casos chatos:
 *   1) Borda: teste onSeg em cada aresta ANTES.
 *   2) Raio passando por vértice/aresta horizontal: regra meio-aberta, a aresta (a, b) só conta se
 *      (a.y > q.y) != (b.y > q.y) (vértice na altura de q é tratado como "um pouco abaixo").
 *   3) O cruzamento está à direita de q? Sem dividir: c = cross(b-a, q-a); conta se
 *      (c > 0) == (b.y > a.y).
 *   Winding number: aresta que sobe com q à esquerda soma +1, que desce com q à direita soma -1;
 *   total != 0 = dentro (iguais ao raio em polígono simples; diferem se o polígono se cruza).
 * Complexidade: O(n) por ponto (n * m <= ~10^8).
 * Cuidados: os truques do convexo (soma de áreas, busca binária no leque) ERRAM em polígono côncavo.
 *   Não use a.y >= q.y na regra (conta vértice errado).
 * Origem: PDF Aula 10 (Geometria), seção 8.
 */
#include <bits/stdc++.h>
using namespace std;
#define endl '\n'
#define ll long long

struct P { ll x, y; };
P operator-(P a, P b){ return {a.x - b.x, a.y - b.y}; }
ll cross(P a, P b){ return a.x * b.y - a.y * b.x; }
ll dot(P a, P b){ return a.x * b.x + a.y * b.y; }
bool onSeg(P a, P b, P c){ return cross(b - a, c - a) == 0 && dot(c - a, c - b) <= 0; }

// 0 = fora, 1 = dentro, 2 = na borda
int pointInPolygon(const vector<P>& p, P q){
    int n = p.size();
    bool dentro = false;
    for (int i = 0; i < n; i++){
        P a = p[i], b = p[(i + 1) % n];
        if (onSeg(a, b, q)) return 2;                       // borda
        if ((a.y > q.y) != (b.y > q.y)){                    // a aresta cruza a altura de q
            ll c = cross(b - a, q - a);
            if ((c > 0) == (b.y > a.y)) dentro = !dentro;   // cruza o raio à direita de q
        }
    }
    return dentro ? 1 : 0;
}

// != 0: dentro (chame onSeg antes se precisar da borda)
int windingNumber(const vector<P>& p, P q){
    int n = p.size(), wn = 0;
    for (int i = 0; i < n; i++){
        P a = p[i], b = p[(i + 1) % n];
        if (a.y <= q.y){
            if (b.y > q.y && cross(b - a, q - a) > 0) wn++;  // aresta sobe, q à esquerda
        } else {
            if (b.y <= q.y && cross(b - a, q - a) < 0) wn--; // aresta desce, q à direita
        }
    }
    return wn;
}

int main(){

    ios_base::sync_with_stdio(false);
    cin.tie(0);

    int n, m; cin >> n >> m;
    vector<P> p(n);
    for (auto& v : p) cin >> v.x >> v.y;
    while (m--){
        P q; cin >> q.x >> q.y;
        int r = pointInPolygon(p, q);
        cout << (r == 2 ? "BOUNDARY" : r == 1 ? "INSIDE" : "OUTSIDE") << endl;
    }

    return 0;
}
