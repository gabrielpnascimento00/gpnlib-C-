/*
 * ExponenciacaoMatrizes (recorrências lineares e caminhos de tamanho k)
 * O que resolve: n-ésimo termo de recorrência linear com n até 10^18 (Fibonacci, Throwing Dice);
 *   número de caminhos com EXATAMENTE k arestas entre dois vértices (Graph Paths I).
 * Ideia: a transição estado(x) -> estado(x+1) é "matriz * vetor"; aplicar n vezes = M^n, que a
 *   exponenciação rápida calcula com O(log n) multiplicações (o "1" vira a identidade).
 *   Grafo: (A^k)[i][j] = quantidade de caminhos de i a j com k arestas (A = matriz de adjacência,
 *   arestas repetidas somam).
 * Complexidade: O(T³ log n), T = tamanho da matriz (T = 100 e k = 10^9: 10^6 * 30 = 3*10^7).
 * Como montar a matriz (linha 1 = "F(x+1) = ..."):
 *   F(x) = 2F(x-1) + 3F(x-2)            estado [F(x), F(x-1)]           M = [2,3]/[1,0]
 *   ... + 5F(x-3) + 1 (constante)        [F(x), F(x-1), F(x-2), 1]       [2,3,5,1]/[1,0,0,0]/[0,1,0,0]/[0,0,0,1]
 *   ... + x                              [F(x), F(x-1), x+1, 1]          [2,3,1,0]/[1,0,0,0]/[0,0,1,1]/[0,0,0,1]
 *   ... + x²                             [F(x), F(x-1), (x+1)², x+1, 1]  [2,3,1,0,0]/[1,0,0,0,0]/[0,0,1,2,1]/[0,0,0,1,1]/[0,0,0,0,1]
 *   ... + 2^x                            [F(x), F(x-1), 2^(x+1)]         [2,3,1]/[1,0,0]/[0,0,2]
 *   Fibonacci: M = [1,1]/[1,0], M^n = [[F(n+1), F(n)], [F(n), F(n-1)]].
 *   Dado (Homework_7/D.cpp): f(n) = f(n-1) + ... + f(n-6): 1ª linha toda 1, subdiagonal 1; f(n) = (M^n)[0][0].
 * Cuidados: zere a matriz resultado antes de acumular; % MOD em cada soma; produto não comuta.
 *   Homework_7/B.cpp: se precisa saber se EXISTE caminho (a contagem mod p pode dar 0 mesmo existindo),
 *   carregue junto uma matriz booleana (OR de ANDs) e exponencie as duas.
 * Origem: Homework_7/D.cpp, H.cpp, B.cpp e Aula 7 (seção 8).
 */
#include <bits/stdc++.h>
using namespace std;
#define endl '\n'
#define ll long long

const ll MOD = 1e9 + 7;
typedef vector<vector<ll>> Matriz;

Matriz matMul(const Matriz& a, const Matriz& b){           // O(T³)
    int T = a.size();
    Matriz ans(T, vector<ll>(T, 0));                        // zerada
    for (int i = 0; i < T; i++)
        for (int k = 0; k < T; k++){
            if (a[i][k] == 0) continue;
            for (int j = 0; j < T; j++)
                ans[i][j] = (ans[i][j] + a[i][k] * b[k][j]) % MOD;
        }
    return ans;
}

Matriz matPow(Matriz base, ll p){                           // O(T³ log p)
    int T = base.size();
    Matriz ans(T, vector<ll>(T, 0));
    for (int i = 0; i < T; i++) ans[i][i] = 1;              // identidade
    while (p){
        if (p & 1) ans = matMul(ans, base);
        base = matMul(base, base);
        p >>= 1;
    }
    return ans;
}

// Throwing Dice (Homework_7/D.cpp): maneiras de somar n com dados de 1 a 6
ll dado(ll n){
    Matriz M(6, vector<ll>(6, 0));
    for (int j = 0; j < 6; j++) M[0][j] = 1;                // f(x+1) = f(x) + ... + f(x-5)
    for (int i = 1; i < 6; i++) M[i][i - 1] = 1;            // desloca o estado
    return matPow(M, n)[0][0];                              // estado inicial [1, 0, 0, 0, 0, 0]
}

int main(){

    ios_base::sync_with_stdio(false);
    cin.tie(0);

    // Graph Paths I: n vértices, m arestas direcionadas, caminhos de 1 a n com k arestas
    int n, m; ll k; cin >> n >> m >> k;
    Matriz A(n, vector<ll>(n, 0));
    for (int i = 0; i < m; i++){
        int a, b; cin >> a >> b;
        A[a - 1][b - 1]++;                                  // arestas repetidas somam
    }
    cout << matPow(A, k)[0][n - 1] << endl;

    return 0;
}
