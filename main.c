/*
 *  + Trabalho Avaliativo 2 - Estrutura de Dados
 *  
 *  + Este trabalho consiste na implementação de um dicionário de palavras
 *  utilizando estruturas de listas simplesmente encadeadas, listas duplamente encadeadas,
 *  arquivos e algoritmos de classificação e organização.
 *
 *  + Inicio       : 12/06/2026
 *  + Finalização  : --/--/----
 *  + Autoria:
 *      - Beatriz Barauna Bitar
 *      - Kinan Principe
 *
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#ifdef __linux__
#define CLEAR() system("clear")
#else
#define CLEAR() system("cls")
#endif

typedef enum {
    MENU_PRINCIPAL,
    MENU_EDITAR,
    MENU_EXCLUIR,
    MENU_PESQUISAR,
    MENU_LISTAR,
    MENU_SAIR,
    MENU_CONTAGEM
} Menu;

int main(void) {
    // quantidade de menus menos o menu principal e menu sair
    const int quantidade_menus_visiveis = (MENU_CONTAGEM - 2);
    
    char *menus[] = {
        "editar palavra",
        "excluir palavra",
        "pesquisar palavra",
        "listar dicionario"
    };

    char buffer[16];
    Menu menu_atual = MENU_PRINCIPAL;

    while (menu_atual != ((Menu) -1)) {
        CLEAR();
        printf("====: dicionario :====\n\n");

        switch(menu_atual) {
            case MENU_PRINCIPAL:
                // imprimir todos as opcoes de menu
                for (int i = 0; i < quantidade_menus_visiveis; ++i) {
                    printf("%d. %s\n", i + 1, menus[i]);
                }

                printf("\n");
                printf("digite -1 para sair\n\n");

                // entrada de opcao do usuario
                printf("insira a opcao: ");
                fgets(buffer, 16, stdin);

                // mudanca de menu para opcao do usuario
                menu_atual = atoi(buffer);
            break;
            case MENU_EDITAR:
                printf("editar\n");

                getchar();

                // voltar para menu principal 
                menu_atual = MENU_PRINCIPAL;
            break;
            case MENU_EXCLUIR:
                printf("excluir\n");

                getchar();

                // voltar para menu principal 
                menu_atual = MENU_PRINCIPAL;
            break;
            case MENU_PESQUISAR:
                printf("pesquisar\n");

                getchar();

                // voltar para menu principal 
                menu_atual = MENU_PRINCIPAL;
            break;
            case MENU_LISTAR:
                printf("listar\n");

                getchar();

                // voltar para menu principal 
                menu_atual = MENU_PRINCIPAL;
            break;
            default: // opcao invalida
                printf("opcao invalida\n");

                getchar();

                // voltar para menu principal 
                menu_atual = MENU_PRINCIPAL;
        }
    }

    return 0;
}
