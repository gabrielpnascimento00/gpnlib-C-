/*
 * Crivo (Crivo de Eratóstenes e crivos especiais)
 * O que resolve: todos os primos até N (N <= ~10^7); contar primos em intervalos (crivo + prefix
 *   sum); quantidade/soma de divisores de TODOS os números até N (Counting Divisors); menor fator
 *   primo (spf) para fatorar muitos números em O(log x).
 * Ideia: para cada primo i ainda não riscado, risca os múltiplos a partir de i*i (os menores já
 *   foram riscados por primos menores); o laço externo só precisa ir até √N.
 *   Crivo especial: para todo i, visita os múltiplos j de i e soma 1 em divs[j] (i divide j).
 * Complexidade: Eratóstenes O(N log log N); crivo especial O(N log N) (série harmônica);
 *   depois O(1) por consulta.
 * Cuidados: vetores grandes GLOBAIS; 1LL * i * i para N >= ~5*10^4 ao quadrado; o crivo só serve
 *   se dá para alocar N (para n = 10^12 isolado, use divisão até √n ou Miller-Rabin).
 *   A versão do repositório (Homework_7/Q.cpp, Contest_8/B.cpp) começava o j em i, o que também
 *   funciona (o primo é guardado antes de ser riscado), só faz trabalho a mais.
 * Onde apareceu:
 *   - Homework_7/O.cpp (Counting Divisors): crivo especial (este main).
 *   - Homework_7/Q.cpp: lista de primos para testar candidatos por divisão até √n.
 *   - Contest_8/B.cpp: imprimir produtos de primos consecutivos primos[i] * primos[i+1].
 */
#include <bits/stdc++.h>
using namespace std;
#define endl '\n'
#define ll long long

const int LIM = 1e6 + 5;
bool ehPrimo[LIM];
vector<int> primos;
int divs[LIM];   // divs[x] = quantidade de divisores de x
int spf[LIM];    // spf[x] = menor fator primo de x

void crivo(){
    fill(ehPrimo, ehPrimo + LIM, true);
    ehPrimo[0] = ehPrimo[1] = false;
    for (int i = 2; 1LL * i * i < LIM; i++)
        if (ehPrimo[i])
            for (int j = i * i; j < LIM; j += i) ehPrimo[j] = false;
    for (int i = 2; i < LIM; i++) if (ehPrimo[i]) primos.push_back(i);
}

void crivoDivisores(){
    for (int i = 1; i < LIM; i++)
        for (int j = i; j < LIM; j += i) divs[j]++; // i é divisor de j (some i para soma dos divisores)
}

void crivoSpf(){
    for (int i = 2; i < LIM; i++)
        if (spf[i] == 0)                              // i é primo
            for (int j = i; j < LIM; j += i)
                if (spf[j] == 0) spf[j] = i;
}
// fatorar x <= LIM: while (x > 1) { int p = spf[x]; x /= p; /* p é fator */ }

// Primos em [l, r]: prefixo cnt[i] = cnt[i-1] + ehPrimo[i]; resposta cnt[r] - cnt[l-1].

int main(){

    ios_base::sync_with_stdio(false);
    cin.tie(0);

    crivoDivisores();
    int t; cin >> t;
    while (t--){
        int x; cin >> x;
        cout << divs[x] << endl;
    }

    return 0;
}
