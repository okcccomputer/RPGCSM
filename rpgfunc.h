#ifndef RPGFUNC_H
#define RPGFUNC_H

#include <stdio.h>
#include "rpgstructs.h"

#define BLOCO 5

#define ARQ_JOGADORES "jogadores.bin"
#define ARQ_PERSONAGENS "personagens.bin"
#define ARQ_SESSOES "sessoes.bin"

// funcoes auxiliares de entrada e exibicao
void limparBuffer();
void lerTexto(char texto[], int tam);
int lerData();
void imprimirData(int data);
void escreverData(FILE *arq, int data);
void nomeClasse(int classe, char dest[]);
void nomeEspecie(int especie, char dest[]);
void exibirMenu();

void lerDadosJogador(Jogador *j, int lerID);
void lerDadosPersonagem(Personagem *p, int lerID);
void lerDadosSessao(Sessao *s, int lerNumero);

void mostrarJogador(Jogador j);
void mostrarPersonagem(Personagem p);
void mostrarSessao(Sessao s);

// persistencia em arquivos binarios
void carregarJogadores(Jogador **jogador, int *quantidade, int *capacidade);
void salvarJogadores(Jogador *jogador, int quantidade);
void carregarPersonagens(Personagem **personagem, int *quantidade, int *capacidade);
void salvarPersonagens(Personagem *personagem, int quantidade);
void carregarSessoes(Sessao **sessao, int *quantidade, int *capacidade);
void salvarSessoes(Sessao *sessao, int quantidade);

// validacoes e integridade
int buscarJogadorPorEmail(Jogador *jogador, int quantidade, char email[]);
int validarPersonagem(Personagem p);
int jogadorTemSessao(Sessao *sessao, int qtdSessoes, char ID[]);
int personagemTemSessao(Sessao *sessao, int qtdSessoes, char ID[]);

// CRUD do jogador com alocacao dinamica
int buscarJogador(Jogador *jogador, int quantidade, char ID[]);
int cadastrarJogador(Jogador **jogador, int *quantidade, int *capacidade, Jogador novo);
void listarJogadores(Jogador *jogador, int quantidade);
int alterarJogador(Jogador *jogador, int quantidade, char ID[], Jogador atualizado);
int excluirJogador(Jogador **jogador, int *quantidade, int *capacidade, char ID[],
                   Sessao *sessao, int qtdSessoes);

// CRUD do personagem com alocacao dinamica
int buscarPersonagem(Personagem *personagem, int quantidade, char ID[]);
int cadastrarPersonagem(Personagem **personagem, int *quantidade, int *capacidade, Personagem novo);
void listarPersonagens(Personagem *personagem, int quantidade);
int alterarPersonagem(Personagem *personagem, int quantidade, char ID[], Personagem atualizado);
int excluirPersonagem(Personagem **personagem, int *quantidade, int *capacidade, char ID[],
                      Sessao *sessao, int qtdSessoes);

// CRUD da sessao com alocacao dinamica
int buscarSessao(Sessao *sessao, int quantidade, int numero);
int cadastrarSessao(Sessao **sessao, int *quantidade, int *capacidade, Sessao nova,
                    Jogador *jogador, int qtdJogadores,
                    Personagem *personagem, int qtdPersonagens);
void listarSessoes(Sessao *sessao, int quantidade);
int alterarSessao(Sessao *sessao, int quantidade, int numero, Sessao atualizada,
                  Jogador *jogador, int qtdJogadores,
                  Personagem *personagem, int qtdPersonagens);
int excluirSessao(Sessao **sessao, int *quantidade, int *capacidade, int numero);

// consultas filtradas da estrutura 3 (item 5f)
void mostrarSessaoDetalhada(Sessao s, Jogador *jogador, int qtdJogadores,
                            Personagem *personagem, int qtdPersonagens);
void consultarSessoesPorJogador(Sessao *sessao, int qtdSessoes,
                                Jogador *jogador, int qtdJogadores,
                                Personagem *personagem, int qtdPersonagens,
                                char idJog[]);
void consultarSessoesPorPersonagem(Sessao *sessao, int qtdSessoes,
                                   Jogador *jogador, int qtdJogadores,
                                   Personagem *personagem, int qtdPersonagens,
                                   char idPers[]);
void consultarSessoesPorNumero(Sessao *sessao, int qtdSessoes,
                               Jogador *jogador, int qtdJogadores,
                               Personagem *personagem, int qtdPersonagens,
                               int numMin);
void consultarSessoesPorData(Sessao *sessao, int qtdSessoes,
                             Jogador *jogador, int qtdJogadores,
                             Personagem *personagem, int qtdPersonagens,
                             int dataMin);
void menuConsultaSessoes(Sessao *sessao, int qtdSessoes,
                         Jogador *jogador, int qtdJogadores,
                         Personagem *personagem, int qtdPersonagens);

// relatorios em arquivo texto (item 5g)
void escreverSessaoRelatorio(FILE *arq, Sessao s, Jogador *jogador, int qtdJogadores,
                             Personagem *personagem, int qtdPersonagens);
void relatorioPorJogador(Sessao *sessao, int qtdSessoes,
                         Jogador *jogador, int qtdJogadores,
                         Personagem *personagem, int qtdPersonagens,
                         char idJog[]);
void relatorioPorPersonagem(Sessao *sessao, int qtdSessoes,
                            Jogador *jogador, int qtdJogadores,
                            Personagem *personagem, int qtdPersonagens,
                            char idPers[]);
void relatorioPorNumeroSessao(Sessao *sessao, int qtdSessoes,
                              Jogador *jogador, int qtdJogadores,
                              Personagem *personagem, int qtdPersonagens,
                              int numMin);
void menuRelatorios(Sessao *sessao, int qtdSessoes,
                    Jogador *jogador, int qtdJogadores,
                    Personagem *personagem, int qtdPersonagens);

#endif
