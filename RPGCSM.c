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
    int capJogadores = 0, capPersonagens = 0, capSessoes = 0;

    char ID[22];
    int numero, pos, res;
    int opcao;

    // carrega os dados salvos dos arquivos binarios ao iniciar
    carregarJogadores(&jogador, &qtdJogadores, &capJogadores);
    carregarPersonagens(&personagem, &qtdPersonagens, &capPersonagens);
    carregarSessoes(&sessao, &qtdSessoes, &capSessoes);

    printf("Dados carregados: %d jogador(es), %d personagem(ns), %d sessao(oes).\n",
           qtdJogadores, qtdPersonagens, qtdSessoes);

    do {
        exibirMenu();
        scanf("%d", &opcao);
        limparBuffer();

        switch (opcao) {

            case 1: {
                Jogador novo;
                lerDadosJogador(&novo, 1);

                res = cadastrarJogador(&jogador, &qtdJogadores, &capJogadores, novo);
                if (res == 1) {
                    salvarJogadores(jogador, qtdJogadores);
                    printf("Jogador cadastrado com sucesso!\n\n");
                } else if (res == -1) {
                    printf("Erro: ja existe um jogador com esse ID.\n");
                } else if (res == -2) {
                    printf("Erro: ja existe um jogador com esse e-mail.\n");
                } else {
                    printf("Nao foi possivel cadastrar o jogador.\n");
                }
                break;
            }

            case 2: {
                Personagem novo;
                lerDadosPersonagem(&novo, 1);

                res = cadastrarPersonagem(&personagem, &qtdPersonagens, &capPersonagens, novo);
                if (res == 1) {
                    salvarPersonagens(personagem, qtdPersonagens);
                    printf("Personagem cadastrado com sucesso!\n");
                } else if (res == -1) {
                    printf("Erro: ja existe um personagem com esse ID.\n");
                } else if (res == -3) {
                    printf("Erro: valores invalidos (classe/especie 1-8, nivel 1-20, atributos 1-100).\n");
                } else {
                    printf("Nao foi possivel cadastrar o personagem.\n");
                }
                break;
            }

            case 3: {
                Sessao nova;
                lerDadosSessao(&nova, 1);

                res = cadastrarSessao(&sessao, &qtdSessoes, &capSessoes, nova,
                                      jogador, qtdJogadores, personagem, qtdPersonagens);
                if (res == 1) {
                    salvarSessoes(sessao, qtdSessoes);
                    salvarPersonagens(personagem, qtdPersonagens);
                    printf("Sessao cadastrada com sucesso!\n");
                } else if (res == -1) {
                    printf("Erro: ja existe uma sessao com esse numero.\n");
                } else if (res == -2) {
                    printf("Erro: jogador ou personagem nao encontrado no cadastro.\n");
                } else if (res == -3) {
                    printf("Erro: experiencia e dano nao podem ser negativos.\n");
                } else {
                    printf("Nao foi possivel cadastrar a sessao.\n");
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
                    res = alterarJogador(jogador, qtdJogadores, ID, atualizado);
                    if (res == 1) {
                        salvarJogadores(jogador, qtdJogadores);
                        printf("Jogador alterado com sucesso!\n");
                    } else if (res == -2) {
                        printf("Erro: esse e-mail ja esta em uso por outro jogador.\n");
                    } else {
                        printf("Nao foi possivel alterar o jogador.\n");
                    }
                }
                break;
            }

            case 11:
                printf("ID do jogador a excluir: ");
                lerTexto(ID, 22);
                res = excluirJogador(&jogador, &qtdJogadores, &capJogadores, ID,
                                     sessao, qtdSessoes);
                if (res == 1) {
                    salvarJogadores(jogador, qtdJogadores);
                    printf("Jogador excluido com sucesso!\n");
                } else if (res == -2) {
                    printf("Erro: nao e possivel excluir jogador que participa de alguma sessao.\n");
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
                    res = alterarPersonagem(personagem, qtdPersonagens, ID, atualizado);
                    if (res == 1) {
                        salvarPersonagens(personagem, qtdPersonagens);
                        printf("Personagem alterado com sucesso!\n");
                    } else if (res == -3) {
                        printf("Erro: valores invalidos para o personagem.\n");
                    } else {
                        printf("Nao foi possivel alterar o personagem.\n");
                    }
                }
                break;
            }

            case 13:
                printf("ID do personagem a excluir: ");
                lerTexto(ID, 22);
                res = excluirPersonagem(&personagem, &qtdPersonagens, &capPersonagens, ID,
                                        sessao, qtdSessoes);
                if (res == 1) {
                    salvarPersonagens(personagem, qtdPersonagens);
                    printf("Personagem excluido com sucesso!\n");
                } else if (res == -2) {
                    printf("Erro: nao e possivel excluir personagem que esta em alguma sessao.\n");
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
                    res = alterarSessao(sessao, qtdSessoes, numero, atualizada,
                                        jogador, qtdJogadores, personagem, qtdPersonagens);
                    if (res == 1) {
                        salvarSessoes(sessao, qtdSessoes);
                        printf("Sessao alterada com sucesso!\n");
                    } else if (res == -2) {
                        printf("Erro: jogador ou personagem informado nao existe.\n");
                    } else if (res == -3) {
                        printf("Erro: experiencia e dano nao podem ser negativos.\n");
                    } else {
                        printf("Nao foi possivel alterar a sessao.\n");
                    }
                }
                break;
            }

            case 15:
                printf("Numero da sessao a excluir: ");
                scanf("%d", &numero);
                limparBuffer();
                if (excluirSessao(&sessao, &qtdSessoes, &capSessoes, numero)) {
                    salvarSessoes(sessao, qtdSessoes);
                    printf("Sessao excluida com sucesso!\n");
                } else {
                    printf("Sessao nao encontrada.\n");
                }
                break;

            case 16:
                menuConsultaSessoes(sessao, qtdSessoes, jogador, qtdJogadores,
                                    personagem, qtdPersonagens);
                break;

            case 17:
                menuRelatorios(sessao, qtdSessoes, jogador, qtdJogadores,
                               personagem, qtdPersonagens);
                break;

            case 0:
                salvarJogadores(jogador, qtdJogadores);
                salvarPersonagens(personagem, qtdPersonagens);
                salvarSessoes(sessao, qtdSessoes);
                printf("\nDados salvos! Sistema Encerrado!\n");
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
