#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <time.h>

#define BONUS_INICIO 200
#define VALOR_ASSALTO 150
#define NIVEL_MAXIMO 5
#define CASA_PRISAO 10
#define CASA_VA_PARA_PRISAO 30
#define CASA_PENHA 35

typedef struct {
    int posicao;
    int saldo;
    int ativo;
} Jogador;

char cores[4][8] = {
    "\033[1;31m",
    "\033[1;34m",
    "\033[1;32m",
    "\033[1;33m"
};

int precoCasas[40] = {
    0, 220, 290, 360, 430, 500, 570, 640, 710, 780,
    0, 850, 920, 990, 1060, 1130, 1200, 1270, 1340, 1410,
    0, 1480, 1550, 1620, 1690, 1760, 1830, 1900, 1970, 2040,
    0, 2110, 2180, 2250, 2320, 2390, 2460, 2530, 2600, 2670
};

int aluguelCasas[40] = {
    0, 30, 40, 50, 60, 80, 90, 100, 110, 120,
    0, 130, 140, 150, 160, 170, 180, 190, 200, 210,
    0, 220, 230, 240, 250, 260, 270, 280, 300, 310,
    0, 320, 330, 340, 350, 360, 370, 380, 390, 400
};

char nomeCasas[40][35] = {
    "INICIO",
    "Itaborai",
    "Centro - RO",
    "Copacabana",
    "Costazul",
    "Sao Goncalo",
    "Marica",
    "Ancora",
    "Cabo Frio",
    "Ipanema",
    "PRISAO / VISITANDO",
    "Jardim Leal",
    "Xerem",
    "Leblon",
    "Niteroi",
    "Campos Eliseos",
    "Barra da Tijuca",
    "Sarapui",
    "Botafogo",
    "25 de Agosto",
    "ESTACIONAMENTO",
    "Itaperuna",
    "Flamengo",
    "Vila Sao Luis",
    "Lapa",
    "Parque Lafaiete",
    "Maracana",
    "Gramacho",
    "Ilha do Governador",
    "Centro Caxias",
    "VA PARA A PRISAO",
    "Recreio",
    "Jacarepagua",
    "Tijuca",
    "Meier",
    "Penha",
    "Madureira",
    "Duque de Caxias",
    "Unamar",
    "Macuco"
};

void limparTela();
void definirCor(int jogador);
void limparCor();
int lerOpcao();
void esperarEnter(char mensagem[]);
void montarTabuleiro(int tabuleiroPos[11][11]);
void mostrarTitulo();
void mostrarMenu();
void mostrarComoJogar();
void mostrarSobre();
void desenharTabuleiro(int tabuleiroPos[11][11], Jogador jogadores[], int dono[], int nivelConstrucao[]);
void mostrarPlacar(Jogador jogadores[]);
void desenharTela(int tabuleiroPos[11][11], Jogador jogadores[], int dono[], int nivelConstrucao[]);
void iniciarPartida(Jogador jogadores[], int dono[], int nivelConstrucao[]);
int rolarDado();
int calcularAluguel(int casa, int nivel);
int calcularCustoMelhoria(int casa);
int sofrerAssalto(Jogador jogadores[], int jogador);
void declararFalencia(Jogador jogadores[], int jogador, int dono[], int nivelConstrucao[]);
void oferecerCompra(Jogador jogadores[], int jogador, int casa, int dono[]);
int cobrarAluguel(Jogador jogadores[], int jogador, int casa, int dono[], int nivelConstrucao[]);
void oferecerMelhoria(Jogador jogadores[], int jogador, int casa, int nivelConstrucao[]);
int tratarCasa(Jogador jogadores[], int jogador, int casa, int dono[], int nivelConstrucao[]);
int contarAtivos(Jogador jogadores[]);
int primeiroAtivo(Jogador jogadores[]);
int proximoJogador(Jogador jogadores[], int atual);
void mostrarFimDeJogo(Jogador jogadores[], int vencedor);
void jogarPartida(int tabuleiroPos[11][11]);

