/*
 * BuscaBinaria (busca binária na resposta)
 * O que resolve: "qual o menor/maior X tal que dá para fazer?" quando a resposta é monótona:
 *   se X funciona, todo valor maior também funciona (ou todo menor, no caso de máximo).
 *   Ex.: menor tempo para as máquinas produzirem t produtos; maior distância mínima entre vacas.
 * Ideia: testa o meio do intervalo [lo, hi] com uma função ok(x) e descarta a metade errada.
 *   Padrão "F F F V V V": achar o primeiro V. Padrão "V V V F F F": achar o último V.
 * Complexidade: O(log(intervalo) * custo de ok).
 * Cuidados: lo/hi em long long; mid = lo + (hi - lo) / 2; dentro de ok pare a soma cedo
 *   (break quando já bateu a meta) para não estourar long long; hi tem que ser uma resposta
 *   que com certeza funciona.
 * Onde apareceu:
 *   - Homework_2/A.cpp (Factory Machines): menor tempo, ok(t) = soma(t / k_i) >= produtos.
 *   - Homework_2/I.cpp (Aggressive Cows): maior distância, ok(d) = cabe colocar c vacas
 *     andando gulosamente pelos estábulos ordenados.
 *   - Contest_3/C.cpp: achar o primeiro/último n com n(n+1)/2 >= valor (busca sobre fórmula).
 *   - Contest_5/D.cpp: menor número cujo "mid - mid/x" atinge y.
 * Ver também: lower_bound/upper_bound em 01-EstruturasDeDados/STLDicas.cpp.
 */
#include <bits/stdc++.h>
using namespace std;
#define endl '\n'
#define ll long long

// ---------- Padrão 1: MENOR x com ok(x) verdadeiro (F F F V V V) ----------
vector<ll> k_maq; ll produtos;
bool okTempo(ll t){ // em t segundos dá para produzir 'produtos'?
    ll feitos = 0;
    for (ll k : k_maq){
        feitos += t / k;
        if (feitos >= produtos) return true; // para cedo: evita overflow
    }
    return false;
}
ll menorTempo(){
    ll lo = 1, hi = *min_element(k_maq.begin(), k_maq.end()) * produtos, ans = hi;
    while (lo <= hi){
        ll mid = lo + (hi - lo) / 2;
        if (okTempo(mid)){ ans = mid; hi = mid - 1; } // funciona: tenta menor
        else lo = mid + 1;
    }
    return ans;
}

// ---------- Padrão 2: MAIOR x com ok(x) verdadeiro (V V V F F F) ----------
bool TesteVacas(const vector<ll>& estab, int vacas, ll distancia_teste){
    int vacas_posic = 1;
    ll ultima_posic = estab[0];
    for (int i = 1; i < (int)estab.size(); i++){
        if (estab[i] - ultima_posic >= distancia_teste){ // guloso: coloca o mais cedo possível
            vacas_posic++;
            ultima_posic = estab[i];
            if (vacas_posic >= vacas) return true;
        }
    }
    return false;
}
ll maiorDistancia(vector<ll> estab, int vacas){
    sort(estab.begin(), estab.end());
    ll lo = 1, hi = estab.back() - estab[0], ans = 0;
    while (lo <= hi){
        ll mid = lo + (hi - lo) / 2;
        if (TesteVacas(estab, vacas, mid)){ ans = mid; lo = mid + 1; } // funciona: tenta maior
        else hi = mid - 1;
    }
    return ans;
}

// ---------- Busca binária em reais: número fixo de iterações ----------
// double lo = 0, hi = 1e9; for (int it = 0; it < 100; it++){ double m = (lo+hi)/2; if (ok(m)) hi = m; else lo = m; }

int main(){

    ios_base::sync_with_stdio(false);
    cin.tie(0);

    // Exemplo: Factory Machines (n máquinas, t produtos, tempo de cada máquina)
    int n; cin >> n >> produtos;
    k_maq.resize(n);
    for (auto& x : k_maq) cin >> x;
    cout << menorTempo() << endl;

    return 0;
}
