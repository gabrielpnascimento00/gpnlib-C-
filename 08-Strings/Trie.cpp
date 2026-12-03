/*
 * Trie (árvore de prefixos)
 * O que resolve: dicionário de palavras com buscas por prefixo: "a palavra está no dicionário?",
 *   "quantas palavras começam com p?", autocompletar, listar em ordem lexicográfica, DP sobre
 *   palavras de um dicionário (Word Combinations: desce na trie a partir de cada posição).
 * Ideia: cada nó é um prefixo; filho[no][c] leva ao prefixo + c. Palavras que começam igual dividem
 *   o caminho. Inserir: desce criando os nós que faltam e marca o último como terminal.
 *   Buscar palavra: o caminho existe E o nó final é terminal. Buscar prefixo: basta o caminho existir.
 *   passam[no] = quantas palavras passam pelo nó (conta prefixos em O(|p|)).
 * Complexidade: O(|s|) por operação (não depende de quantas palavras existem).
 *   Memória: nós * 26 ints (~104 bytes por nó): soma dos tamanhos 10^6 -> ~100 MB. Confira o limite!
 *   Alfabeto grande/desconhecido: map<char, int> por nó (O(log) por passo, só os filhos que existem).
 * Cuidados: em insere, guarde novoNo() numa variável ANTES de atribuir (o vector pode realocar).
 *   Remover: decremente passam no caminho (e trate terminal como contador se houver repetidas).
 * Origem: PDF Aula 9 (Strings), seção 2.
 */
#include <bits/stdc++.h>
using namespace std;
#define endl '\n'
#define ll long long

struct Trie {
    vector<array<int, 26>> filho;   // filho[no][c] = índice do filho (ou -1)
    vector<int> passam;             // quantas palavras passam por este nó
    vector<bool> terminal;          // este nó é fim de palavra?

    Trie(){ novoNo(); }             // o nó 0 é a raiz

    int novoNo(){
        array<int, 26> a;
        a.fill(-1);
        filho.push_back(a);
        passam.push_back(0);
        terminal.push_back(false);
        return (int)filho.size() - 1;
    }

    void insere(const string& s){
        int cur = 0;
        for (char ch : s){
            int c = ch - 'a';
            if (filho[cur][c] == -1){
                int novo = novoNo();    // cria o nó quando necessário
                filho[cur][c] = novo;
            }
            cur = filho[cur][c];
            passam[cur]++;
        }
        terminal[cur] = true;           // marca o fim da palavra
    }

    // nó onde a string termina, ou -1 se o caminho não existe
    int busca(const string& s){
        int cur = 0;
        for (char ch : s){
            int c = ch - 'a';
            if (filho[cur][c] == -1) return -1;
            cur = filho[cur][c];
        }
        return cur;
    }

    bool contem(const string& s){ int no = busca(s); return no != -1 && terminal[no]; } // palavra
    int contaPrefixo(const string& s){ int no = busca(s); return no == -1 ? 0 : passam[no]; }
};

int main(){

    ios_base::sync_with_stdio(false);
    cin.tie(0);

    // n palavras e q consultas: quantas palavras começam com p
    int n, q; cin >> n >> q;
    Trie t;
    for (int i = 0; i < n; i++){ string w; cin >> w; t.insere(w); }
    while (q--){
        string p; cin >> p;
        cout << t.contaPrefixo(p) << endl;
    }

    return 0;
}