int main() {
    int opcao;
    int continuar;
    int tabuleiroPos[11][11];

    setlocale(LC_ALL, "Portuguese");
    srand((unsigned int) time(NULL));

    montarTabuleiro(tabuleiroPos);
    continuar = 1;

    while (continuar == 1) {
        mostrarMenu();
        opcao = lerOpcao();

        if (opcao == 1) {
            jogarPartida(tabuleiroPos);
        } else if (opcao == 2) {
            mostrarComoJogar();
        } else if (opcao == 3) {
            mostrarSobre();
        } else if (opcao == 4) {
            limparTela();
            printf("Obrigado por jogar! Até a próxima.\n");
            continuar = 0;
        } else {
            esperarEnter("Opção inválida! Pressione ENTER para tentar de novo...");
        }
    }

    return 0;
}

void limparTela() {
    system("cls");
}

void definirCor(int jogador) {
    printf("%s", cores[jogador]);
}

void limparCor() {
    printf("\033[0m");
}

int lerOpcao() {
    int opcao;
    int c;

    if (scanf("%d", &opcao) != 1) {
        opcao = -1;
    }

    c = getchar();
    while (c != '\n' && c != EOF) {
        c = getchar();
    }

    return opcao;
}

void esperarEnter(char mensagem[]) {
    printf("\n");
    printf("%s", mensagem);
    getchar();
}

void montarTabuleiro(int tabuleiroPos[11][11]) {
    int linha, coluna;

    for (linha = 0; linha <= 10; linha++) {
        for (coluna = 0; coluna <= 10; coluna++) {
            if (linha == 10) {
                tabuleiroPos[linha][coluna] = 10 - coluna;
            } else if (coluna == 0) {
                tabuleiroPos[linha][coluna] = 20 - linha;
            } else if (linha == 0) {
                tabuleiroPos[linha][coluna] = 20 + coluna;
            } else if (coluna == 10) {
                tabuleiroPos[linha][coluna] = 30 + linha;
            } else {
                tabuleiroPos[linha][coluna] = -1;
            }
        }
    }
}

void mostrarTitulo() {
    printf("===================================================\n");
    printf("      BANCO IMOBILIÁRIO RJ - MONITORIA PROG 1\n");
    printf("===================================================\n");
}

void mostrarMenu() {
    limparTela();
    mostrarTitulo();
    printf("\n");
    printf("   Compre bairros, cobre aluguel e arruíne\n");
    printf("   seus amigos. Qualquer semelhança com o\n");
    printf("   Banco Imobiliário é mera coincidência.\n");
    printf("\n");
    printf("---------------------------------------------------\n");
    printf("   1 - Jogar\n");
    printf("   2 - Como jogar\n");
    printf("   3 - Sobre o jogo\n");
    printf("   4 - Sair\n");
    printf("---------------------------------------------------\n");
    printf("\n");
    printf("Escolha uma opção: ");
}

