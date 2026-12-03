/*
 * ReordenarPalindromo (contagem de frequências)
 * O que resolve: dá para reordenar as letras e formar um palíndromo? E qual (Palindrome Reorder)?
 * Ideia: num palíndromo, toda letra aparece um número PAR de vezes, exceto no máximo uma
 *   (a do meio, quando o tamanho é ímpar). Monta: metade de cada letra + a letra ímpar + espelho.
 * Complexidade: O(n + alfabeto).
 * Onde apareceu: Contest_4/G.cpp (só verificar: yes/no) e Contest_7/D.cpp (construir).
 * Ver também: palíndromos em substrings com hash (StringHashing.cpp).
 */
#include <bits/stdc++.h>
using namespace std;
#define endl '\n'
#define ll long long

int main(){

    ios_base::sync_with_stdio(false);
    cin.tie(0);

    string s; cin >> s;
    map<char, int> letras;
    for (char c : s) letras[c]++;

    int impares = 0;
    char letra_impar = 0;
    for (auto [letra, qte] : letras)
        if (qte % 2 != 0){ impares++; letra_impar = letra; }
    if (impares > 1){ cout << "NO SOLUTION" << endl; return 0; }

    string metade;
    for (auto [letra, qte] : letras) metade += string(qte / 2, letra);
    string meio = impares ? string(1, letra_impar) : "";
    string volta = metade;
    reverse(volta.begin(), volta.end());
    cout << metade + meio + volta << endl;

    return 0;
}
