/*
 * Kruskal (Árvore Geradora Mínima, MST)
 * O que resolve: ligar todos os vértices com o menor custo total de arestas (Road Reparation);
 *   máxima (ordene decrescente); floresta mínima; "essa aresta pode estar numa MST?".
 * Ideia: ordena as arestas por peso e vai pegando da mais barata para a mais cara, pulando as que
 *   fecham ciclo (DSU.join devolve false). Para quando tiver n - 1 arestas.
 * Complexidade: O(m log m).
 * Cuidados: se no fim escolhidas.size() != n - 1, o grafo é desconexo (IMPOSSIBLE).
 *   Custo total em long long.
 * Variação (Homework_4/D.cpp): a aresta (a, b, w) está em ALGUMA MST <=> a e b NÃO estão conectados
 *   usando só arestas de peso < w. Processe as arestas por peso; para o grupo de peso w, teste
 *   todas antes de juntar qualquer uma do grupo. (Rodar Kruskal inteiro por consulta é lento.)
 * Origem: Homework_4/Estudos/kruskall.cpp (código original, só comentado) e Homework_4/J.cpp.
 */
#include <bits/stdc++.h>
using namespace std;
#define endl '\n'
#define ll long long

//Resolve: conexao geral com menor peso total

struct DSU{
    vector<int> pai, tamanho;

    DSU(int n) : pai(n + 1), tamanho(n + 1, 1){
        for (int i = 0; i <= n; i++){
            pai[i] = i; //Inicializa todos os pais como os proprios vertices
        }
    }

    int find(int a){ //Procura o pai do elemento a
        if (pai[a] == a){return a;}
        return pai[a] = find(pai[a]);
    }

    bool join(int a, int b){ //Junta o menor no maior (bota o pai do menor como o pai do maior)
        a = find(a);
        b = find(b);

        if (a == b) {return false;}
        if (tamanho[a] < tamanho[b]){ //Trata valores pra a ser sempre o maior
            swap(a, b);
        }
        pai[b] = a;
        tamanho[a] += tamanho[b];
        return true; 
    }
};

struct Aresta{
    int a, b;
    ll peso;
};

bool sort_peso(const Aresta& x, const Aresta& y){
    return x.peso < y.peso; //Troque para > se quiser a arvore MAXIMA
}

ll kruskall(int tamanho, vector<Aresta> arestas, vector<Aresta>& escolhidas){
    sort(arestas.begin(), arestas.end(), sort_peso);

    DSU dsu(tamanho);

    ll custo = 0;

    for (const Aresta& ar : arestas){
        if (dsu.join(ar.a, ar.b)){ //So entra se nao fechar ciclo
            escolhidas.push_back(ar);
            custo += ar.peso;
        }

        if ((int)escolhidas.size() == tamanho - 1){break;} //Conseguimos uma arvore (tudo conectado)
    }
    return custo;
}

int main(){

    ios_base::sync_with_stdio(false);
    cin.tie(0);

    // Road Reparation: n cidades, m estradas (a, b, custo)
    int n, m; cin >> n >> m;
    vector<Aresta> arestas;
    for (int i = 0; i < m; i++){
        int a, b; ll peso; cin >> a >> b >> peso;
        arestas.push_back({a, b, peso});
    }
    vector<Aresta> escolhidas;
    ll ans = kruskall(n, arestas, escolhidas);
    if ((int)escolhidas.size() != n - 1) cout << "IMPOSSIBLE" << endl;
    else cout << ans << endl;

    return 0;
}