void mostrarComoJogar() {
    limparTela();
    printf("===================================================\n");
    printf("   COMO JOGAR\n");
    printf("===================================================\n");
    printf("\n");
    printf("O tabuleiro tem 40 casas numeradas, no mesmo formato\n");
    printf("do Monopoly, passando por Rio das Ostras, Itaboraí,\n");
    printf("Itaperuna, Duque de Caxias e outros lugares do Rio.\n");
    printf("\n");
    printf("São 4 jogadores (peças 1, 2, 3 e 4), cada um com\n");
    printf("uma cor: vermelho, azul, verde e amarelo. Cada um\n");
    printf("começa com R$ 4000 e na casa INÍCIO. Na sua vez, o\n");
    printf("jogador joga dois dados e avança pelo tabuleiro de\n");
    printf("acordo com a soma tirada.\n");
    printf("\n");
    printf("Toda vez que um jogador passa ou cai no INÍCIO,\n");
    printf("recebe um bônus em dinheiro. Cada casa também mostra\n");
    printf("seu nível de construção (N0 a N%d).\n", NIVEL_MAXIMO);
    printf("\n");
    printf("Casas mais próximas do fim do tabuleiro custam mais\n");
    printf("caro e têm aluguéis mais altos, assim como no jogo\n");
    printf("original. Ao cair numa propriedade livre, o jogador\n");
    printf("pode comprá-la. Ao cair numa propriedade de outro\n");
    printf("jogador, paga aluguel a ele automaticamente.\n");
    printf("\n");
    printf("Ao cair numa propriedade sua, o jogador pode pagar\n");
    printf("para melhorá-la: cada melhoria sobe um nível (até\n");
    printf("N%d), custa metade do preço da propriedade e deixa\n", NIVEL_MAXIMO);
    printf("o aluguel dela mais caro.\n");
    printf("\n");
    printf("Se tirar dupla nos dados, o jogador joga de novo.\n");
    printf("Mas cuidado: três duplas seguidas mandam ele direto\n");
    printf("para a prisão. Cair na casa \"VÁ PARA A PRISÃO\"\n");
    printf("também manda para lá na hora, sem passar pelo\n");
    printf("INÍCIO (ou seja, sem ganhar o bônus).\n");
    printf("\n");
    printf("Quem não tiver dinheiro para pagar um aluguel vai à\n");
    printf("falência: sai da partida e suas propriedades voltam\n");
    printf("para o banco. Vence o último jogador que restar.\n");
    printf("\n");
    printf("A qualquer momento é possível fechar a partida e\n");
    printf("voltar ao menu principal.\n");
    esperarEnter("Pressione ENTER para voltar ao menu...");
}

void mostrarSobre() {
    limparTela();
    printf("===================================================\n");
    printf("   SOBRE O JOGO\n");
    printf("===================================================\n");
    printf("\n");
    printf("Jogo desenvolvido para a matéria de Programação 1\n");
    printf("do curso de Ciência da Computação, com tema baseado\n");
    printf("em locais do Rio de Janeiro.\n");
    esperarEnter("Pressione ENTER para voltar ao menu...");
}

void desenharTabuleiro(int tabuleiroPos[11][11], Jogador jogadores[], int dono[], int nivelConstrucao[]) {
    int linha, coluna, r, p, pos;

    for (linha = 0; linha <= 10; linha++) {
        for (r = 0; r < 4; r++) {
            for (coluna = 0; coluna <= 10; coluna++) {
                pos = tabuleiroPos[linha][coluna];

                if (pos == -1) {
                    printf("         ");
                } else if (r == 0 || r == 3) {
                    printf("+-------+");
                } else if (r == 1) {
                    printf("|%2d  ", pos);
                    if (dono[pos] != -1) {
                        definirCor(dono[pos]);
                    }
                    printf("N%d", nivelConstrucao[pos]);
                    if (dono[pos] != -1) {
                        limparCor();
                    }
                    printf(" |");
                } else {
                    printf("|");
                    for (p = 0; p < 4; p++) {
                        if (p > 0) {
                            printf(" ");
                        }
                        if (jogadores[p].posicao == pos) {
                            definirCor(p);
                            printf("%d", p + 1);
                            limparCor();
                        } else {
                            printf(".");
                        }
                    }
                    printf("|");
                }
            }
            printf("\n");
        }
    }
}

void mostrarPlacar(Jogador jogadores[]) {
    int p;

    printf("\n");
    printf("---------------------------------------------------\n");

    for (p = 0; p < 4; p++) {
        definirCor(p);
        if (jogadores[p].ativo == 1) {
            printf("Jogador %d (peça %d) - %s - Saldo: R$ %d", p + 1, p + 1, nomeCasas[jogadores[p].posicao], jogadores[p].saldo);
        } else {
            printf("Jogador %d (peça %d) - FALIDO", p + 1, p + 1);
        }
        limparCor();
        printf("\n");
    }

    printf("---------------------------------------------------\n");
}

