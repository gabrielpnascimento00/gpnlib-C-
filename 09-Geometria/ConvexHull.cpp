/*
 * ConvexHull (envoltória convexa, Andrew's monotone chain)
 * O que resolve: menor polígono convexo que contém todos os pontos ("elástico em volta de pregos"):
 *   perímetro/área da cerca, reduzir os pontos aos extremos (o par mais distante está na envoltória),
 *   preparar um polígono convexo para PontoEmPoligonoConvexo.cpp.
 * Ideia: ordena por x (desempate y). P1 (primeiro) e Pn (último) sempre entram. A reta P1-Pn divide
 *   em casca superior e inferior; cada casca é montada numa passada com uma PILHA: enquanto os
 *   últimos três pontos formarem uma virada errada (trecho côncavo), tira o penúltimo.
 *   Superior: só fica quem vira à DIREITA (cw); inferior: à ESQUERDA (ccw).
 * Complexidade: O(n log n) (o sort); a montagem é O(n) (cada ponto entra e sai da pilha uma vez).
 * Cuidados: a saída sai em sentido HORÁRIO começando no ponto mais à esquerda.
 *   incl = true mantém pontos colineares no meio das arestas (o CSES Convex Hull pede isso!);
 *   incl = false deixa só os vértices. LEIA o enunciado. Remova pontos repetidos (unique).
 * Exemplo 2 do PDF (fonte de luz): polígono convexo HORÁRIO e luz P fora dele: o lado a->b é
 *   iluminado se cross(b - a, P - a) > 0 (P estritamente à esquerda = lado de fora); colinear não
 *   ilumina. Resposta = 100 * (soma dos lados iluminados) / perímetro (função percentualIluminado).
 * Origem: PDF Aula 10 (Geometria), seção 7.
 */
#include <bits/stdc++.h>
using namespace std;
#define endl '\n'
#define ll long long

struct P { ll x, y; };
P operator-(P a, P b){ return {a.x - b.x, a.y - b.y}; }
bool operator<(P a, P b){ return tie(a.x, a.y) < tie(b.x, b.y); }
bool operator==(P a, P b){ return a.x == b.x && a.y == b.y; }
ll cross(P a, P b){ return a.x * b.y - a.y * b.x; }
int orientation(P a, P b, P c){ ll v = cross(b - a, c - b); return (v > 0) - (v < 0); } // -1 horário, 0 colinear, +1 anti

bool cw(P a, P b, P c, bool incl){ int o = orientation(a, b, c); return o < 0 || (incl && o == 0); }
bool ccw(P a, P b, P c, bool incl){ int o = orientation(a, b, c); return o > 0 || (incl && o == 0); }

void convex_hull(vector<P>& a, bool incl = false){ // reescreve a com a envoltória
    sort(a.begin(), a.end());                        // por x, desempate por y
    a.erase(unique(a.begin(), a.end()), a.end());    // pontos repetidos atrapalham
    int n = a.size();
    if (n <= 1) return;
    P p1 = a[0], p2 = a.back();
    vector<P> up, down;                              // cascas superior e inferior
    up.push_back(p1);
    down.push_back(p1);
    for (int i = 1; i < n; i++){
        if (i == n - 1 || cw(p1, a[i], p2, incl)){   // candidato à casca superior
            while (up.size() >= 2 && !cw(up[up.size() - 2], up.back(), a[i], incl)) up.pop_back();
            up.push_back(a[i]);
        }
        if (i == n - 1 || ccw(p1, a[i], p2, incl)){  // candidato à casca inferior
            while (down.size() >= 2 && !ccw(down[down.size() - 2], down.back(), a[i], incl)) down.pop_back();
            down.push_back(a[i]);
        }
    }
    if (incl && (int)up.size() == n){                // todos colineares
        reverse(a.begin(), a.end());
        return;
    }
    a.clear();
    for (P& p : up) a.push_back(p);                                     // P1 até Pn por cima
    for (int i = (int)down.size() - 2; i > 0; i--) a.push_back(down[i]); // volta por baixo
}

double percentualIluminado(const vector<P>& p, P luz){ // p convexo em sentido horário
    int n = p.size();
    double total = 0, iluminado = 0;
    for (int i = 0; i < n; i++){
        P a = p[i], b = p[(i + 1) % n];
        double len = hypot((double)(b.x - a.x), (double)(b.y - a.y));
        total += len;
        if (cross(b - a, luz - a) > 0) iluminado += len; // luz do lado de fora da aresta
    }
    return 100.0 * iluminado / total;
}

int main(){

    ios_base::sync_with_stdio(false);
    cin.tie(0);

    // Convex Hull (CSES): pontos da borda também entram -> incl = true
    int n; cin >> n;
    vector<P> a(n);
    for (auto& p : a) cin >> p.x >> p.y;
    convex_hull(a, true);
    cout << a.size() << endl;
    for (auto& p : a) cout << p.x << " " << p.y << endl;

    return 0;
}
