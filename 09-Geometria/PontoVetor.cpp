/*
 * PontoVetor (pontos, vetores, dot, cross e orientação) — base de toda a geometria
 * Conceitos:
 *   - Vetor AB = B - A (no código, vetor e ponto são a mesma struct).
 *   - Norma |u| = sqrt(x² + y²); distância = norma da diferença. Para COMPARAR distâncias use o
 *     quadrado (norm2), sem sqrt e sem erro de ponto flutuante.
 *   - dot(u, v) = ux*vx + uy*vy = |u||v|cos(θ): 0 -> perpendiculares; > 0 agudo; < 0 obtuso.
 *   - cross(u, v) = ux*vy - uy*vx: |cross| = área do paralelogramo (2 x área do triângulo).
 *     Sinal: > 0 v está à ESQUERDA (anti-horário) de u; < 0 à direita (horário); 0 colineares.
 *     cross(u, v) = -cross(v, u).
 *   - orientation(a, b, c) = sinal de cross(b - a, c - a) (= cross(b - a, c - b)):
 *     +1 a->b->c vira à esquerda, -1 à direita, 0 colinear.
 * O que resolve: lado de um ponto em relação a uma reta (Point Location Test), áreas, ângulos,
 *   e é a peça de envoltória convexa, ponto em polígono e interseção de segmentos.
 * Cuidados: coordenadas inteiras -> long long (|coord| <= 10^9 -> cross até 2*10^18, ainda cabe).
 *   Evite double no cross. Faça só as operações que o problema precisa (struct mínima).
 * Origem: PDF Aula 10 (Geometria), seção 0.
 */
#include <bits/stdc++.h>
using namespace std;
#define endl '\n'
#define ll long long

// ---------- Versão mínima (usada nos outros arquivos desta pasta) ----------
struct P { ll x, y; };
P operator-(P a, P b){ return {a.x - b.x, a.y - b.y}; }
P operator+(P a, P b){ return {a.x + b.x, a.y + b.y}; }
ll cross(P a, P b){ return a.x * b.y - a.y * b.x; }   // produto vetorial 2D
ll dot(P a, P b){ return a.x * b.x + a.y * b.y; }     // produto escalar
int sgn(ll v){ return (v > 0) - (v < 0); }
// orientação de a -> b -> c: +1 anti-horário, -1 horário, 0 colinear
int orientation(P a, P b, P c){ return sgn(cross(b - a, c - b)); }

// ---------- Versão completa com template (int, long long ou double) ----------
template<typename T>
struct Point {
    T x, y;
    Point(T x = 0, T y = 0) : x(x), y(y) {}
    Point operator+(const Point& o) const { return Point(x + o.x, y + o.y); }
    Point operator-(const Point& o) const { return Point(x - o.x, y - o.y); }
    Point operator*(T k) const { return Point(k * x, k * y); }
    T dot(const Point& o) const { return x * o.x + y * o.y; }
    T cross(const Point& o) const { return x * o.y - y * o.x; }
    T norm2() const { return x * x + y * y; }                    // norma ao quadrado (sem sqrt)
    double len() const { return hypot((double)x, (double)y); }   // norma
    bool operator<(const Point& o) const { return tie(x, y) < tie(o.x, o.y); } // ordena por x, depois y
    bool operator==(const Point& o) const { return tie(x, y) == tie(o.x, o.y); }
};
template<typename T>
ostream& operator<<(ostream& os, const Point<T>& p){ return os << "(" << p.x << "," << p.y << ")"; }

int main(){

    ios_base::sync_with_stdio(false);
    cin.tie(0);

    // Point Location Test (CSES): p3 está à esquerda, à direita ou sobre a reta p1 -> p2?
    int t; cin >> t;
    while (t--){
        P a, b, c;
        cin >> a.x >> a.y >> b.x >> b.y >> c.x >> c.y;
        ll v = cross(b - a, c - a);           // c em relação à reta a -> b
        if (v > 0) cout << "LEFT" << endl;
        else if (v < 0) cout << "RIGHT" << endl;
        else cout << "TOUCH" << endl;
    }

    return 0;
}