void desenharTela(int tabuleiroPos[11][11], Jogador jogadores[], int dono[], int nivelConstrucao[]) {
    limparTela();
    mostrarTitulo();
    printf("Peça 1 = \033[1;31mVermelho\033[0m   Peça 2 = \033[1;34mAzul\033[0m   Peça 3 = \033[1;32mVerde\033[0m   Peça 4 = \033[1;33mAmarelo\033[0m\n");
    printf("Nível de construção: N0 (vazio) até N%d (hotel)\n", NIVEL_MAXIMO);
    printf("\n");
    desenharTabuleiro(tabuleiroPos, jogadores, dono, nivelConstrucao);
    mostrarPlacar(jogadores);
}

void iniciarPartida(Jogador jogadores[], int dono[], int nivelConstrucao[]) {
    int i;

    for (i = 0; i < 4; i++) {
        jogadores[i].posicao = 0;
        jogadores[i].saldo = 4000;
        jogadores[i].ativo = 1;
    }

    for (i = 0; i < 40; i++) {
        dono[i] = -1;
        nivelConstrucao[i] = 0;
    }
}

int rolarDado() {
    return rand() % 6 + 1;
}

int calcularAluguel(int casa, int nivel) {
    return aluguelCasas[casa] * (nivel + 1);
}

int calcularCustoMelhoria(int casa) {
    return precoCasas[casa] / 2;
}

int sofrerAssalto(Jogador jogadores[], int jogador) {
    int perda = 0;

    if (jogadores[jogador].saldo > 0 && rand() % 100 < 10) {
        perda = VALOR_ASSALTO;
        if (jogadores[jogador].saldo < VALOR_ASSALTO) {
            perda = jogadores[jogador].saldo;
        }
        jogadores[jogador].saldo = jogadores[jogador].saldo - perda;
    }

    return perda;
}

void declararFalencia(Jogador jogadores[], int jogador, int dono[], int nivelConstrucao[]) {
    int i;

    jogadores[jogador].ativo = 0;
    jogadores[jogador].posicao = -1;
    jogadores[jogador].saldo = 0;

    for (i = 0; i < 40; i++) {
        if (dono[i] == jogador) {
            dono[i] = -1;
            nivelConstrucao[i] = 0;
        }
    }
}

void oferecerCompra(Jogador jogadores[], int jogador, int casa, int dono[]) {
    int opcao;

    printf("\n");
    printf("Propriedade livre! Preço: R$ %d - Aluguel: R$ %d\n", precoCasas[casa], aluguelCasas[casa]);

    if (jogadores[jogador].saldo >= precoCasas[casa]) {
        printf("1 - Comprar\n");
        printf("2 - Não comprar\n");
        printf("Escolha uma opção: ");
        opcao = lerOpcao();

        if (opcao == 1) {
            jogadores[jogador].saldo = jogadores[jogador].saldo - precoCasas[casa];
            dono[casa] = jogador;
            printf("Jogador %d comprou %s!\n", jogador + 1, nomeCasas[casa]);
        }
    } else {
        printf("Saldo insuficiente para comprar esta propriedade.\n");
    }
}

int cobrarAluguel(Jogador jogadores[], int jogador, int casa, int dono[], int nivelConstrucao[]) {
    int aluguel = calcularAluguel(casa, nivelConstrucao[casa]);
    int proprietario = dono[casa];

    printf("\n");
    printf("Propriedade do Jogador %d (nível N%d)! Aluguel: R$ %d\n", proprietario + 1, nivelConstrucao[casa], aluguel);

    if (jogadores[jogador].saldo >= aluguel) {
        jogadores[jogador].saldo = jogadores[jogador].saldo - aluguel;
        jogadores[proprietario].saldo = jogadores[proprietario].saldo + aluguel;
        printf("Você pagou R$ %d de aluguel.\n", aluguel);
        return 0;
    }

    jogadores[proprietario].saldo = jogadores[proprietario].saldo + jogadores[jogador].saldo;
    printf("Você não tem dinheiro para pagar o aluguel e faliu!\n");
    printf("O que restava do seu saldo foi para o Jogador %d.\n", proprietario + 1);
    declararFalencia(jogadores, jogador, dono, nivelConstrucao);
    printf("Suas propriedades voltaram para o banco.\n");

    return 1;
}

