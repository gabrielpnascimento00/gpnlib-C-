/*
 * OperacoesDeBits (manipulação de bits)
 * Cola rápida:
 *   ler o bit i ............ (x >> i) & 1            ligar ........... x |= 1LL << i
 *   desligar ............... x &= ~(1LL << i)        inverter ........ x ^= 1LL << i
 *   menor bit ligado (valor) x & -x                  índice dele ..... __builtin_ctzll(x)  (x != 0!)
 *   apagar menor bit ....... x &= x - 1              contar bits ..... __builtin_popcountll(x)
 *   potência de 2? ......... x > 0 && !(x & (x - 1)) conjunto cheio .. (1LL << n) - 1
 *   índice do maior bit .... 63 - __builtin_clzll(x)
 * Ideias que apareceram:
 *   - Homework_5/F.cpp: testar se (n + 2) é potência de 2.
 *   - Homework_6/D.cpp: maximizar o AND do vetor podendo ligar k bits: guloso do bit mais alto
 *     para o mais baixo; liga o bit b em todos se couber (custo = quantos têm o bit b desligado).
 *     Funciona porque o bit b vale mais que todos os de baixo juntos.
 *   - Homework_6/J.cpp: soma de (a_i XOR a_j) para todo j separando por bit: no bit b, a_i
 *     contribui (quantos têm o bit oposto) * 2^b. O(n * 30) em vez de O(n²).
 *   - Homework_6/N.cpp: OR de todos os elementos = conjunto de bits que aparece em algum.
 *   - Menor quantidade de potências de 2 que somam n = popcount(n).
 *   - XOR: a ^ a = 0 e a ^ 0 = a (paridade, "quem aparece um número ímpar de vezes").
 * Cuidados: 1 << i com i >= 31 estoura: use 1LL. Escreva mask & (1 << i) COM parênteses.
 *   O resultado de & não é 0/1 (é 1 << i): compare com != 0. __builtin_ctz(0) é indefinido.
 */
#include <bits/stdc++.h>
using namespace std;
#define endl '\n'
#define ll long long

bool ehPotenciaDe2(ll x){ return x > 0 && !(x & (x - 1)); }

// Homework_6/D.cpp: maior AND possível ligando no máximo k bits
ll maiorAndComKOps(const vector<ll>& nums, ll k){
    ll ans = 0;
    for (int bit = 30; bit >= 0; bit--){
        ll contagem_0 = 0;
        for (ll x : nums) if (((x >> bit) & 1) == 0) contagem_0++;
        if (k >= contagem_0){ ans |= (1LL << bit); k -= contagem_0; }
    }
    return ans;
}

// Homework_6/J.cpp: para cada i, soma de (a_i ^ a_j) para todo j; devolve o maior
ll maiorSomaXor(const vector<ll>& nums){
    vector<ll> qte_1(31, 0);
    for (ll x : nums) for (int b = 0; b <= 30; b++) if ((x >> b) & 1) qte_1[b]++;
    ll n = nums.size(), ans = 0;
    for (ll x : nums){
        ll tent = 0;
        for (int b = 0; b <= 30; b++){
            ll opostos = ((x >> b) & 1) ? n - qte_1[b] : qte_1[b];
            tent += opostos * (1LL << b);
        }
        ans = max(ans, tent);
    }
    return ans;
}

// Percorrer só os bits ligados de x
void bitsLigados(ll x){
    for (ll m = x; m; m &= m - 1){
        int i = __builtin_ctzll(m); // bit i está ligado em x
        cout << i << " ";
    }
    cout << endl;
}

// Escrever n na base b (dígitos do menos para o mais significativo, depois inverte)
string paraBase(ll n, int b){
    if (n == 0) return "0";
    string s;
    while (n > 0){ s += char('0' + n % b); n /= b; }
    reverse(s.begin(), s.end());
    return s;
}

int main(){

    ios_base::sync_with_stdio(false);
    cin.tie(0);

    ll x; cin >> x;
    cout << "popcount: " << __builtin_popcountll(x) << endl;
    cout << "potencia de 2? " << (ehPotenciaDe2(x) ? "sim" : "nao") << endl;
    cout << "binario: " << paraBase(x, 2) << endl;
    cout << "bits ligados: "; bitsLigados(x);

    return 0;
}
