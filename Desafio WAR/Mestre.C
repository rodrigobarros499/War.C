#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define TOTAL_TERRITORIOS 5
#define MISSORANDOM 2

typedef struct {
    char nome[50];
    char corExercito[30];
    int tropas;
} Territorio;

// Função para inicializar automaticamente os territórios
void inicializarTerritorios(Territorio *mapa, int total) {
    const char *nomes[TOTAL_TERRITORIOS] = {"Norte", "Sul", "Leste", "Oeste", "Central"};
    const char *cores[TOTAL_TERRITORIOS] = {"Vermelho", "Azul", "Verde", "Amarelo", "Roxo"};
    int tropasIni[TOTAL_TERRITORIOS] = {5, 5, 5, 5, 5};

    for(int i = 0; i < total; i++){
        strcpy(mapa[i].nome, nomes[i]);
        strcpy(mapa[i].corExercito, cores[i]);
        mapa[i].tropas = tropasIni[i];
    }
}

// Exibe o mapa atual
void exibirMapa(const Territorio *mapa, int total) {
    printf("\n=== ESTADO ATUAL DO MAPA ===\n");
    for (int i = 0; i < total; i++) {
        printf("Territorio %d: %s | Exército: %s | Tropas: %d\n", 
            i+1, mapa[i].nome, mapa[i].corExercito, mapa[i].tropas);
    }
    printf("---------------------------\n");
}

// Função de batalha
void batalha(Territorio *atacante, Territorio *defensor) {
    int dadoAtq = rand() % 6 + 1;
    int dadoDef = rand() % 6 + 1;

    printf("\n=== BATALHA ===\n");
    printf("%s (%d tropas) -> Dado: %d\n", atacante->nome, atacante->tropas, dadoAtq);
    printf("%s (%d tropas) -> Dado: %d\n", defensor->nome, defensor->tropas, dadoDef);

    if (dadoAtq >= dadoDef) {
        defensor->tropas -= 1;
        printf("%s vence a rodada!\n", atacante->nome);
        if (defensor->tropas <= 0) {
            printf("%s foi conquistado por %s!\n", defensor->nome, atacante->nome);
            strcpy(defensor->corExercito, atacante->corExercito);
            defensor->tropas = 1;
        }
    } else {
        printf("%s defende com sucesso!\n", defensor->nome);
    }
}

// Função para escolher territórios e atacar
void realizarAtaque(Territorio *mapa, int total) {
    int atq, def;
    printf("\nEscolha o territorio atacante (1-%d): ", total);
    while (scanf("%d", &atq) != 1 || atq < 1 || atq > total) {
        printf("Escolha invalida. Digite um numero entre 1 e %d: ", total);
        while(getchar() != '\n');
    }
    printf("Escolha o territorio defensor (1-%d): ", total);
    while (scanf("%d", &def) != 1 || def < 1 || def > total || def == atq) {
        printf("Escolha invalida. Digite um numero valido: ");
        while(getchar() != '\n');
    }
    while(getchar() != '\n');

    batalha(&mapa[atq - 1], &mapa[def - 1]);
}

// Verifica missão aleatória
void verificarMissao(const Territorio *mapa, int total, int missao) {
    switch(missao) {
        case 0: // Destruir exército Verde
            for(int i=0;i<total;i++){
                if(strcmp(mapa[i].corExercito,"Verde")==0 && mapa[i].tropas>0){
                    printf("\nMissão não concluída! Ainda há exército Verde.\n");
                    return;
                }
            }
            printf("\nParabéns! Missão concluída: Destruir exército Verde!\n");
            break;
        case 1: // Conquistar 3 territórios
            {
                int conquistados = 0;
                for(int i=0;i<total;i++){
                    if(strcmp(mapa[i].corExercito,"Vermelho")==0) // Exemplo: jogador vermelho
                        conquistados++;
                }
                if(conquistados >=3)
                    printf("\nParabéns! Missão concluída: Conquistar 3 territórios!\n");
                else
                    printf("\nMissão não concluída! Conquistados %d/3\n", conquistados);
            }
            break;
    }
}

// Função principal do menu
void menu(Territorio *mapa, int total) {
    char opcao;
    int missao = rand() % MISSORANDOM; // sorteia missão
    do {
        printf("\n=== MENU ===\n");
        printf("1 - Atacar\n2 - Verificar Missao\n0 - Sair\nEscolha: ");
        scanf(" %c", &opcao);
        while(getchar() != '\n');

        switch(opcao){
            case '1':
                realizarAtaque(mapa, total);
                exibirMapa(mapa, total);
                break;
            case '2':
                verificarMissao(mapa, total, missao);
                break;
            case '0':
                printf("Saindo do jogo...\n");
                break;
            default:
                printf("Opcao invalida!\n");
        }
    } while(opcao != '0');
}

int main() {
    srand(time(NULL));

    Territorio *mapa = (Territorio*) calloc(TOTAL_TERRITORIOS, sizeof(Territorio));
    if(!mapa){
        printf("Erro de alocacao!\n");
        return 1;
    }

    printf("=== WAR MESTRE ===\n");
    inicializarTerritorios(mapa, TOTAL_TERRITORIOS);
    exibirMapa(mapa, TOTAL_TERRITORIOS);

    menu(mapa, TOTAL_TERRITORIOS);

    free(mapa);
    printf("Jogo encerrado!\n");
    return 0;
}
