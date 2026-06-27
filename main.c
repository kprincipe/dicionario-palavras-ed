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
 *      - Beatriz Barauna
 *      - Kinan Principe
 *
 */

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <unistd.h>
#include <ctype.h>

#ifdef __linux__
#define CLEAR() system("clear")
#else
#define CLEAR() system("cls")
#endif

#define BUFFER_MAX 256

typedef enum {
    MENU_PRINCIPAL,
    MENU_INSERIR,
    MENU_EDITAR,
    MENU_EXCLUIR,
    MENU_PESQUISAR,
    MENU_LISTAR,
    MENU_SAIR,
    MENU_CONTAGEM
} Menu;

typedef struct Palavra {
    char nome[BUFFER_MAX];
    char descricao[BUFFER_MAX * 2];
    struct Palavra *proxima_palavra;
} Palavra;

typedef struct Letra {
    char letra;
    int quantidade_palavras;
    struct Letra *letra_posterior;
    struct Letra *letra_anterior;
    Palavra *primeira_palavra;
} Letra;

typedef struct Dicionario {
    int quantidade_letras;
    Letra *primeira_letra;
} Dicionario;

typedef struct Palavra {
    char nome[BUFFER_MAX];
    char descricao[BUFFER_MAX * 2];
    struct Palavra *proxima_palavra;
} Palavra;

Dicionario inicializar_dicionario();                            // inicializa dicionario vazio
bool verificar_letra(Dicionario *dicionario, char letra);       // verifica se determinada letra consta no dicionario
Letra *inserir_letra(Dicionario *dicionario, char letra);       // insere uma letra no dicionario
void inserir_palavra(Dicionario *dicionario, char *palavra);    // inserir palavra em determinado dicionario

Dicionario inicializar_dicionario() {
    Dicionario dicionario = {0};
    dicionario.primeira_letra = NULL;
    dicionario.quantidade_letras = 0;

    return dicionario;
}

bool verificar_letra(Dicionario *dicionario, char letra) {
    Letra *letra_temporaria = dicionario->primeira_letra;
    int quantidade_letras = dicionario->quantidade_letras;

    // percorre letras do dicionario
    while (letra_temporaria != NULL) {
        // retorna verdadeiro caso haja incidencia da letra no dicionario
        if (letra_temporaria->letra == toupper(letra)) {
            return true;
        }

        // passa para a proxima letra
        letra_temporaria = letra_temporaria->letra_posterior;
    }

    // retorna falso se a letra nao for encontrada
    return false;
}

// TODO: fazer verificacao para letra ficar em ordem alfabetica
Letra *inserir_letra(Dicionario *dicionario, char letra) {
    Letra *letra_temporaria = dicionario->primeira_letra;
    
    Letra *nova_letra = malloc(sizeof(Letra));

    if (nova_letra == NULL) {
        printf("erro: inserir_letra(): malloc\n");
        exit(1);
    }

    // inicializa nova letra
    nova_letra->letra_anterior = NULL;
    nova_letra->primeira_palavra = NULL;
    nova_letra->letra = toupper(letra);

    // caso o dicionario esteja vazio, colocar nova letra diretamente no primeiro no
    if (letra_temporaria == NULL) {
        dicionario->primeira_letra = nova_letra;
        return nova_letra;
    }

    // se o dicionario nao estiver vazio, colocar nova letra no comeco do dicionario
    nova_letra->letra_posterior = letra_temporaria;
    letra_temporaria->letra_anterior = nova_letra;
    dicionario->primeira_letra = nova_letra;
    dicionario->quantidade_letras++;

    // retorna no da nova letra
    return nova_letra;
}

Letra *buscar_letra(Dicionario *dicionario, char letra) {
    Letra *letra_temporaria = dicionario->primeira_letra;

    // percorre dicionarioa
    while (letra_temporaria != NULL) {
        if (letra_temporaria->letra == toupper(letra)) {
            // retorna ponteiro do no encontrado
            return letra_temporaria;
        }
        letra_temporaria = letra_temporaria->letra_posterior;
    }

    // retornar nulo caso dicionario esteja vazio
    return NULL;
}

// TODO: fazer ordenacao para ordem alfabetica
void inserir_palavra(Dicionario *dicionario, char palavra[]) {
    char primeira_letra_da_palavra = palavra[0];

    Letra *letra_temporaria;

    // inicializa nova palavra
    Palavra *nova_palavra = malloc(sizeof(Palavra));
    strcpy(nova_palavra->nome, palavra);

    // verifica se primeira letra ja existe no dicionario
    if (verificar_letra(dicionario, primeira_letra_da_palavra) == false) {
        // inserir caso nao exista
        letra_temporaria = inserir_letra(dicionario, primeira_letra_da_palavra);

        // adiciona palavra como primeira da letra recem inserida no dicionario
        letra_temporaria->primeira_palavra = malloc(sizeof(Palavra));
        letra_temporaria->primeira_palavra = nova_palavra;
        letra_temporaria->primeira_palavra->proxima_palavra = NULL;
        letra_temporaria->quantidade_palavras++;

        return;
    }

    // se letra existe, buscar sua localizacao
    letra_temporaria = buscar_letra(dicionario, primeira_letra_da_palavra);
    Palavra *palavra_temporaria = letra_temporaria->primeira_palavra;

    // inserir nova palavra no inicio da lista de palavras da letra
    nova_palavra->proxima_palavra = palavra_temporaria;
    letra_temporaria->primeira_palavra = nova_palavra;
    letra_temporaria->quantidade_palavras++;
}

void imprimir_dicionario(Dicionario *dicionario) {
    Letra *letra_temporaria = dicionario->primeira_letra;
    Palavra *palavra_temporaria;

    // percorre letras do dicionario
    while (letra_temporaria != NULL) {
        printf("+ letra %c\n", letra_temporaria->letra);

        palavra_temporaria = letra_temporaria->primeira_palavra;

        // percorre palavras de uma letra
        while (palavra_temporaria != NULL) {
            printf("\t%s\n", palavra_temporaria->nome);
            palavra_temporaria = palavra_temporaria->proxima_palavra;
        }

        printf("\n");

        letra_temporaria = letra_temporaria->letra_posterior;
    }
}

int main(void) {
    // inicializa dicionario vazio
    Dicionario dicionario = inicializar_dicionario();

    // quantidade de menus menos o menu principal e menu sair
    const int quantidade_menus_visiveis = (MENU_CONTAGEM - 2);
    
    char *menus[] = {
        "inserir palavra",
        "editar palavra",
        "excluir palavra",
        "pesquisar palavra",
        "listar dicionario"
    };

    char buffer[BUFFER_MAX];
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
            case MENU_INSERIR:
                printf("inserir palavra: ");
                fgets(buffer, BUFFER_MAX, stdin);
                buffer[strlen(buffer) - 1] = '\0';
                
                inserir_palavra(&dicionario, buffer);

                menu_atual = MENU_PRINCIPAL;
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
                imprimir_dicionario(&dicionario);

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
