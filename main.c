// war_missoes.c
// Compilar:  gcc -O2 -Wall war_missoes.c -o war_missoes
// Executar:  ./war_missoes
//
// Demonstração do sistema de missões estratégicas com:
// - vetor de missões
// - atribuição aleatória usando strcpy
// - armazenamento dinâmico da missão por jogador (malloc)
// - verificação simples ao final de cada turno
// - ataque com rolagem de dados (rand 1..6)
// - transferência de cor/metade das tropas ao conquistar
// - modularização, ponteiros, passagem por valor/ref e free()

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// ---------------------------- Estruturas ----------------------------

typedef struct {
    char nome[30];
    char cor[10];   // "azul", "vermelha", "neutra", etc.
    int tropas;
} Territorio;

typedef struct {
    char nome[30];
    char cor[10];
    char *missao;   // armazenada dinamicamente
} Jogador;

// ---------------------------- Protótipos ----------------------------

void exibirMapa(Territorio *mapa, int tamanho);
void atacar(Territorio *atacante, Territorio *defensor);
void atribuirMissao(char *destino, char *missoes[], int totalMissoes);
void exibirMissao(const char *nomeJogador, const char *missao);
int verificarMissao(char *missao, Territorio *mapa, int tamanho);
void liberarMemoria(Territorio *mapa, int tamanho, Jogador *jogs, int qtdJogadores);

// ---------------------------- Funções ----------------------------

// Mostra o estado atual do mapa (passagem por valor para leitura)
void exibirMapa(Territorio *mapa, int tamanho) {
    printf("\n=== MAPA ===\n");
    for (int i = 0; i < tamanho; i++) {
        printf("[%d] %-12s | cor: %-9s | tropas: %d\n",
               i, mapa[i].nome, mapa[i].cor, mapa[i].tropas);
    }
    printf("============\n");
}

// Simula um ataque entre dois territórios (passagem por referência)
void atacar(Territorio *atacante, Territorio *defensor) {
    // Validações básicas de ataque: precisa haver inimigo e tropas suficientes
    if (strcmp(atacante->cor, defensor->cor) == 0) {
        // mesmo dono/cor não pode atacar
        return;
    }
    if (atacante->tropas < 2) {
        // precisa ao menos 2 tropas para atacar (1 fica para ocupar)
        return;
    }

    int dadoAtacante = (rand() % 6) + 1; // 1..6
    int dadoDefensor = (rand() % 6) + 1; // 1..6

    // Resultado simples: maior valor vence (empate favorece o defensor)
    if (dadoAtacante > dadoDefensor) {
        // atacante vence: conquista o território
        int tropasParaMover = atacante->tropas / 2; // metade arredondando para baixo
        if (tropasParaMover < 1) tropasParaMover = 1;

        defensor->tropas = tropasParaMover;
        strcpy(defensor->cor, atacante->cor);

        // perde as tropas que foram movidas, mantendo pelo menos 1 no atacante
        atacante->tropas -= tropasParaMover;
        if (atacante->tropas < 1) atacante->tropas = 1;
    } else {
        // defensor resiste: atacante perde 1 tropa
        atacante->tropas -= 1;
        if (atacante->tropas < 1) atacante->tropas = 1;
    }
}

// Copia para destino uma missão aleatória escolhida do vetor
void atribuirMissao(char *destino, char *missoes[], int totalMissoes) {
    int idx = rand() % totalMissoes;
    strcpy(destino, missoes[idx]);
}

// Exibe a missão do jogador apenas quando chamada (no início)
void exibirMissao(const char *nomeJogador, const char *missao) {
    printf("\n== Missao de %s ==\n", nomeJogador);
    printf("%s\n", missao);
    printf("====================\n");
}

