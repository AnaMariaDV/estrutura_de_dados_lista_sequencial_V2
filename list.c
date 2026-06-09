#include "lib.h"

static Metricas metricasAtual;
static clock_t tempoInicio;

#define CMP() (metricasAtual.comparacoes++)
#define MOV() (metricasAtual.movimentacoes++)

void iniciarMetricas(void) {
    metricasAtual.comparacoes = 0;
    metricasAtual.movimentacoes = 0;
}

Metricas obterMetricas(void) {
    return metricasAtual;
}

void iniciarTempo(void) {
    tempoInicio = clock();
}

double obterTempoSegundos(void) {
    return (double)(clock() - tempoInicio) / CLOCKS_PER_SEC;
}

void imprimirMetricas(const char *operacao) {
    double tempo = obterTempoSegundos();

    printf("\n---------------------------------------\n");
    printf("Operacao: %s\n", operacao);
    printf("C(n) - Comparacoes  : %ld\n", metricasAtual.comparacoes);
    printf("M(n) - Movimentacoes: %ld\n", metricasAtual.movimentacoes);
    printf("Tempo               : %.8f s\n", tempo);
    printf("---------------------------------------\n");
}

void ensureCapacity(Lista *L) {
    CMP();

    if (L->tamanho >= L->capacidade) {
        int nova = (L->capacidade == 0 ? 4 : L->capacidade * 2);

        Item *tmp = realloc(L->itens, nova * sizeof(Item));

        if (!tmp) {
            perror("realloc");
            exit(EXIT_FAILURE);
        }

        L->itens = tmp;
        L->capacidade = nova;
    }
}

void copiarString(char *dest, const char *src) {
    int i = 0;

    while (i < 49 && src[i] != '\0') {
        dest[i] = src[i];
        i++;
    }

    dest[i] = '\0';
}

void inicializarLista(Lista *L) {
    L->itens = NULL;
    L->tamanho = 0;
    L->capacidade = 0;
}

void liberarLista(Lista *L) {
    free(L->itens);

    L->itens = NULL;
    L->tamanho = 0;
    L->capacidade = 0;
}

void inserirInicio(Lista *L, const char *nome, int rg) {
    ensureCapacity(L);

    for (int i = L->tamanho; (CMP(), i > 0); --i) {
        L->itens[i] = L->itens[i - 1];
        MOV();
    }

    copiarString(L->itens[0].nome, nome);
    L->itens[0].rg = rg;
    MOV();

    L->tamanho++;
}

void inserirFim(Lista *L, const char *nome, int rg) {
    ensureCapacity(L);

    copiarString(L->itens[L->tamanho].nome, nome);
    L->itens[L->tamanho].rg = rg;
    MOV();

    L->tamanho++;
}

void inserirPosicao(Lista *L, const char *nome, int rg, int pos) {
    CMP();

    if (pos <= 1) {
        inserirInicio(L, nome, rg);
        return;
    }

    CMP();

    if (pos > L->tamanho + 1) {
        inserirFim(L, nome, rg);
        return;
    }

    ensureCapacity(L);

    for (int i = L->tamanho; (CMP(), i >= pos); --i) {
        L->itens[i] = L->itens[i - 1];
        MOV();
    }

    copiarString(L->itens[pos - 1].nome, nome);
    L->itens[pos - 1].rg = rg;
    MOV();

    L->tamanho++;
}

void removerInicio(Lista *L) {
    CMP();

    if (L->tamanho == 0) {
        return;
    }

    for (int i = 0; (CMP(), i < L->tamanho - 1); ++i) {
        L->itens[i] = L->itens[i + 1];
        MOV();
    }

    L->tamanho--;
}

void removerFim(Lista *L) {
    CMP();

    if (L->tamanho == 0) {
        return;
    }

    L->tamanho--;
}

void removerPosicao(Lista *L, int pos) {
    CMP();

    if (pos < 1 || pos > L->tamanho) {
        return;
    }

    CMP();

    if (pos == 1) {
        removerInicio(L);
        return;
    }

    CMP();

    if (pos == L->tamanho) {
        removerFim(L);
        return;
    }

    for (int i = pos - 1; (CMP(), i < L->tamanho - 1); ++i) {
        L->itens[i] = L->itens[i + 1];
        MOV();
    }

    L->tamanho--;
}

void buscarPorRG(Lista *L, int rg) {
    for (int i = 0; (CMP(), i < L->tamanho); ++i) {
        CMP();

        if (L->itens[i].rg == rg) {
            printf("\nEncontrado:\n");
            printf("Nome   : %s\n", L->itens[i].nome);
            printf("RG     : %d\n", L->itens[i].rg);
            printf("Posicao: %d\n", i + 1);
            return;
        }
    }

    printf("\nRG %d nao encontrado.\n", rg);
}

void buscarBinariaPorRG(Lista *L, int rg) {
    int inicio = 0;
    int fim = L->tamanho - 1;

    while ((CMP(), inicio <= fim)) {
        int meio = (inicio + fim) / 2;

        CMP();

        if (L->itens[meio].rg == rg) {
            printf("\nEncontrado:\n");
            printf("Nome   : %s\n", L->itens[meio].nome);
            printf("RG     : %d\n", L->itens[meio].rg);
            printf("Posicao: %d\n", meio + 1);
            return;
        }

        CMP();

        if (rg < L->itens[meio].rg) {
            fim = meio - 1;
        } else {
            inicio = meio + 1;
        }
    }

    printf("\nRG %d nao encontrado.\n", rg);
}

