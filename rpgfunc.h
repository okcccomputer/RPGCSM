#ifndef RPGFUNC_H
#define RPGFUNC_H

#include "rpgstructs.h"

#define BLOCO 5

// funcoes auxiliares de entrada e exibicao
void limparBuffer();
void lerTexto(char texto[], int tam);
int lerData();
void imprimirData(int data);
void nomeClasse(int classe, char dest[]);
void nomeEspecie(int especie, char dest[]);
void exibirMenu();

void lerDadosJogador(Jogador *j, int lerID);
void lerDadosPersonagem(Personagem *p, int lerID);
void lerDadosSessao(Sessao *s, int lerNumero);

void mostrarJogador(Jogador j);
void mostrarPersonagem(Personagem p);
void mostrarSessao(Sessao s);

// CRUD do jogador com alocacao dinamica
int buscarJogador(Jogador *jogador, int quantidade, char ID[]);
int cadastrarJogador(Jogador **jogador, int *quantidade, int *capacidade, Jogador novo);
void listarJogadores(Jogador *jogador, int quantidade);
int alterarJogador(Jogador *jogador, int quantidade, char ID[], Jogador atualizado);
int excluirJogador(Jogador **jogador, int *quantidade, int *capacidade, char ID[],Sessao *sessao, int qtdSessoes);

// CRUD do personagem com alocacao dinamica
int buscarPersonagem(Personagem *personagem, int quantidade, char ID[]);
int cadastrarPersonagem(Personagem **personagem, int *quantidade, int *capacidade, Personagem novo);
void listarPersonagens(Personagem *personagem, int quantidade);
int alterarPersonagem(Personagem *personagem, int quantidade, char ID[], Personagem atualizado);
int excluirPersonagem(Personagem **personagem, int *quantidade, int *capacidade, char ID[],Sessao *sessao, int qtdSessoes);

// CRUD da sessao com alocacao dinamica
int buscarSessao(Sessao *sessao, int quantidade, int numero);
int cadastrarSessao(Sessao **sessao, int *quantidade, int *capacidade, Sessao nova,Jogador *jogador, int qtdJogadores,Personagem *personagem, int qtdPersonagens);
void listarSessoes(Sessao *sessao, int quantidade);
int alterarSessao(Sessao *sessao, int quantidade, int numero, Sessao atualizada,Jogador *jogador, int qtdJogadores,
                  Personagem *personagem, int qtdPersonagens);
int excluirSessao(Sessao **sessao, int *quantidade, int *capacidade, int numero);

#endif