// Verifica se a missão (string) foi cumprida no estado atual do mapa.
// Retorna 1 se cumprida, 0 caso contrário.
int verificarMissao(char *missao, Territorio *mapa, int tamanho) {
    // Exemplos de verificações simples com base no texto da missão:
    if (strstr(missao, "vermelha")) {
        // "Eliminar todas as tropas da cor vermelha"
        int tropasVermelhas = 0;
        for (int i = 0; i < tamanho; i++) {
            if (strcmp(mapa[i].cor, "vermelha") == 0) {
                tropasVermelhas += mapa[i].tropas;
            }
        }
        return tropasVermelhas == 0;
    }
    if (strstr(missao, "azul")) {
        // "Eliminar todas as tropas da cor azul"
        int tropasAzuis = 0;
        for (int i = 0; i < tamanho; i++) {
            if (strcmp(mapa[i].cor, "azul") == 0) {
                tropasAzuis += mapa[i].tropas;
            }
        }
        return tropasAzuis == 0;
    }
    if (strstr(missao, "3 territorios neutros")) {
        // "Existirem no mapa pelo menos 3 territórios neutros"
        int neutros = 0;
        for (int i = 0; i < tamanho; i++) {
            if (strcmp(mapa[i].cor, "neutra") == 0) neutros++;
        }
        return neutros >= 3;
    }
    if (strstr(missao, "tropas no mapa < 10")) {
        // "Total de tropas no mapa ser inferior a 10"
        int total = 0;
        for (int i = 0; i < tamanho; i++) total += mapa[i].tropas;
        return total < 10;
    }
    if (strstr(missao, "territorio com 8+ tropas")) {
        // "Algum território possuir 8 ou mais tropas"
        for (int i = 0; i < tamanho; i++) {
            if (mapa[i].tropas >= 8) return 1;
        }
        return 0;
    }

    // Caso a missão não seja reconhecida, considere não cumprida
    return 0;
}

// Libera toda memória dinâmica (missões e, se necessário, o mapa)
void liberarMemoria(Territorio *mapa, int tamanho, Jogador *jogs, int qtdJogadores) {
    // (mapa alocado com calloc/malloc fora: se alocado dinamicamente, libere)
    if (mapa) free(mapa);

    // libera missão de cada jogador
    for (int i = 0; i < qtdJogadores; i++) {
        if (jogs[i].missao) free(jogs[i].missao);
    }
}

// ---------------------------- main ----------------------------

