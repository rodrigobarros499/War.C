#include <stdio.h>
#include <string.h>

#define TOTAL_TERRITORIOS 5

// Definição da estrutura Territorio
typedef struct {
    char nome[50];
    char corExercito[30];
    int tropas;
} Territorio;

int main() {
    Territorio mapa[TOTAL_TERRITORIOS];

    printf("=== CADASTRO DE TERRITORIOS ===\n\n");

    // Cadastro dos territórios
    for (int i = 0; i < TOTAL_TERRITORIOS; i++) {
        printf("Territorio %d:\n", i + 1);

        printf("Nome: ");
        fgets(mapa[i].nome, sizeof(mapa[i].nome), stdin);
        mapa[i].nome[strcspn(mapa[i].nome, "\n")] = '\0'; // remove \n

        printf("Cor do exercito: ");
        fgets(mapa[i].corExercito, sizeof(mapa[i].corExercito), stdin);
        mapa[i].corExercito[strcspn(mapa[i].corExercito, "\n")] = '\0';

        printf("Numero de tropas: ");
        scanf("%d", &mapa[i].tropas);
        getchar(); // limpa o buffer do ENTER

        printf("\n");
    }

    // Exibição dos territórios cadastrados
    printf("\n=== ESTADO ATUAL DO MAPA ===\n");
    for (int i = 0; i < TOTAL_TERRITORIOS; i++) {
        printf("Territorio %d:\n", i + 1);
        printf("Nome: %s\n", mapa[i].nome);
        printf("Cor do Exercito: %s\n", mapa[i].corExercito);
        printf("Numero de Tropas: %d\n", mapa[i].tropas);
        printf("---------------------------\n");
    }

    return 0;
}
