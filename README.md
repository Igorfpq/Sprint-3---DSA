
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
- **Sprint 3:** Inclusão de **Insertion Sort** e **Selection Sort** (o grupo pode escolher qual comparar), instrumentação para **tempo** (via `clock()`) e **contadores de operações** (comparações e atribuições).

O programa pedirá os dispositivos, energia disponível, e permitirá escolher o algoritmo adicional (Insertion ou Selection) para comparar com o Bubble Sort. Ao final, imprime os **relatórios** de decisão e uma **tabela comparativa** (tempo, comparações, atribuições).

## Como executar (benchmark automático)
Gera N dispositivos aleatórios e mede Bubble x (Insertion/Selection):
```bash
# Bubble x Insertion com 10.000 elementos
./sprint3 --bench 10000 --alg insertion

# Bubble x Selection com 10.000 elementos
./sprint3 --bench 10000 --alg selection
