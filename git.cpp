#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <locale.h>

typedef struct {
    char nome[50];
    int codigo;
    float preco;
} Produto;

void limpaBuffer();
void ler_string(char *str, int tamanho);
int tamanho(FILE *arq);
void cadastrar(FILE *arq);
void consultar(FILE *arq);

void limpaBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}

void ler_string(char *str, int tamanho) {
    fgets(str, tamanho, stdin);
    str[strcspn(str, "\n")] = '\0';
}

int tamanho(FILE *arq) {
    fseek(arq, 0, SEEK_END);
    long bytes = ftell(arq);
    return bytes / sizeof(Produto);
}

void cadastrar(FILE *arq) {
    Produto p;

    printf("\n--- CADASTRAR PRODUTO AGRÍCOLA ---\n");

    printf("Nome do produto: ");
    ler_string(p.nome, 50);

    printf("Código do produto (int): ");
    scanf("%d", &p.codigo);
    limpaBuffer();

    printf("Preço (float): ");
    scanf("%f", &p.preco);
    limpaBuffer();

    fseek(arq, 0, SEEK_END);
    fwrite(&p, sizeof(Produto), 1, arq);

    printf("\nProduto cadastrado com sucesso!\n");
}

void consultar(FILE *arq) {
    int pos;
    Produto p;

    printf("\n--- CONSULTAR PRODUTO ---\n");
    printf("Informe o índice (posição): ");
    scanf("%d", &pos);
    limpaBuffer();

    int total = tamanho(arq);

    if (pos < 0 || pos >= total) {
        printf("\nPosição inválida! Total de registros: %d\n", total);
        return;
    }

    fseek(arq, pos * sizeof(Produto), SEEK_SET);
    fread(&p, sizeof(Produto), 1, arq);

    printf("\n--- DADOS DO PRODUTO ---\n");
    printf("Nome:  %s\n", p.nome);
    printf("Código: %d\n", p.codigo);
    printf("Preço: %.2f\n", p.preco);
}

int main() {
    setlocale(LC_ALL, "Portuguese");

    FILE *arq = fopen("produtos.bin", "r+b");
    if (arq == NULL) {
        arq = fopen("produtos.bin", "w+b");
        if (arq == NULL) {
            printf("Erro ao abrir o arquivo!\n");
            return 1;
        }
    }

    int opcao;

    do {
        printf("\n====== SISTEMA AGRÍCOLA ======\n");
        printf("1 - Cadastrar produto\n");
        printf("2 - Consultar produto por índice\n");
        printf("3 - Mostrar quantidade de produtos\n");
        printf("0 - Sair\n");
        printf("Escolha: ");
        scanf("%d", &opcao);
        limpaBuffer();

        switch (opcao) {
            case 1:
                cadastrar(arq);
                break;

            case 2:
                consultar(arq);
                break;

            case 3:
                printf("\nTotal de produtos cadastrados: %d\n", tamanho(arq));
                break;

            case 0:
                printf("\nEncerrando...\n");
                break;

            default:
                printf("\nOpção inválida!\n");
        }

    } while (opcao != 0);

    fclose(arq);
    return 0;
}

