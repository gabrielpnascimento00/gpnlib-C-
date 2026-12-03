/*
 * Permutacoes (next_permutation)
 * O que resolve: gerar todas as permutações distintas (em ordem lexicográfica) de uma string
 *   ou vetor; força bruta em "melhor ordem" quando n <= 10 (10! = 3,6 * 10^6).
 * Ideia: ordena e chama next_permutation até devolver false. Ele já pula repetições
 *   (permutações iguais aparecem uma vez só).
 * Quantidade de permutações com repetição: n! / (c1! * c2! * ... ), ci = frequência de cada letra.
 * Complexidade: O(n! * n).
 * Cuidados: ORDENE antes (senão começa do meio e perde permutações).
 *   Para TSP pequeno, fixe o primeiro elemento e permute o resto ((n-1)! rotas).
 *   Com n > 10 pense em DP com bitmask (06-Bitmask/TSPBitmask.cpp).
 * Origem: Homework_2/N.cpp (Creating Strings).
 */
#include <bits/stdc++.h>
using namespace std;
#define endl '\n'
#define ll long long

int main(){

    ios_base::sync_with_stdio(false);
    cin.tie(0);

    string s; cin >> s;
    sort(s.begin(), s.end());          // começa da menor permutação
    vector<string> perm;
    do {
        perm.push_back(s);
    } while (next_permutation(s.begin(), s.end()));

    cout << perm.size() << endl;
    for (const auto& a : perm) cout << a << endl;

    // Contagem pela fórmula (sem gerar): n! / prod(freq!)
    //   ll ans = fat[n]; for (cada letra) ans /= fat[freq[letra]];

    return 0;
}
