#include "lib.h"

void salvarLista(Lista *L, const char *filename) {
    FILE *f = fopen(filename, "w");

    if (!f) {
        printf("\nErro ao abrir o arquivo para salvar.\n");
        return;
    }

    for (int i = 0; i < L->tamanho; i++) {
        fprintf(f, "%s,%d\n", L->itens[i].nome, L->itens[i].rg);
    }

    fclose(f);

    printf("\nLista salva com sucesso no arquivo: %s\n", filename);
}

void lerLista(Lista *L, const char *filename) {
    FILE *f = fopen(filename, "r");

    if (!f) {
        printf("\nErro ao abrir o arquivo para leitura.\n");
        return;
    }

    char nome[50];
    int rg;

    while (fscanf(f, " %49[^,],%d", nome, &rg) == 2) {
        inserirFim(L, nome, rg);
    }

    fclose(f);

    printf("\nLista carregada com sucesso do arquivo: %s\n", filename);
}