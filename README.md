# gpnlib (C++)

Biblioteca (notebook) de programação competitiva em C++, montada a partir das questões resolvidas no repositório [Maratona-CIn-2027](https://github.com/gabrielpnascimento00/Maratona-CIn-2027) e dos materiais das Aulas 9 (Strings) e 10 (Geometria) da Seletiva.

## Como está organizado

- Um arquivo por algoritmo, com nome `NomeCadaLetraMaiuscula.cpp`, separado em pastas por tema.
- Todo arquivo segue o molde de `00-Template/Template.cpp` e compila sozinho (`g++ -std=c++17 -O2 Arquivo.cpp`). O `main` de cada um resolve um problema clássico (quase sempre do CSES ou do AtCoder DP), para servir de exemplo de uso.
- O comentário do topo de cada arquivo diz: o que resolve, a ideia, a complexidade, os cuidados e **onde o algoritmo apareceu** nas questões (Homework_X/Y.cpp, Contest_X/Y.cpp).
- Quando o mesmo algoritmo apareceu em várias questões, ele fica num arquivo só, e as outras questões aparecem como variações comentadas (ou funções extras) dentro dele.
- Os arquivos que já existiam prontos (pastas `Estudos`, `1_Uteis.cpp`, `1_Miller-Rabin.cpp`) foram mantidos e só comentados. Quando havia um bug, ele foi corrigido e o comentário avisa com **CORRIGIDO**.

## Índice

### 00-Template
| Arquivo | O que resolve |
|---|---|
| Template.cpp | Molde base: includes, `ll`, `endl` rápido, I/O rápido e tabela de limites (n → complexidade) |

### 01-EstruturasDeDados
| Arquivo | O que resolve | Complexidade |
|---|---|---|
| PrefixSum.cpp | Soma de intervalo em O(1); subarrays com soma K (prefixo + map); prefix sum 2D | O(n) / O(1) |
| DifferenceArray.cpp | Máximo de intervalos sobrepostos; somar em intervalos (vetor de diferenças com map) | O(n log n) |
| JanelaDeslizanteDistintos.cpp | Distintos em cada janela de tamanho k (sliding window) | O(n log n) |
| MedianaJanelaDeslizante.cpp | Mediana de cada janela (dois multisets) | O(n log k) |
| MonotonicStack.cpp | Primeiro menor à esquerda/direita; soma dos mínimos de todos os subarrays | O(n) |
| DSU.cpp | Union-Find: componentes, tamanho do maior grupo, arestas inúteis, duas florestas | ~O(1) |
| STLDicas.cpp | set + lower/upper_bound, contar em intervalo, sort com comparador, two sum com map | O(log n) |
| GulosoComHeap.cpp | Guloso com "arrependimento" (heap de mínimo) | O(n log n) |

### 02-BuscaETecnicas
| Arquivo | O que resolve | Complexidade |
|---|---|---|
| BuscaBinaria.cpp | Busca binária na resposta (menor tempo, maior distância mínima) | O(log · ok) |
| TwoPointers.cpp | Janela variável, 3SUM, ponteiros nas pontas, merge | O(n) / O(n²) |
| BuscaTernaria.cpp | Mínimo/máximo de função unimodal (reais e inteiros) | O(log) |

### 03-ForcaBruta
| Arquivo | O que resolve | Complexidade |
|---|---|---|
| NRainhas.cpp | Backtracking: 8 rainhas com casas bloqueadas | O(n!) com poda |
| Sudoku.cpp | Backtracking com marcação (linha, coluna, caixa) | exponencial |
| Permutacoes.cpp | Todas as permutações distintas com `next_permutation` | O(n! · n) |

### 04-Grafos
| Arquivo | O que resolve | Complexidade |
|---|---|---|
| BFS.cpp | Menor caminho sem peso + reconstrução; multi-origem; grid; grafo implícito | O(n + m) |
| DFS.cpp | Alcançabilidade, componentes, ciclo não direcionado, flood fill, grafo funcional | O(n + m) |
| Bipartido.cpp | 2-coloração (dois times; grafo de conflitos) | O(n + m) |
| DiametroArvore.cpp | Diâmetro, distância máxima de cada vértice, 3 vértices que cobrem mais arestas | O(n) |
| OrdenacaoTopologica.cpp | Kahn: ordem com dependências, ciclo direcionado, ordem única, DP em DAG | O(n + m) |
| Dijkstra.cpp | Menor caminho com pesos ≥ 0; Dijkstra com estados (cupom) | O(m log m) |
| BellmanFord.cpp | Pesos negativos, achar e imprimir ciclo negativo, maior caminho | O(n · m) |
| FloydWarshall.cpp | Menor distância entre todos os pares | O(n³) |
| Kruskal.cpp | Árvore geradora mínima (com DSU) | O(m log m) |

### 05-ProgramacaoDinamica
| Arquivo | O que resolve | Complexidade |
|---|---|---|
| DPContagem.cpp | Maneiras de formar uma soma (dado, moedas com e sem ordem) | O(n · k) |
| DPLinear.cpp | Frog (custo mínimo com pulos) e Vacation (estado = última escolha) | O(n) |
| DPGrid.cpp | Caminhos em grade com obstáculos (iterativa e recursiva) | O(n²) |
| Mochila.cpp | Knapsack 0/1 por peso e por valor | O(N · W) |
| EditDistance.cpp | Distância de edição | O(n · m) |
| LCS.cpp | Maior subsequência comum com reconstrução | O(n · m) |
| CorteRetangulo.cpp | DP de cortes/intervalos (Rectangle Cutting) | O(a · b · (a + b)) |
| Kadane.cpp | Maior soma de subarray; melhor subarray em cada sufixo | O(n) |

### 06-Bitmask
| Arquivo | O que resolve | Complexidade |
|---|---|---|
| OperacoesDeBits.cpp | Cola de operações de bits; AND máximo com k operações; soma de XORs por bit | O(n · 30) |
| ForcaBrutaSubconjuntos.cpp | Todos os subconjuntos (Apple Division), submáscaras (Grouping), meet in the middle | O(2ⁿ · n) / O(3ⁿ) |
| DPCobertura.cpp | dp[mask] de cobertura (Vitamins) e truque do menor descoberto | O(2^B · N) |
| EmpacotamentoBitmask.cpp | Elevator Rides: dp[mask] = (viagens, peso) | O(2ⁿ · n) |
| TSPBitmask.cpp | Caixeiro viajante e contagem de caminhos hamiltonianos (dp[mask][last]) | O(2ⁿ · n²) |
| AtribuicaoBitmask.cpp | Emparelhamento/atribuição com popcount como índice | O(2ⁿ · n) |

### 07-Matematica
| Arquivo | O que resolve | Complexidade |
|---|---|---|
| AritmeticaModular.cpp | Operações mod, exponenciação rápida, inverso (Fermat), a^(b^c) | O(log) |
| Combinatoria.cpp | C(n, k) mod p com fatoriais pré-calculados; estrelas e barras | O(N) / O(1) |
| InclusaoExclusao.cpp | Múltiplos de pelo menos um primo (bitmask) | O(2^k · k) |
| MillerRabin.cpp | Primalidade determinística até 10^18; próximo primo | O(12 log n) |
| Crivo.cpp | Eratóstenes, crivo de divisores, menor fator primo | O(N log log N) |
| MdcMmc.cpp | MDC/MMC; maior MDC de um par (contando múltiplos) | O(log) / O(MAX log MAX) |
| FatoracaoEDivisores.cpp | Divisores e fatoração em O(√n) | O(√n) |
| FibonacciFastDoubling.cpp | Fibonacci com n até 10^18 | O(log n) |
| ExponenciacaoMatrizes.cpp | Recorrência linear com n enorme; caminhos de tamanho k; tabela de como montar a matriz | O(T³ log n) |
| FormulasUteis.cpp | Soma de PA, teto da divisão, mediana, raiz digital | O(1) |

### 08-Strings (Aula 9)
| Arquivo | O que resolve | Complexidade |
|---|---|---|
| StringHashing.cpp | Hash duplo de substrings: matching, palíndromo, LCP, período, rotação | O(n) / O(1) |
| HashDeConjuntos.cpp | Comparar conjuntos de prefixos (XOR de valores aleatórios) | O(n log n) |
| HashConcatenacao.cpp | Hash de A + B e de A repetida k vezes (k até 10^18) | O(log k) |
| Trie.cpp | Árvore de prefixos: palavra no dicionário, contar prefixos | O(\|s\|) |
| TrieBinaria.cpp | Maior XOR de subarray / entre elementos | O(n · 30) |
| TruqueSqrtTamanho.cpp | Word Combinations: iterar sobre os O(√S) tamanhos distintos | O(n √S log k) |
| ReordenarPalindromo.cpp | Montar um palíndromo reordenando as letras | O(n) |

### 09-Geometria (Aula 10)
| Arquivo | O que resolve | Complexidade |
|---|---|---|
| PontoVetor.cpp | Struct de ponto, dot, cross, orientação (Point Location Test) | O(1) |
| SweepLine.cpp | Varredura com eventos (Restaurant Customers) | O(n log n) |
| SweepRadial.cpp | Ordenar por ângulo sem double; semiplano com mais pontos | O(n log n) |
| Shoelace.cpp | Área de polígono; área de pedaços com prefix sum | O(n) |
| PontoEmPoligonoConvexo.cpp | Ponto em triângulo e em polígono convexo (O(n) e O(log n)) | O(log n) |
| RetasESegmentos.cpp | Ponto em segmento, distância a reta/segmento, interseção de segmentos | O(1) |
| ConvexHull.cpp | Envoltória convexa (Andrew); lados iluminados por uma fonte de luz | O(n log n) |
| PontoEmPoligono.cpp | Ponto em polígono qualquer (raio e winding number) | O(n) |

## PDF para impressão

`notebook/gpnlib.pdf` é o notebook pronto para imprimir (A4, duas colunas, índice com páginas, 25 páginas).
Para gerar de novo depois de mudar algum arquivo: `python3 notebook/gerar_pdf.py` (precisa de Chrome/Chromium,
`pip install pygments pdfplumber`).

## Testes

Todos os arquivos compilam com `g++ -std=c++17 -O2 -Wall -Wextra` sem avisos, e os `main` foram conferidos com os exemplos dos enunciados (CSES / AtCoder / PDFs).
