#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define TOTAL_TERRITORIOS 5

// Estrutura Territorio (mesma do Novato)
typedef struct {
    char nome[50];
    char corExercito[30];
    int tropas;
} Territorio;

// Função para cadastrar territórios
void cadastrarTerritorios(Territorio *mapa, int total) {
    for (int i = 0; i < total; i++) {
        printf("Territorio %d:\n", i + 1);

        printf("Nome: ");
        fgets(mapa[i].nome, sizeof(mapa[i].nome), stdin);
        mapa[i].nome[strcspn(mapa[i].nome, "\n")] = '\0';

        printf("Cor do exercito: ");
        fgets(mapa[i].corExercito, sizeof(mapa[i].corExercito), stdin);
        mapa[i].corExercito[strcspn(mapa[i].corExercito, "\n")] = '\0';

        printf("Numero de tropas: ");
        scanf("%d", &mapa[i].tropas);
        getchar(); // limpa buffer

        printf("\n");
    }
}

// Função para exibir o mapa
void exibirMapa(Territorio *mapa, int total) {
    printf("\n=== ESTADO ATUAL DO MAPA ===\n");
    for (int i = 0; i < total; i++) {
        printf("Territorio %d:\n", i + 1);
        printf("Nome: %s\n", mapa[i].nome);
        printf("Cor do Exercito: %s\n", mapa[i].corExercito);
        printf("Numero de Tropas: %d\n", mapa[i].tropas);
        printf("---------------------------\n");
    }
}

// Função que simula uma batalha entre dois territórios
void batalha(Territorio *atacante, Territorio *defensor) {
    int dadoAtq = rand() % 6 + 1; // dados de 1 a 6
    int dadoDef = rand() % 6 + 1;

    printf("\n=== BATALHA ===\n");
    printf("Atacante: %s (%d tropas) -> Dado: %d\n", atacante->nome, atacante->tropas, dadoAtq);
    printf("Defensor: %s (%d tropas) -> Dado: %d\n", defensor->nome, defensor->tropas, dadoDef);

    if (dadoAtq >= dadoDef) {
        // Atacante vence ou empate
        defensor->tropas -= 1;
        printf("%s vence a rodada!\n", atacante->nome);

        if (defensor->tropas <= 0) {
            printf("%s foi conquistado pelo %s!\n", defensor->nome, atacante->nome);
            // Transferir território: muda a cor do exército e deixa 1 tropa do atacante
            strcpy(defensor->corExercito, atacante->corExercito);
            defensor->tropas = 1;
        }
    } else {
        printf("%s defende com sucesso!\n", defensor->nome);
    }
}

int main() {
    srand(time(NULL)); // inicializa rand()

    // Alocação dinâmica
    Territorio *mapa = (Territorio*) calloc(TOTAL_TERRITORIOS, sizeof(Territorio));
    if (mapa == NULL) {
        printf("Erro de alocação de memória!\n");
        return 1;
    }

    printf("=== CADASTRO DE TERRITORIOS ===\n\n");
    cadastrarTerritorios(mapa, TOTAL_TERRITORIOS);
    exibirMapa(mapa, TOTAL_TERRITORIOS);

    char continuar = 's';
    while (continuar == 's') {
        int atq, def;

        printf("\nEscolha o territorio atacante (1-%d): ", TOTAL_TERRITORIOS);
        scanf("%d", &atq);
        printf("Escolha o territorio defensor (1-%d): ", TOTAL_TERRITORIOS);
        scanf("%d", &def);
        getchar(); // limpa buffer

        // Validação simples
        if (atq < 1 || atq > TOTAL_TERRITORIOS || def < 1 || def > TOTAL_TERRITORIOS || atq == def) {
            printf("Escolha inválida! Tente novamente.\n");
            continue;
        }

        batalha(&mapa[atq - 1], &mapa[def - 1]);
        exibirMapa(mapa, TOTAL_TERRITORIOS);

        printf("Deseja continuar batalhas? (s/n): ");
        scanf(" %c", &continuar);
        getchar();
    }

    free(mapa); // libera memória
    printf("Jogo encerrado!\n");

    return 0;
}
