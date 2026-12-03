/*
 * RetasESegmentos (ponto em segmento, distâncias, interseção)
 * O que resolve: ponto está sobre um segmento/reta; distância de ponto a reta e a segmento;
 *   dois segmentos se tocam? (Line Segment Intersection, incluindo pontas e colineares sobrepostos).
 * Ideias:
 *   - Reta pelos pontos a e b (a != b); segmento = mesmos pontos com limites.
 *   - p na reta ab: cross(b-a, p-a) == 0. No segmento: além disso dot(p-a, p-b) <= 0 (p entre a e b).
 *   - Distância à reta = |cross(b-a, p-a)| / |b-a| (área do paralelogramo / base).
 *   - Distância ao segmento: se dot(p-a, b-a) <= 0 o mais perto é a; se dot(p-b, a-b) <= 0 é b;
 *     senão a projeção cai dentro e vale a distância à reta.
 *   - Interseção: cruzamento próprio se c e d estão em lados opostos de ab E a e b em lados opostos
 *     de cd (produtos de sinais negativos); senão só se toca se algum extremo está sobre o outro
 *     segmento (onSeg) — cobre pontas encostando e colineares sobrepostos.
 * Complexidade: O(1).
 * Cuidados: tudo em long long até a divisão final. Para só comparar distâncias, compare
 *   cross² / |b-a|² (ou multiplique cruzado), sem sqrt. Segmento degenerado (a == b): trate à parte.
 * Origem: PDF Aula 10 (Geometria), seção 6.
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

bool onSeg(P a, P b, P c){ // c está no segmento ab?
    return cross(b - a, c - a) == 0 && dot(c - a, c - b) <= 0;
}

double len(P v){ return sqrt((double)dot(v, v)); }

double distReta(P a, P b, P p){ // distância de p à reta ab (a != b)
    return fabs((double)cross(b - a, p - a)) / len(b - a);
}

double distSeg(P a, P b, P p){  // distância de p ao segmento ab
    if (dot(b - a, b - a) == 0) return len(p - a);  // segmento degenerado (a == b)
    if (dot(p - a, b - a) <= 0) return len(p - a);  // projeção cai antes de a
    if (dot(p - b, a - b) <= 0) return len(p - b);  // projeção cai depois de b
    return distReta(a, b, p);                       // projeção cai dentro do segmento
}

bool inter(P a, P b, P c, P d){ // segmentos ab e cd se tocam?
    int o1 = sgn(cross(b - a, c - a)), o2 = sgn(cross(b - a, d - a)); // c e d de lados opostos de ab?
    int o3 = sgn(cross(d - c, a - c)), o4 = sgn(cross(d - c, b - c)); // a e b de lados opostos de cd?
    if (o1 * o2 < 0 && o3 * o4 < 0) return true;                      // cruzamento próprio
    return (o1 == 0 && onSeg(a, b, c)) || (o2 == 0 && onSeg(a, b, d)) // uma ponta encosta no outro
        || (o3 == 0 && onSeg(c, d, a)) || (o4 == 0 && onSeg(c, d, b));
}

int main(){

    ios_base::sync_with_stdio(false);
    cin.tie(0);

    // Line Segment Intersection (CSES)
    int t; cin >> t;
    while (t--){
        P a, b, c, d;
        cin >> a.x >> a.y >> b.x >> b.y >> c.x >> c.y >> d.x >> d.y;
        cout << (inter(a, b, c, d) ? "YES" : "NO") << endl;
    }
    // distância: printf("%.6f\n", distSeg(a, b, p));

    return 0;
}
