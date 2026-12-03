/*
 * TrieBinaria (maior XOR)
 * O que resolve: maior XOR de um subarray (Maximum Xor Subarray); maior XOR entre dois elementos;
 *   menor XOR (troque "bit oposto" por "mesmo bit"); consultas com remoção (contador por nó).
 * Ideia: XOR de subarray (l, r] = ps[r] ^ ps[l] (prefixo de XOR, como prefix sum). Então a pergunta
 *   vira: entre os prefixos anteriores, qual dá o maior XOR com o atual? Guarde os prefixos numa
 *   trie de bits (do mais significativo ao menos) e desça GULOSAMENTE tentando sempre o bit oposto
 *   ao de x (0 ^ 1 = 1). Guloso certo: o bit b vale 2^b, mais que todos os de baixo juntos.
 * Complexidade: O(n * B), B = número de bits (30 para valores até 10^9). Memória ~ n * B nós.
 * Cuidados: insira ps[0] = 0 antes (subarrays que começam no índice 0);
 *   consulte ANTES de inserir o prefixo atual. Para valores até 10^18 use B = 60 e long long.
 * Origem: PDF Aula 9 (Strings), seção 3.
 */
#include <bits/stdc++.h>
using namespace std;
#define endl '\n'
#define ll long long

struct TrieBin {
    static const int B = 30;          // 10^9 < 2^30
    vector<array<int, 2>> nx;         // nx[no][bit] = filho (ou -1)
    TrieBin(){ nx.push_back({-1, -1}); } // raiz = nó 0

    void insert(int x){
        int cur = 0;
        for (int b = B - 1; b >= 0; b--){ // do bit mais significativo ao menos
            int bit = (x >> b) & 1;
            if (nx[cur][bit] == -1){
                nx[cur][bit] = (int)nx.size();
                nx.push_back({-1, -1});
            }
            cur = nx[cur][bit];
        }
    }

    // maior valor de (x ^ y) entre os y já inseridos (a trie não pode estar vazia)
    int getMaxXor(int x){
        int cur = 0, res = 0;
        for (int b = B - 1; b >= 0; b--){
            int bit = (x >> b) & 1;
            int quero = bit ^ 1;               // o bit oposto
            if (nx[cur][quero] != -1){
                res |= (1 << b);               // esse bit do resultado vira 1
                cur = nx[cur][quero];
            } else {
                cur = nx[cur][bit];            // não tem jeito: bit do resultado = 0
            }
        }
        return res;
    }
};

int main(){

    ios_base::sync_with_stdio(false);
    cin.tie(0);

    int n; cin >> n;
    TrieBin t;
    int ps = 0, res = 0;
    t.insert(0);                              // ps[0] = 0
    for (int i = 0; i < n; i++){
        int x; cin >> x;
        ps ^= x;                              // ps[i+1]
        res = max(res, t.getMaxXor(ps));
        t.insert(ps);
    }
    cout << res << endl;

    return 0;
}
