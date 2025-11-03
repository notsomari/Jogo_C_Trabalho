#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_ITENS 10


typedef struct {
    char nome[30];
    char tipo[20];
    int quantidade;
} Item;


void inserirItem(Item mochila[], int *qtdItens);
void removerItem(Item mochila[], int *qtdItens);
void listarItens(Item mochila[], int qtdItens);
void buscarItem(Item mochila[], int qtdItens);

int main() {
    Item mochila[MAX_ITENS];
    int qtdItens = 0;
    int opcao;

    do {
        printf("\n--- Sistema de Inventario ---\n");
        printf("1. Inserir item\n");
        printf("2. Remover item\n");
        printf("3. Listar itens\n");
        printf("4. Buscar item\n");
        printf("0. Sair\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);
        getchar(); 

        switch(opcao) {
            case 1:
                inserirItem(mochila, &qtdItens);
                break;
            case 2:
                removerItem(mochila, &qtdItens);
                break;
            case 3:
                listarItens(mochila, qtdItens);
                break;
            case 4:
                buscarItem(mochila, qtdItens);
                break;
            case 0:
                printf("Saindo do sistema...\n");
                break;
            default:
                printf("Opcao invalida!\n");
        }
    } while(opcao != 0);

    return 0;
}


void inserirItem(Item mochila[], int *qtdItens) {
    if(*qtdItens >= MAX_ITENS) {
        printf("Mochila cheia! Nao e possivel adicionar mais itens.\n");
        return;
    }

    Item novoItem;
    printf("Digite o nome do item: ");
    scanf(" %29[^\n]", novoItem.nome); // lê até 29 caracteres ou até o enter
    printf("Digite o tipo do item (arma, municao, cura): ");
    scanf(" %19[^\n]", novoItem.tipo);
    printf("Digite a quantidade: ");
    scanf("%d", &novoItem.quantidade);

    mochila[*qtdItens] = novoItem;
    (*qtdItens)++;

    printf("Item inserido com sucesso!\n");
    listarItens(mochila, *qtdItens);
}


void removerItem(Item mochila[], int *qtdItens) {
    if(*qtdItens == 0) {
        printf("Mochila vazia! Nada para remover.\n");
        return;
    }

    char nome[30];
    printf("Digite o nome do item a ser removido: ");
    scanf(" %29[^\n]", nome);

    int encontrado = 0;
    for(int i = 0; i < *qtdItens; i++) {
        if(strcmp(mochila[i].nome, nome) == 0) {
            // desloca os itens seguintes para "preencher" o espaço
            for(int j = i; j < *qtdItens - 1; j++) {
                mochila[j] = mochila[j + 1];
            }
            (*qtdItens)--;
            encontrado = 1;
            printf("Item removido com sucesso!\n");
            break;
        }
    }

    if(!encontrado) {
        printf("Item nao encontrado!\n");
    }

    listarItens(mochila, *qtdItens);
}


void listarItens(Item mochila[], int qtdItens) {
    if(qtdItens == 0) {
        printf("Mochila vazia!\n");
        return;
    }

    printf("\n--- Itens na Mochila ---\n");
    for(int i = 0; i < qtdItens; i++) {
        printf("Nome: %s | Tipo: %s | Quantidade: %d\n",
            mochila[i].nome, mochila[i].tipo, mochila[i].quantidade);
    }
}


void buscarItem(Item mochila[], int qtdItens) {
    if(qtdItens == 0) {
        printf("Mochila vazia! Nada para buscar.\n");
        return;
    }

    char nome[30];
    printf("Digite o nome do item a buscar: ");
    scanf(" %29[^\n]", nome);

    for(int i = 0; i < qtdItens; i++) {
        if(strcmp(mochila[i].nome, nome) == 0) {
            printf("Item encontrado:\n");
            printf("Nome: %s | Tipo: %s | Quantidade: %d\n",
                mochila[i].nome, mochila[i].tipo, mochila[i].quantidade);
            return;
        }
    }

    printf("Item nao encontrado!\n");
}