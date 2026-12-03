/*
 * STLDicas: usos da STL que apareceram nas questões
 * 1) set + lower_bound/upper_bound + erase de um intervalo inteiro (Homework_1/F.cpp, lasers):
 *    apaga todos os valores em [x1, x2] em O(k log n), onde k = quantos saem.
 * 2) Contar quantos valores de um vetor ORDENADO são <= x ou < x (Homework_2/E.cpp):
 *    upper_bound(...) - begin() = qtde <= x ; lower_bound(...) - begin() = qtde < x.
 * 3) sort com comparador próprio (Homework_1/N.cpp): menor concatenação lexicográfica
 *    ordena por a + b < b + a.
 * 4) priority_queue de mínimo: priority_queue<T, vector<T>, greater<T>>.
 * 5) map de frequência / two sum com map (Homework_2/L.cpp).
 * 6) next_permutation (ver 03-ForcaBruta/Permutacoes.cpp).
 * Complexidades: set/map/multiset O(log n) por operação; sort O(n log n).
 */
#include <bits/stdc++.h>
using namespace std;
#define endl '\n'
#define ll long long
#define all(x) x.begin(), x.end()

// (1) remove do set todos os valores em [l, r]; devolve se removeu algum
bool apagaIntervalo(set<int>& s, int l, int r){
    auto x = s.lower_bound(l), y = s.upper_bound(r);
    if (x == y) return false; // nenhum valor no intervalo
    s.erase(x, y);            // erase(it1, it2) apaga [it1, it2)
    return true;
}

// (2) quantos elementos do vetor ordenado v estão em [l, r]
int contaNoIntervalo(const vector<ll>& v, ll l, ll r){
    return upper_bound(all(v), r) - lower_bound(all(v), l);
}

// (3) comparador: qual concatenação é lexicograficamente menor
bool check_lexismallest(const string& a, const string& b){
    return (a + b) < (b + a);
}

// (5) two sum: índices (1-indexados) de dois elementos com soma k, ou {-1,-1}
pair<int,int> twoSum(const vector<ll>& a, ll k){
    map<ll, int> visto; // valor -> índice
    for (int i = 0; i < (int)a.size(); i++){
        auto it = visto.find(k - a[i]);
        if (it != visto.end()) return {it->second + 1, i + 1};
        visto[a[i]] = i;
    }
    return {-1, -1};
}

int main(){

    ios_base::sync_with_stdio(false);
    cin.tie(0);

    // Exemplo do (3): lê n strings e imprime a menor concatenação
    int n; cin >> n;
    vector<string> arr(n);
    for (auto& s : arr) cin >> s;
    sort(all(arr), check_lexismallest);
    string ans;
    for (auto& s : arr) ans += s;
    cout << ans << endl;

    // (4) heap de mínimo:
    priority_queue<ll, vector<ll>, greater<ll>> pq;
    pq.push(5); pq.push(1); // pq.top() == 1

    // multiset: erase(valor) apaga TODAS as cópias; erase(ms.find(valor)) apaga uma só.
    // set/map: *s.begin() menor, *s.rbegin() maior, prev(s.end()) iterador do maior.

    return 0;
}
