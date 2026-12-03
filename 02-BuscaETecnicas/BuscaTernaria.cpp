/*
 * BuscaTernaria
 * O que resolve: mínimo (ou máximo) de uma função UNIMODAL: só desce até um ponto e depois só sobe.
 *   Ex.: menor distância entre dois objetos em movimento retilíneo, instante em que um ponto
 *   móvel encosta numa reta, parâmetro que otimiza uma área.
 * Ideia (reais): compara f(m1) e f(m2) em 1/3 e 2/3 do intervalo. Se f(m1) < f(m2), o mínimo
 *   não está depois de m2 (hi = m2); senão não está antes de m1 (lo = m1).
 *   Ideia (inteiros): compara f(m) com f(m+1): se subiu, já passei do fundo (busca binária na inclinação).
 * Complexidade: O(log) avaliações de f (100 iterações bastam para double).
 * Cuidados: a função precisa ser ESTRITAMENTE unimodal (patamares enganam). Use número fixo de
 *   iterações em vez de while(hi - lo > eps). Para máximo, inverta a comparação.
 *   Minimize a distância AO QUADRADO (sem sqrt) e tire a raiz só no final.
 * Origem: PDF Aula 10 (Geometria), seção 5. Exemplo: menor distância entre dois drones.
 */
#include <bits/stdc++.h>
using namespace std;
#define endl '\n'
#define ll long long

struct Drone { double x, y, vx, vy; };
Drone A, B;

// distância ao quadrado entre os drones no instante t
double f(double t){
    double dx = (A.x + A.vx * t) - (B.x + B.vx * t);
    double dy = (A.y + A.vy * t) - (B.y + B.vy * t);
    return dx * dx + dy * dy;
}

// mínimo de f em [lo, hi] (reais)
double ternariaReal(double lo, double hi){
    for (int it = 0; it < 100; it++){
        double m1 = lo + (hi - lo) / 3;
        double m2 = hi - (hi - lo) / 3;
        if (f(m1) < f(m2)) hi = m2; // o mínimo não está depois de m2
        else lo = m1;               // o mínimo não está antes de m1
    }
    return lo;
}

// mínimo de g em [lo, hi] (inteiros), g desce e depois sobe
ll ternariaInteira(ll lo, ll hi, function<ll(ll)> g){
    while (lo < hi){
        ll m = lo + (hi - lo) / 2;
        if (g(m) <= g(m + 1)) hi = m; // já estou no fundo ou depois dele
        else lo = m + 1;
    }
    return lo; // posição do mínimo
}

int main(){

    ios_base::sync_with_stdio(false);
    cin.tie(0);

    // Entrada: x y vx vy do drone A e, na linha seguinte, do drone B. Saída: menor distância (t >= 0)
    cin >> A.x >> A.y >> A.vx >> A.vy;
    cin >> B.x >> B.y >> B.vx >> B.vy;
    double t = ternariaReal(0, 1e4);
    cout << fixed << setprecision(6) << sqrt(f(t)) << endl;

    return 0;
}
