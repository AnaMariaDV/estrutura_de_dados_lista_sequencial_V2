#include "lib.h"

void sairDoSistema(void) {
    printf("\nSaindo do sistema. Ate logo!\n");
    exit(0);
}

void menuSequencial(Lista *L) {
    int opcao, rg, posicao;
    char nome[50], arquivo[100];

    do {
        printf(
            "\n========== Menu de Operacoes ==========\n"
            " 1. Inserir no Inicio\n"
            " 2. Inserir no Fim\n"
            " 3. Inserir na Posicao N\n"
            " 4. Remover do Inicio\n"
            " 5. Remover do Fim\n"
            " 6. Remover da Posicao N\n"
            " 7. Buscar por RG - Busca Binaria\n"
            " 8. Exibir Lista\n"
            " 9. Salvar Lista em Arquivo\n"
            "10. Carregar Lista de Arquivo\n"
            "11. Ordenar por Selecao\n"
            "12. Ordenar por Insercao\n"
            "13. Ordenar por Bolha\n"
            "14. Ordenar por Shell-Sort\n"
            "15. Ordenar por Quick Sort\n"
            "16. Ordenar por Merge Sort\n"
            " 0. Sair\n"
            "Selecione uma opcao: "
        );

        scanf("%d", &opcao);

        switch (opcao) {
            case 1:
                printf("\n-- Inserir no Inicio --\n");
                printf("Nome: ");
                scanf(" %49[^\n]", nome);
                printf("RG:   ");
                scanf("%d", &rg);

                iniciarMetricas();
                iniciarTempo();
                inserirInicio(L, nome, rg);
                imprimirMetricas("Inserir no Inicio");
                break;

            case 2:
                printf("\n-- Inserir no Fim --\n");
                printf("Nome: ");
                scanf(" %49[^\n]", nome);
                printf("RG:   ");
                scanf("%d", &rg);

                iniciarMetricas();
                iniciarTempo();
                inserirFim(L, nome, rg);
                imprimirMetricas("Inserir no Fim");
                break;

            case 3:
                printf("\n-- Inserir na Posicao N --\n");
                printf("Nome:    ");
                scanf(" %49[^\n]", nome);
                printf("RG:      ");
                scanf("%d", &rg);
                printf("Posicao: ");
                scanf("%d", &posicao);

                iniciarMetricas();
                iniciarTempo();
                inserirPosicao(L, nome, rg, posicao);
                imprimirMetricas("Inserir na Posicao N");
                break;

            case 4:
                printf("\n-- Remover do Inicio --\n");

                iniciarMetricas();
                iniciarTempo();
                removerInicio(L);
                imprimirMetricas("Remover do Inicio");
                break;

            case 5:
                printf("\n-- Remover do Fim --\n");

                iniciarMetricas();
                iniciarTempo();
                removerFim(L);
                imprimirMetricas("Remover do Fim");
                break;

            case 6:
                printf("\n-- Remover da Posicao N --\n");
                printf("Posicao: ");
                scanf("%d", &posicao);

                iniciarMetricas();
                iniciarTempo();
                removerPosicao(L, posicao);
                imprimirMetricas("Remover da Posicao N");
                break;

            case 7:
                printf("\n-- Buscar por RG - Busca Binaria --\n");
                printf("ATENCAO: para a busca binaria funcionar corretamente, a lista precisa estar ordenada por RG.\n");
                printf("RG: ");
                scanf("%d", &rg);

                iniciarMetricas();
                iniciarTempo();
                buscarBinariaPorRG(L, rg);
                imprimirMetricas("Buscar por RG - Busca Binaria");
                break;

            case 8:
                printf("\n-- Exibir Lista --\n");
                imprimirLista(L);
                break;

            case 9:
                printf("\n-- Salvar Lista em Arquivo --\n");
                printf("Nome do arquivo: ");
                scanf(" %99s", arquivo);

                iniciarMetricas();
                iniciarTempo();
                salvarLista(L, arquivo);
                imprimirMetricas("Salvar Lista em Arquivo");
                break;

            case 10:
                printf("\n-- Carregar Lista de Arquivo --\n");
                printf("Nome do arquivo: ");
                scanf(" %99s", arquivo);

                iniciarMetricas();
                iniciarTempo();
                lerLista(L, arquivo);
                imprimirMetricas("Carregar Lista de Arquivo");
                break;

            case 11:
                printf("\n-- Ordenar por Selecao --\n");

                iniciarMetricas();
                iniciarTempo();
                ordenarSelecao(L);
                imprimirMetricas("Ordenar por Selecao");
                break;

            case 12:
                printf("\n-- Ordenar por Insercao --\n");

                iniciarMetricas();
                iniciarTempo();
                ordenarInsercao(L);
                imprimirMetricas("Ordenar por Insercao");
                break;

            case 13:
                printf("\n-- Ordenar por Bolha --\n");

                iniciarMetricas();
                iniciarTempo();
                ordenarBolha(L);
                imprimirMetricas("Ordenar por Bolha");
                break;

            case 14:
                printf("\n-- Ordenar por Shell-Sort --\n");

                iniciarMetricas();
                iniciarTempo();
                ordenarShell(L);
                imprimirMetricas("Ordenar por Shell-Sort");
                break;

            case 15:
                printf("\n-- Ordenar por Quick Sort --\n");

                iniciarMetricas();
                iniciarTempo();
                ordenarQuick(L);
                imprimirMetricas("Ordenar por Quick Sort");
                break;

            case 16:
                printf("\n-- Ordenar por Merge Sort --\n");

                iniciarMetricas();
                iniciarTempo();
                ordenarMerge(L);
                imprimirMetricas("Ordenar por Merge Sort");
                break;

            case 0:
                sairDoSistema();
                break;

            default:
                printf("\nOpcao invalida! Tente novamente.\n");
        }

    } while (opcao != 0);
}