void oferecerMelhoria(Jogador jogadores[], int jogador, int casa, int nivelConstrucao[]) {
    int opcao;
    int custo = calcularCustoMelhoria(casa);

    printf("\n");
    printf("Você já é dono desta propriedade (nível N%d).\n", nivelConstrucao[casa]);

    if (nivelConstrucao[casa] >= NIVEL_MAXIMO) {
        printf("Ela já está no nível máximo (N%d).\n", NIVEL_MAXIMO);
    } else if (jogadores[jogador].saldo < custo) {
        printf("Saldo insuficiente para melhorar (custa R$ %d).\n", custo);
    } else {
        printf("Melhorar para N%d custa R$ %d. O aluguel passa de R$ %d para R$ %d.\n", nivelConstrucao[casa] + 1, custo, calcularAluguel(casa, nivelConstrucao[casa]), calcularAluguel(casa, nivelConstrucao[casa] + 1));
        printf("1 - Melhorar\n");
        printf("2 - Não melhorar\n");
        printf("Escolha uma opção: ");
        opcao = lerOpcao();

        if (opcao == 1) {
            jogadores[jogador].saldo = jogadores[jogador].saldo - custo;
            nivelConstrucao[casa] = nivelConstrucao[casa] + 1;
            printf("%s agora está no nível N%d!\n", nomeCasas[casa], nivelConstrucao[casa]);
        }
    }
}

int tratarCasa(Jogador jogadores[], int jogador, int casa, int dono[], int nivelConstrucao[]) {
    int faliu = 0;

    if (dono[casa] == -1) {
        oferecerCompra(jogadores, jogador, casa, dono);
    } else if (dono[casa] != jogador) {
        faliu = cobrarAluguel(jogadores, jogador, casa, dono, nivelConstrucao);
    } else {
        oferecerMelhoria(jogadores, jogador, casa, nivelConstrucao);
    }

    return faliu;
}

int contarAtivos(Jogador jogadores[]) {
    int i;
    int total = 0;

    for (i = 0; i < 4; i++) {
        if (jogadores[i].ativo == 1) {
            total = total + 1;
        }
    }

    return total;
}

int primeiroAtivo(Jogador jogadores[]) {
    int i = 0;

    while (jogadores[i].ativo == 0) {
        i = i + 1;
    }

    return i;
}

int proximoJogador(Jogador jogadores[], int atual) {
    int proximo = (atual + 1) % 4;

    while (jogadores[proximo].ativo == 0) {
        proximo = (proximo + 1) % 4;
    }

    return proximo;
}

void mostrarFimDeJogo(Jogador jogadores[], int vencedor) {
    limparTela();
    printf("===================================================\n");
    printf("                   FIM DE JOGO\n");
    printf("===================================================\n");
    printf("\n");
    definirCor(vencedor);
    printf("   O Jogador %d (peça %d) venceu a partida!", vencedor + 1, vencedor + 1);
    limparCor();
    printf("\n");
    printf("   Saldo final: R$ %d\n", jogadores[vencedor].saldo);
    printf("\n");
    printf("   Todos os outros jogadores faliram.\n");
    esperarEnter("Pressione ENTER para voltar ao menu...");
}

