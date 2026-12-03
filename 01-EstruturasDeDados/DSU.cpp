/*
 * DSU (Disjoint Set Union / Union-Find)
 * O que resolve: grupos que só se juntam. "a e b estão no mesmo componente?", tamanho de cada
 *   componente, quantas conexões faltam para ligar tudo, detectar ciclo ao adicionar arestas,
 *   base do Kruskal (04-Grafos/Kruskal.cpp).
 * Ideia: cada grupo é uma árvore; o representante é a raiz. find sobe até a raiz e faz
 *   compressão de caminho (pai[a] = raiz). join liga a raiz do menor grupo na do maior (union by size).
 * Complexidade: praticamente O(1) por operação (O(alfa(n)), inversa de Ackermann).
 * Cuidados: índices de 0 a n (funciona 0 ou 1-indexado). join devolve false se já estavam juntos
 *   (útil para achar arestas inúteis/ciclos). Para guardar o maior componente, atualize um max
 *   dentro do join (ver Homework_4/L.cpp).
 * Onde apareceu (variações):
 *   - Homework_4/L.cpp: tamanho do maior componente (max dentro do join).
 *   - Homework_4/F.cpp: aresta com join == false é inútil (fecha ciclo); depois liga os
 *     representantes (i com find(i) == i) em sequência, reaproveitando as arestas inúteis.
 *   - Homework_4/B.cpp (Mocha and Diana): duas DSUs; para cada par (i, j), adiciona a aresta
 *     se i e j estão separados nas DUAS florestas. O(n² · alfa).
 *   - Homework_4/J.cpp e D.cpp: dentro do Kruskal (04-Grafos/Kruskal.cpp).
 * Origem: Homework_4/Estudos/DSU.cpp (código original, só comentado).
 */
#include <bits/stdc++.h>
using namespace std;
#define endl '\n'
#define ll long long

//Resolve: tamanho de componentes conexos, conexoes faltantes para tudo ficar conectado, separar em grupos de componentes diferentes

struct DSU{
    vector<int> pai, tamanho;

    DSU(int n) : pai(n + 1), tamanho(n + 1, 1){
        for (int i = 0; i <= n; i++){
            pai[i] = i; //Inicializa todos os pais como os proprios vertices
        }
    }

    int find(int a){ //Procura o pai do elemento a
        if (pai[a] == a){return a;}
        return pai[a] = find(pai[a]); //Compressao de caminho: liga direto na raiz
    }

    bool join(int a, int b){ //Junta o menor no maior (bota o pai do menor como o pai do maior)
        a = find(a);
        b = find(b);

        if (a == b) {return false;} //Ja estao no mesmo grupo
        if (tamanho[a] < tamanho[b]){ //Trata valores pra a ser sempre o maior
            swap(a, b);
        }
        pai[b] = a;
        tamanho[a] += tamanho[b];
        return true; 
    }
};

int main(){
    
    ios_base::sync_with_stdio(false);
    cin.tie(0);

    // Exemplo (Road Construction / Building Roads): n cidades, m estradas.
    // Imprime quantos componentes existem e o tamanho do maior.
    int n, m; cin >> n >> m;
    DSU dsu(n);
    int componentes = n, maior = 1;
    for (int i = 0; i < m; i++){
        int a, b; cin >> a >> b;
        if (dsu.join(a, b)){
            componentes--;
            maior = max(maior, dsu.tamanho[dsu.find(a)]);
        }
    }
    cout << componentes << " " << maior << endl;
    // Para ligar tudo faltam (componentes - 1) arestas: ligue o representante
    // de cada componente (i com find(i) == i) ao do próximo.

    return 0;
}
