/*
 * Projeto: Simulação de Decisão e Consumo Inteligente – Sprint 3
 * Evolução da Sprint 2 com segundo algoritmo de ordenação e análise de desempenho
 *
 * Integrantes:
 * - Lucas Kenzo Nishiwaki               RM: 561325
 * - Guilherme Morais de Assis           RM: 564198
 * - Maria Fernanda Garavelli Dantas     RM: 562686
 * - Rogério Deligi Ferreira Filho       RM: 561942
 * - Igor Fagundes Pereira Queiroz       RM: 564130
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h> 

typedef struct {
    char nome[50];
    float consumo_kw;
    int prioridade; // 1 = mais alta
    int ligado;     // 1 = ligado, 0 = desligado
} Dispositivo;

typedef struct {
    unsigned long long comparacoes;
    unsigned long long atribuicoes; // inclui trocas e cópias de elementos
} Contador;

// ---------- Utilidades ----------
void trocar(Dispositivo *a, Dispositivo *b, Contador *cont) {
    Dispositivo tmp = *a; cont->atribuicoes++;
    *a = *b;               cont->atribuicoes++;
    *b = tmp;              cont->atribuicoes++;
}

int compararPrioridade(const Dispositivo *a, const Dispositivo *b, Contador *cont) {
    cont->comparacoes++;
    return (a->prioridade > b->prioridade);
}

// ---------- Algoritmos de ordenação ----------
void bubbleSort(Dispositivo v[], int n, Contador *cont) {
    for (int i = 0; i < n - 1; i++) {
        int trocou = 0;
        for (int j = 0; j < n - i - 1; j++) {
            if (compararPrioridade(&v[j], &v[j+1], cont)) {
                trocar(&v[j], &v[j+1], cont);
                trocou = 1;
            }
        }
        if (!trocou) break; // pequena otimização do Bubble
    }
}

void insertionSort(Dispositivo v[], int n, Contador *cont) {
    for (int i = 1; i < n; i++) {
        Dispositivo chave = v[i]; cont->atribuicoes++;
        int j = i - 1;
        // move maiores (prioridade numérica maior) para frente
        while (j >= 0) {
            cont->comparacoes++; // comparação do while (j>=0 && v[j].prioridade > chave.prioridade)
            if (v[j].prioridade > chave.prioridade) {
                v[j+1] = v[j]; cont->atribuicoes++;
                j--;
            } else {
                break;
            }
        }
        v[j+1] = chave; cont->atribuicoes++;
    }
}

void selectionSort(Dispositivo v[], int n, Contador *cont) {
    for (int i = 0; i < n - 1; i++) {
        int min_idx = i;
        for (int j = i + 1; j < n; j++) {
            cont->comparacoes++;
            if (v[j].prioridade < v[min_idx].prioridade) {
                min_idx = j;
            }
        }
        if (min_idx != i) {
            trocar(&v[i], &v[min_idx], cont);
        }
    }
}

// ---------- Lógica de decisão ----------
float simularDecisao(Dispositivo lista[], int n, float energiaDisponivel) {
    float consumoAcumulado = 0.0f;
    for (int i = 0; i < n; i++) {
        if (consumoAcumulado + lista[i].consumo_kw <= energiaDisponivel) {
            lista[i].ligado = 1;
            consumoAcumulado += lista[i].consumo_kw;
        } else {
            lista[i].ligado = 0;
        }
    }
    return consumoAcumulado;
}

// ---------- I/O ----------
void exibirRelatorio(Dispositivo lista[], int n, float consumoTotal) {
    printf("\n--- ✅ Relatório Final da Simulação ---\n");
    printf("Status dos Dispositivos:\n");
    for (int i = 0; i < n; i++) {
        printf(" -> %-20s (Prioridade %d, %.2f kW): %s\n",
               lista[i].nome, lista[i].prioridade, lista[i].consumo_kw,
               lista[i].ligado ? "🟢 LIGADO" : "🔴 DESLIGADO");
    }
    printf("================================================\n");
    printf("⚡ Consumo Total da Casa: %.2f kWh\n", consumoTotal);
    printf("================================================\n");
}

// Copia vetor de dispositivos (para garantir entrada idêntica nos dois sorts)
void copiarLista(Dispositivo dst[], Dispositivo src[], int n) {
    for (int i = 0; i < n; i++) dst[i] = src[i];
}

// ---------- Benchmark helpers ----------
typedef enum { ALG_BUBBLE, ALG_INSERTION, ALG_SELECTION } Algoritmo;

const char* nomeAlg(Algoritmo a) {
    switch(a) {
        case ALG_BUBBLE: return "Bubble Sort";
        case ALG_INSERTION: return "Insertion Sort";
        case ALG_SELECTION: return "Selection Sort";
        default: return "Desconhecido";
    }
}

void ordenar(Algoritmo a, Dispositivo v[], int n, Contador *c) {
    switch(a) {
        case ALG_BUBBLE:    bubbleSort(v, n, c); break;
        case ALG_INSERTION: insertionSort(v, n, c); break;
        case ALG_SELECTION: selectionSort(v, n, c); break;
    }
}

void medir(Algoritmo a, Dispositivo v[], int n, Contador *c, double *tempo_ms) {
    clock_t ini = clock();
    ordenar(a, v, n, c);
    clock_t fim = clock();
    *tempo_ms = ((double)(fim - ini) * 1000.0) / (double)CLOCKS_PER_SEC;
}

void preencherAleatorio(Dispositivo v[], int n) {
    for (int i = 0; i < n; i++) {
        snprintf(v[i].nome, sizeof(v[i].nome), "Disp_%05d", i);
        v[i].consumo_kw = (float)(rand()%1000) / 10.0f; // 0.0 a 99.9
        v[i].prioridade = (rand()%3) + 1;               // 1..3
        v[i].ligado = 0;
    }
}

int main(int argc, char *argv[]) {
    // Modo benchmark: ./sprint3 --bench N [--alg selection]
    if (argc >= 3 && strcmp(argv[1], "--bench") == 0) {
        int n = atoi(argv[2]);
        Algoritmo alg2 = ALG_INSERTION; // padrão
        if (argc >= 5 && strcmp(argv[3], "--alg") == 0) {
            if (strcmp(argv[4], "insertion") == 0) alg2 = ALG_INSERTION;
            else if (strcmp(argv[4], "selection") == 0) alg2 = ALG_SELECTION;
        }
        if (n <= 0) { fprintf(stderr, "N inválido.\n"); return 1; }

        srand(42);
        Dispositivo *base = (Dispositivo*)malloc(sizeof(Dispositivo)*n);
        Dispositivo *a = (Dispositivo*)malloc(sizeof(Dispositivo)*n);
        Dispositivo *b = (Dispositivo*)malloc(sizeof(Dispositivo)*n);
        if (!base || !a || !b) { fprintf(stderr, "Falha de memória.\n"); return 1; }

        preencherAleatorio(base, n);
        copiarLista(a, base, n);
        copiarLista(b, base, n);

        Contador c1 = {0,0}, c2 = {0,0};
        double t1=0.0, t2=0.0;

        medir(ALG_BUBBLE, a, n, &c1, &t1);
        medir(alg2,       b, n, &c2, &t2);

        printf("\n=== RESULTADOS BENCHMARK (N = %d) ===\n", n);
        printf("%-15s | Tempo (ms) | Comparações | Atribuições\n", "Algoritmo");
        printf("------------------------------------------------------\n");
        printf("%-15s | %10.3f | %12llu | %12llu\n", "Bubble Sort", t1, c1.comparacoes, c1.atribuicoes);
        printf("%-15s | %10.3f | %12llu | %12llu\n", nomeAlg(alg2), t2, c2.comparacoes, c2.atribuicoes);

        free(base); free(a); free(b);
        return 0;
    }

    // Modo interativo: cadastro e simulação com escolha do algoritmo
    int n;
    printf("--- 💡 Cadastro de Dispositivos (Sprint 3) ---\n");
    printf("Quantos dispositivos você quer cadastrar? ");
    if (scanf("%d", &n) != 1 || n <= 0) {
        printf("Entrada inválida.\n");
        return 1;
    }
    Dispositivo *lista = (Dispositivo*)malloc(sizeof(Dispositivo)*n);
    Dispositivo *lista2 = (Dispositivo*)malloc(sizeof(Dispositivo)*n);
    if (!lista || !lista2) { printf("Falha de memória.\n"); return 1; }

    for (int i = 0; i < n; i++) {
        printf("\n--- Dispositivo %d ---\n", i + 1);
        printf("Nome: "); scanf(" %49[^\n]", lista[i].nome);
        printf("Consumo (kW): "); scanf("%f", &lista[i].consumo_kw);
        printf("Prioridade (1 = mais alta): "); scanf("%d", &lista[i].prioridade);
        lista[i].ligado = 0;
    }
    float energia;
    printf("\n--- 🔋 Configuração de Energia ---\n");
    printf("Energia total disponível (kWh): ");
    scanf("%f", &energia);

    int escolha;
    printf("\nEscolha o algoritmo para ordenar por prioridade:\n");
    printf("1) Bubble Sort\n");
    printf("2) Insertion Sort\n");
    printf("3) Selection Sort\n");
    printf("Opção: ");
    scanf("%d", &escolha);
    Algoritmo alg = (escolha==2)?ALG_INSERTION: (escolha==3?ALG_SELECTION:ALG_BUBBLE);

    // Preparar duas cópias idênticas para comparar Bubble x Alg escolhido
    copiarLista(lista2, lista, n);

    // Medir Bubble
    Contador cb = {0,0};
    double tb_ms = 0.0;
    medir(ALG_BUBBLE, lista, n, &cb, &tb_ms);
    float consumoB = simularDecisao(lista, n, energia);

    // Medir Alg2
    Contador c2 = {0,0};
    double t2_ms = 0.0;
    medir(alg, lista2, n, &c2, &t2_ms);
    float consumo2 = simularDecisao(lista2, n, energia);

    // Mostrar ranking final do algoritmo escolhido
    printf("\n=== Ranking por prioridade (Bubble Sort) ===\n");
    for (int i = 0; i < n; i++) {
        printf("%2d) %-20s Pri:%d Cons:%.2f\n", i+1, lista[i].nome, lista[i].prioridade, lista[i].consumo_kw);
    }
    printf("\n=== Ranking por prioridade (%s) ===\n", nomeAlg(alg));
    for (int i = 0; i < n; i++) {
        printf("%2d) %-20s Pri:%d Cons:%.2f\n", i+1, lista2[i].nome, lista2[i].prioridade, lista2[i].consumo_kw);
    }

    // Relatórios de decisão (com base em cada ordenação)
    printf("\n--- Relatório (Bubble) ---\n");
    exibirRelatorio(lista, n, consumoB);
    printf("\n--- Relatório (%s) ---\n", nomeAlg(alg));
    exibirRelatorio(lista2, n, consumo2);

    // Tabela comparativa
    printf("\n=== COMPARAÇÃO DE DESEMPENHO ===\n");
    printf("%-15s | Tempo (ms) | Comparações | Atribuições\n", "Algoritmo");
    printf("------------------------------------------------------\n");
    printf("%-15s | %10.3f | %12llu | %12llu\n", "Bubble Sort", tb_ms, cb.comparacoes, cb.atribuicoes);
    printf("%-15s | %10.3f | %12llu | %12llu\n", nomeAlg(alg), t2_ms, c2.comparacoes, c2.atribuicoes);

    free(lista); free(lista2);
    return 0;
}