void jogarPartida(int tabuleiroPos[11][11]) {
    Jogador jogadores[4];
    int dono[40];
    int nivelConstrucao[40];
    int jogadorAtual = 0;
    int duplasConsecutivas = 0;
    int rodando = 1;
    int opcao;
    int dado1, dado2, total;
    int posicaoAntiga, novaPosicao;
    int indoParaPrisao, foiTresDuplas, foiBonusInicio, foiCasaPrisao;
    int perdaAssalto, faliu;

    iniciarPartida(jogadores, dono, nivelConstrucao);

    while (rodando == 1) {
        desenharTela(tabuleiroPos, jogadores, dono, nivelConstrucao);
        printf("Vez do Jogador %d\n", jogadorAtual + 1);
        printf("\n");
        printf("1 - Jogar os dados\n");
        printf("2 - Fechar o jogo e voltar ao menu principal\n");
        printf("\n");
        printf("Escolha uma opção: ");
        opcao = lerOpcao();

        if (opcao == 1) {
            dado1 = rolarDado();
            dado2 = rolarDado();
            total = dado1 + dado2;
            indoParaPrisao = 0;
            foiTresDuplas = 0;
            foiBonusInicio = 0;
            foiCasaPrisao = 0;
            perdaAssalto = 0;
            faliu = 0;
            novaPosicao = jogadores[jogadorAtual].posicao;

            if (dado1 == dado2) {
                duplasConsecutivas = duplasConsecutivas + 1;
            }

            if (duplasConsecutivas == 3) {
                foiTresDuplas = 1;
                jogadores[jogadorAtual].posicao = CASA_PRISAO;
                indoParaPrisao = 1;
            } else {
                posicaoAntiga = jogadores[jogadorAtual].posicao;
                novaPosicao = (posicaoAntiga + total) % 40;
                jogadores[jogadorAtual].posicao = novaPosicao;

                if (posicaoAntiga + total >= 40) {
                    jogadores[jogadorAtual].saldo = jogadores[jogadorAtual].saldo + BONUS_INICIO;
                    foiBonusInicio = 1;
                }

                if (novaPosicao == CASA_PENHA) {
                    perdaAssalto = sofrerAssalto(jogadores, jogadorAtual);
                }

                if (novaPosicao == CASA_VA_PARA_PRISAO) {
                    foiCasaPrisao = 1;
                    jogadores[jogadorAtual].posicao = CASA_PRISAO;
                    indoParaPrisao = 1;
                }
            }

            desenharTela(tabuleiroPos, jogadores, dono, nivelConstrucao);
            printf("\n");
            printf("Jogador %d tirou %d e %d (total %d)\n", jogadorAtual + 1, dado1, dado2, total);

            if (foiTresDuplas == 1) {
                printf("Três duplas seguidas! Foi direto para a prisão.\n");
            } else {
                printf("Nova posição: %s\n", nomeCasas[novaPosicao]);

                if (perdaAssalto > 0) {
                    printf("Você parou na Penha e foi assaltado na favela do Quitungo! Perdeu R$ %d.\n", perdaAssalto);
                }

                if (foiBonusInicio == 1) {
                    printf("Passou pelo INÍCIO! Ganhou R$ %d\n", BONUS_INICIO);
                }

                if (foiCasaPrisao == 1) {
                    printf("Caiu em VÁ PARA A PRISÃO! Foi enviado para a prisão.\n");
                } else if (precoCasas[novaPosicao] > 0) {
                    faliu = tratarCasa(jogadores, jogadorAtual, novaPosicao, dono, nivelConstrucao);
                }
            }

            if (faliu == 0 && indoParaPrisao == 0 && dado1 == dado2) {
                printf("\n");
                printf("Tirou dupla! Jogue novamente.\n");
            }

            esperarEnter("Pressione ENTER para continuar...");

            if (contarAtivos(jogadores) == 1) {
                mostrarFimDeJogo(jogadores, primeiroAtivo(jogadores));
                rodando = 0;
            } else if (faliu == 1 || indoParaPrisao == 1 || dado1 != dado2) {
                jogadorAtual = proximoJogador(jogadores, jogadorAtual);
                duplasConsecutivas = 0;
            }
        } else if (opcao == 2) {
            rodando = 0;
        } else {
            esperarEnter("Opção inválida! Pressione ENTER para tentar de novo...");
        }
    }
}