int main(void) {
    srand((unsigned)time(NULL));

    // === 1) Criação do vetor de missões (strings pré-definidas) ===
    char *missoes[] = {
        "Eliminar todas as tropas da cor vermelha",
        "Eliminar todas as tropas da cor azul",
        "Existirem no mapa pelo menos 3 territorios neutros",
        "Total de tropas no mapa < 10",
        "Algum territorio com 8+ tropas"
    };
    int totalMissoes = (int)(sizeof(missoes) / sizeof(missoes[0]));

    // === 2) Estrutura dos territórios e alocação dinâmica ===
    int TAM = 6;
    Territorio *mapa = (Territorio *)calloc(TAM, sizeof(Territorio));
    if (!mapa) {
        fprintf(stderr, "Falha ao alocar mapa.\n");
        return 1;
    }

    // Estado inicial simples (apenas para demonstração)
    strcpy(mapa[0].nome, "Norte");
    strcpy(mapa[0].cor,  "azul");
    mapa[0].tropas = 4;

    strcpy(mapa[1].nome, "Sul");
    strcpy(mapa[1].cor,  "vermelha");
    mapa[1].tropas = 3;

    strcpy(mapa[2].nome, "Leste");
    strcpy(mapa[2].cor,  "azul");
    mapa[2].tropas = 2;

    strcpy(mapa[3].nome, "Oeste");
    strcpy(mapa[3].cor,  "vermelha");
    mapa[3].tropas = 2;

    strcpy(mapa[4].nome, "Centro");
    strcpy(mapa[4].cor,  "neutra");
    mapa[4].tropas = 1;

    strcpy(mapa[5].nome, "Ilhas");
    strcpy(mapa[5].cor,  "neutra");
    mapa[5].tropas = 1;

    // === 3) Jogadores e armazenamento dinâmico das missões ===
    Jogador jogadores[2];
    strcpy(jogadores[0].nome, "Jogador 1");
    strcpy(jogadores[0].cor,  "azul");
    jogadores[0].missao = (char *)malloc(128);
    if (!jogadores[0].missao) { fprintf(stderr, "Falha ao alocar missão J1.\n"); free(mapa); return 1; }

    strcpy(jogadores[1].nome, "Jogador 2");
    strcpy(jogadores[1].cor,  "vermelha");
    jogadores[1].missao = (char *)malloc(128);
    if (!jogadores[1].missao) { fprintf(stderr, "Falha ao alocar missão J2.\n"); free(jogadores[0].missao); free(mapa); return 1; }

    // === 4) Sorteio de missões (usa strcpy internamente) ===
    atribuirMissao(jogadores[0].missao, missoes, totalMissoes);
    atribuirMissao(jogadores[1].missao, missoes, totalMissoes);

    // === 5) Exibir a missão uma única vez (interface intuitiva) ===
    exibirMissao(jogadores[0].nome, jogadores[0].missao);
    exibirMissao(jogadores[1].nome, jogadores[1].missao);

    // === 6) Loop simples de turnos com verificação silenciosa ===
    int turnoMax = 30;
    int vencedorIdx = -1;

    for (int turno = 1; turno <= turnoMax; turno++) {
        printf("\n--- Turno %d ---\n", turno);
        exibirMapa(mapa, TAM);

        // Escolhe aleatoriamente um atacante e um defensor válidos e ataca uma vez
        // (apenas para simulação; na sua versão, você pode pedir input do usuário)
        int idxAtacante = -1, idxDefensor = -1;
        // tenta algumas vezes achar um ataque válido
        for (int tent = 0; tent < 20; tent++) {
            int a = rand() % TAM;
            int d = rand() % TAM;
            if (a != d &&
                strcmp(mapa[a].cor, mapa[d].cor) != 0 &&
                mapa[a].tropas >= 2) {
                idxAtacante = a;
                idxDefensor = d;
                break;
            }
        }
        if (idxAtacante != -1 && idxDefensor != -1) {
            printf("Ataque: %s (%s,%d) => %s (%s,%d)\n",
                   mapa[idxAtacante].nome, mapa[idxAtacante].cor, mapa[idxAtacante].tropas,
                   mapa[idxDefensor].nome, mapa[idxDefensor].cor, mapa[idxDefensor].tropas);
            atacar(&mapa[idxAtacante], &mapa[idxDefensor]);
        } else {
            printf("Sem ataques válidos neste turno.\n");
        }

        // Verificação silenciosa das missões ao final do turno
        int j1Cumpriu = verificarMissao(jogadores[0].missao, mapa, TAM);
        int j2Cumpriu = verificarMissao(jogadores[1].missao, mapa, TAM);

        if (j1Cumpriu && j2Cumpriu) {
            printf("\n>>> Empate! Ambos cumpriram suas missoes no turno %d.\n", turno);
            vencedorIdx = -2; // código de empate
            break;
        } else if (j1Cumpriu) {
            printf("\n>>> %s cumpriu a missao no turno %d!\n", jogadores[0].nome, turno);
            vencedorIdx = 0;
            break;
        } else if (j2Cumpriu) {
            printf("\n>>> %s cumpriu a missao no turno %d!\n", jogadores[1].nome, turno);
            vencedorIdx = 1;
            break;
        }
    }

    if (vencedorIdx == -1) {
        printf("\nNinguem cumpriu a missao dentro de %d turnos.\n", 30);
    } else if (vencedorIdx == -2) {
        // já impresso como empate
    } else {
        printf("Vencedor: %s\n", jogadores[vencedorIdx].nome);
    }

    // === 7) Liberação de memória dinâmica ===
    liberarMemoria(mapa, TAM, jogadores, 2);

    return 0;
}
