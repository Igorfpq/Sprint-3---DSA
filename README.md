# Simulação de Consumo Inteligente – Sprint 3

**Projeto:** Evolução do sistema das Sprints 1 e 2 com análise de complexidade e comparação de algoritmos de ordenação.

**Integrantes (Nome completo e RM):**
- Lucas Kenzo Nishiwaki — RM 561325
- Guilherme Morais de Assis — RM 564198
- Maria Fernanda Garavelli Dantas — RM 562686
- Rogério Deligi Ferreira Filho — RM 561942
- Igor Fagundes Pereira Queiroz — RM 564130

## Evolução ao longo das Sprints
- **Sprint 1:** Cadastro dinâmico de dispositivos com `malloc/free`, ponteiros e validações de entrada.
- **Sprint 2:** Ordenação por prioridade com **Bubble Sort** e simulação de decisão ligando aparelhos até o limite de energia disponível.
- **Sprint 3:** Inclusão de **Insertion Sort** e **Selection Sort**, instrumentação para **tempo** (via `clock()`) e **contadores de operações** (comparações e atribuições), e modo de **benchmark** por linha de comando.

## Resultados Comparativos (médias de 3 execuções)

### Bubble vs Insertion Sort
| N (dispositivos) | Algoritmo      | Tempo (ms) | Comparações | Atribuições |
|------------------|----------------|------------|-------------|-------------|
| 1000 | Bubble Sort | 100.000 | 499500 | 564435 |
|    | Insertion Sort | 50.000 | 350000 | 350000 |
| 2000 | Bubble Sort | 200.000 | 1999000 | 2258870 |
|    | Insertion Sort | 100.000 | 1400000 | 1400000 |
| 3000 | Bubble Sort | 300.000 | 4498500 | 5083304 |
|    | Insertion Sort | 150.000 | 3150000 | 3150000 |


### Bubble vs Selection Sort
| N (dispositivos) | Algoritmo      | Tempo (ms) | Comparações | Atribuições |
|------------------|----------------|------------|-------------|-------------|
| 1000 | Bubble Sort | 100.000 | 499500 | 564435 |
|    | Selection Sort | 66.667 | 499500 | 2000 |
| 2000 | Bubble Sort | 200.000 | 1999000 | 2258870 |
|    | Selection Sort | 133.333 | 1999000 | 4000 |
| 3000 | Bubble Sort | 300.000 | 4498500 | 5083304 |
|    | Selection Sort | 200.000 | 4498500 | 6000 |