void imprimirLista(Lista *L) {
    if (L->tamanho == 0) {
        printf("\nLista vazia.\n");
        return;
    }

    printf("\n========== Lista ==========\n");

    for (int i = 0; i < L->tamanho; ++i) {
        printf("%d: %s, %d\n",
               i + 1,
               L->itens[i].nome,
               L->itens[i].rg);
    }
}

static void trocarItens(Item *a, Item *b) {
    Item temp = *a;
    *a = *b;
    *b = temp;

    MOV();
    MOV();
    MOV();
}

void ordenarSelecao(Lista *L) {
    int n = L->tamanho;

    for (int i = 0; (CMP(), i < n - 1); i++) {
        int menor = i;

        for (int j = i + 1; (CMP(), j < n); j++) {
            CMP();

            if (L->itens[j].rg < L->itens[menor].rg) {
                menor = j;
            }
        }

        CMP();

        if (menor != i) {
            trocarItens(&L->itens[i], &L->itens[menor]);
        }
    }
}

void ordenarInsercao(Lista *L) {
    int n = L->tamanho;

    for (int i = 1; (CMP(), i < n); i++) {
        Item chave = L->itens[i];
        MOV();

        int j = i - 1;

        while ((CMP(), j >= 0)) {
            CMP();

            if (L->itens[j].rg > chave.rg) {
                L->itens[j + 1] = L->itens[j];
                MOV();
                j--;
            } else {
                break;
            }
        }

        L->itens[j + 1] = chave;
        MOV();
    }
}

void ordenarBolha(Lista *L) {
    int n = L->tamanho;

    for (int i = 0; (CMP(), i < n - 1); i++) {
        for (int j = 0; (CMP(), j < n - i - 1); j++) {
            CMP();

            if (L->itens[j].rg > L->itens[j + 1].rg) {
                trocarItens(&L->itens[j], &L->itens[j + 1]);
            }
        }
    }
}

void ordenarShell(Lista *L) {
    int n = L->tamanho;

    for (int intervalo = n / 2; (CMP(), intervalo > 0); intervalo /= 2) {
        for (int i = intervalo; (CMP(), i < n); i++) {
            Item temp = L->itens[i];
            MOV();

            int j = i;

            while ((CMP(), j >= intervalo)) {
                CMP();

                if (L->itens[j - intervalo].rg > temp.rg) {
                    L->itens[j] = L->itens[j - intervalo];
                    MOV();
                    j -= intervalo;
                } else {
                    break;
                }
            }

            L->itens[j] = temp;
            MOV();
        }
    }
}

static int particionarQuick(Lista *L, int baixo, int alto) {
    int pivo = L->itens[alto].rg;
    int i = baixo - 1;

    for (int j = baixo; (CMP(), j < alto); j++) {
        CMP();

        if (L->itens[j].rg <= pivo) {
            i++;
            trocarItens(&L->itens[i], &L->itens[j]);
        }
    }

    trocarItens(&L->itens[i + 1], &L->itens[alto]);

    return i + 1;
}

static void quickSortInterno(Lista *L, int baixo, int alto) {
    CMP();

    if (baixo < alto) {
        int pivo = particionarQuick(L, baixo, alto);

        quickSortInterno(L, baixo, pivo - 1);
        quickSortInterno(L, pivo + 1, alto);
    }
}

void ordenarQuick(Lista *L) {
    quickSortInterno(L, 0, L->tamanho - 1);
}

static void mergeInterno(Lista *L, int esquerda, int meio, int direita) {
    int n1 = meio - esquerda + 1;
    int n2 = direita - meio;

    Item *E = malloc(n1 * sizeof(Item));
    Item *D = malloc(n2 * sizeof(Item));

    if (!E || !D) {
        printf("\nErro ao alocar memoria no Merge Sort.\n");
        free(E);
        free(D);
        return;
    }

    for (int i = 0; (CMP(), i < n1); i++) {
        E[i] = L->itens[esquerda + i];
        MOV();
    }

    for (int j = 0; (CMP(), j < n2); j++) {
        D[j] = L->itens[meio + 1 + j];
        MOV();
    }

    int i = 0;
    int j = 0;
    int k = esquerda;

    while ((CMP(), i < n1) && (CMP(), j < n2)) {
        CMP();

        if (E[i].rg <= D[j].rg) {
            L->itens[k] = E[i];
            i++;
            MOV();
        } else {
            L->itens[k] = D[j];
            j++;
            MOV();
        }

        k++;
    }

    while ((CMP(), i < n1)) {
        L->itens[k] = E[i];
        i++;
        k++;
        MOV();
    }

    while ((CMP(), j < n2)) {
        L->itens[k] = D[j];
        j++;
        k++;
        MOV();
    }

    free(E);
    free(D);
}

static void mergeSortInterno(Lista *L, int esquerda, int direita) {
    CMP();

    if (esquerda < direita) {
        int meio = esquerda + (direita - esquerda) / 2;

        mergeSortInterno(L, esquerda, meio);
        mergeSortInterno(L, meio + 1, direita);
        mergeInterno(L, esquerda, meio, direita);
    }
}

void ordenarMerge(Lista *L) {
    mergeSortInterno(L, 0, L->tamanho - 1);
}