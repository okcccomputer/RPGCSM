#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "rpgstructs.h"
#include "rpgfunc.h"

int main (){

    Jogador *jogador = NULL;
    Personagem *personagem = NULL;
    Sessao *sessao = NULL;

    int qtdJogadores = 0, qtdPersonagens = 0, qtdSessoes = 0;
    int capJogadores = BLOCO, capPersonagens = BLOCO, capSessoes = BLOCO;

    char ID[22];
    int numero, pos;
    int opcao;

    // alocacao inicial dos 3 vetores dinamicos
    jogador = (Jogador *) malloc(capJogadores * sizeof(Jogador));
    personagem = (Personagem *) malloc(capPersonagens * sizeof(Personagem));
    sessao = (Sessao *) malloc(capSessoes * sizeof(Sessao));

    if (jogador == NULL || personagem == NULL || sessao == NULL) {
        printf("Erro: memoria insuficiente para iniciar o sistema!\n");
        free(jogador);
        free(personagem);
        free(sessao);
        exit(1);
    }

    do {
        exibirMenu();
        scanf("%d", &opcao);
        limparBuffer();

        switch (opcao) {

            case 1: {
                Jogador novo;
                lerDadosJogador(&novo, 1);

                if (cadastrarJogador(&jogador, &qtdJogadores, &capJogadores, novo)) {
                    printf("Jogador cadastrado com sucesso!\n\n");
                } else {
                    printf("Nao foi possivel cadastrar o jogador (ID ou e-mail ja existe ou erro de memoria).\n");
                }
                break;
            }

            case 2: {
                Personagem novo;
                lerDadosPersonagem(&novo, 1);

                if (cadastrarPersonagem(&personagem, &qtdPersonagens, &capPersonagens, novo)) {
                    printf("Personagem cadastrado com sucesso!\n");
                } else {
                    printf("Nao foi possivel cadastrar o personagem. ID ja existe ou erro de memoria.\n");
                }
                break;
            }

            case 3: {
                Sessao nova;
                lerDadosSessao(&nova, 1);

                if (cadastrarSessao(&sessao, &qtdSessoes, &capSessoes, nova, jogador, qtdJogadores, personagem, qtdPersonagens)) {
                    printf("Sessao cadastrada com sucesso!\n");
                } else {
                    printf("Nao foi possivel cadastrar a sessao .Sessao duplicada, referencias invalidas ou dados incorretos.\n");
                }
                break;
            }

            case 4:
                printf("ID do jogador: ");
                lerTexto(ID, 22);
                pos = buscarJogador(jogador, qtdJogadores, ID);
                if (pos != -1) {
                    printf("\nJogador encontrado:\n");
                    mostrarJogador(jogador[pos]);
                } else {
                    printf("Jogador nao encontrado.\n");
                }
                break;

            case 5:
                listarJogadores(jogador, qtdJogadores);
                break;

            case 6:
                printf("ID do personagem: ");
                lerTexto(ID, 22);
                pos = buscarPersonagem(personagem, qtdPersonagens, ID);
                if (pos != -1) {
                    printf("\nPersonagem encontrado:\n");
                    mostrarPersonagem(personagem[pos]);
                } else {
                    printf("Personagem nao encontrado.\n");
                }
                break;

            case 7:
                listarPersonagens(personagem, qtdPersonagens);
                break;

            case 8:
                printf("Numero da sessao: ");
                scanf("%d", &numero);
                limparBuffer();
                pos = buscarSessao(sessao, qtdSessoes, numero);
                if (pos != -1) {
                    printf("\nSessao encontrada:\n");
                    mostrarSessao(sessao[pos]);
                } else {
                    printf("Sessao nao encontrada.\n");
                }
                break;

            case 9:
                listarSessoes(sessao, qtdSessoes);
                break;

            case 10: {
                Jogador atualizado;

                printf("ID do jogador a alterar: ");
                lerTexto(ID, 22);
                if (buscarJogador(jogador, qtdJogadores, ID) == -1) {
                    printf("Jogador nao encontrado.\n");
                } else {
                    lerDadosJogador(&atualizado, 0);
                    if (alterarJogador(jogador, qtdJogadores, ID, atualizado)) {
                        printf("Jogador alterado com sucesso!\n");
                    } else {
                        printf("Nao foi possivel alterar o jogador.\n");
                    }
                }
                break;
            }

            case 11:
                printf("ID do jogador a excluir: ");
                lerTexto(ID, 22);
                if (excluirJogador(&jogador, &qtdJogadores, &capJogadores, ID, sessao, qtdSessoes)) {
                    printf("Jogador excluido com sucesso!\n");
                } else {
                    printf("Jogador nao encontrado.\n");
                }
                break;

            case 12: {
                Personagem atualizado;

                printf("ID do personagem a alterar: ");
                lerTexto(ID, 22);
                if (buscarPersonagem(personagem, qtdPersonagens, ID) == -1) {
                    printf("Personagem nao encontrado.\n");
                } else {
                    lerDadosPersonagem(&atualizado, 0);
                    if (alterarPersonagem(personagem, qtdPersonagens, ID, atualizado)) {
                        printf("Personagem alterado com sucesso!\n");
                    } else {
                        printf("Nao foi possivel alterar o personagem.\n");
                    }
                }
                break;
            }

            case 13:
                printf("ID do personagem a excluir: ");
                lerTexto(ID, 22);
                if (excluirPersonagem(&personagem, &qtdPersonagens, &capPersonagens, ID, sessao, qtdSessoes)) {
                    printf("Personagem excluido com sucesso!\n");
                } else {
                    printf("Personagem nao encontrado.\n");
                }
                break;

            case 14: {
                Sessao atualizada;

                printf("Numero da sessao a alterar: ");
                scanf("%d", &numero);
                limparBuffer();
                if (buscarSessao(sessao, qtdSessoes, numero) == -1) {
                    printf("Sessao nao encontrada.\n");
                } else {
                    lerDadosSessao(&atualizada, 0);
                    if (alterarSessao(sessao, qtdSessoes, numero, atualizada, jogador, qtdJogadores, personagem, qtdPersonagens)) {
                        printf("Sessao alterada com sucesso!\n");
                    } else {
                        printf("Nao foi possivel alterar a sessao.jogador ou personagem inexistente\n");
                    }
                }
                break;
            }

            case 15:
                printf("Numero da sessao a excluir: ");
                scanf("%d", &numero);
                limparBuffer();
                if (excluirSessao(&sessao, &qtdSessoes, &capSessoes, numero)) {
                    printf("Sessao excluida com sucesso!\n");
                } else {
                    printf("Sessao nao encontrada.\n");
                }
                break;

            case 0:
                printf("\nSistema Encerrado!\n");
                break;

            default:
                printf("\nOpcao invalida!\n");
        }

    } while (opcao != 0);

    free(jogador);
    free(personagem);
    free(sessao);

    return 0;
}
