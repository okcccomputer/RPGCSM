#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "rpgfunc.h"


// FUNCOES AUXILIARES

void limparBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

void lerTexto(char texto[], int tam) {
    if (fgets(texto, tam, stdin) != NULL) {
        int len = strlen(texto);
        while (len > 0 && (texto[len - 1] == '\n' || texto[len - 1] == '\r')) {
            texto[len - 1] = '\0';
            len--;
        }
    }
}

int lerData() {
    int dia, mes, ano;
    while (1) {
        if (scanf("%d/%d/%d", &dia, &mes, &ano) == 3 &&
            dia >= 1 && dia <= 31 && mes >= 1 && mes <= 12 &&
            ano >= 1900 && ano <= 2100) {
            limparBuffer();
            return ano * 10000 + mes * 100 + dia;
        }
        limparBuffer();
        printf("Data invalida! Digite no formato DD/MM/AAAA: ");
    }
}

void imprimirData(int data) {
    int ano = data / 10000;
    int mes = (data / 100) % 100;
    int dia = data % 100;
    printf("%02d/%02d/%04d", dia, mes, ano);
}

static int emailEmUso(Jogador *jogador, int quantidade, const char *email,
                      int ignorarPosicao) {
    if (email == NULL) {
        return 1;
    }

    for (int i = 0; i < quantidade; i++) {
        if (i != ignorarPosicao && strcmp(jogador[i].email, email) == 0) {
            return 1;
        }
    }

    return 0;
}

static int personagemValido(Personagem p) {
    return p.classe >= 1 && p.classe <= 8 &&
           p.especie >= 1 && p.especie <= 8 &&
           p.nivel >= 1 && p.nivel <= 20 &&
           isfinite(p.stats.forca) &&
           p.stats.forca >= 1 && p.stats.forca <= 100 &&
           isfinite(p.stats.agilidade) &&
           p.stats.agilidade >= 1 && p.stats.agilidade <= 100 &&
           isfinite(p.stats.magia) &&
           p.stats.magia >= 1 && p.stats.magia <= 100;
}

static int jogadorVinculadoASessao(Sessao *sessao, int qtdSessoes,
                                   const char *ID) {
    for (int i = 0; i < qtdSessoes; i++) {
        if (strcmp(sessao[i].ID_jogador, ID) == 0) {
            return 1;
        }
    }
    return 0;
}

static int personagemVinculadoASessao(Sessao *sessao, int qtdSessoes,
                                      const char *ID) {
    for (int i = 0; i < qtdSessoes; i++) {
        if (strcmp(sessao[i].ID_personagem, ID) == 0) {
            return 1;
        }
    }
    return 0;
}

void nomeClasse(int classe, char dest[]) {
    switch (classe) {
        case 1: strcpy(dest, "Guerreiro"); break;
        case 2: strcpy(dest, "Patrulheiro"); break;
        case 3: strcpy(dest, "Mago"); break;
        case 4: strcpy(dest, "Clerigo"); break;
        case 5: strcpy(dest, "Paladino"); break;
        case 6: strcpy(dest, "Barbaro"); break;
        case 7: strcpy(dest, "Bruxo"); break;
        case 8: strcpy(dest, "Druida"); break;
        default: strcpy(dest, "Desconhecida"); break;
    }
}

void nomeEspecie(int especie, char dest[]) {
    switch (especie) {
        case 1: strcpy(dest, "Anao"); break;
        case 2: strcpy(dest, "Humano"); break;
        case 3: strcpy(dest, "Elfo"); break;
        case 4: strcpy(dest, "Orc"); break;
        case 5: strcpy(dest, "Tiefling"); break;
        case 6: strcpy(dest, "Halfling"); break;
        case 7: strcpy(dest, "Draconato"); break;
        case 8: strcpy(dest, "Gnomo"); break;
        default: strcpy(dest, "Desconhecida"); break;
    }
}

void exibirMenu() {
    printf("\n==============================\n");
    printf("     GERENCIADOR DE RPG\n");
    printf("==============================\n");

    printf("\n--- CADASTROS ---\n");
    printf("1 - Cadastrar jogador\n");
    printf("2 - Cadastrar personagem\n");
    printf("3 - Cadastrar sessao\n");

    printf("\n--- CONSULTAS ---\n");
    printf("4 - Consultar jogador\n");
    printf("5 - Listar jogadores\n");
    printf("6 - Consultar personagem\n");
    printf("7 - Listar personagens\n");
    printf("8 - Consultar sessao\n");
    printf("9 - Listar sessoes\n");

    printf("\n--- ALTERACOES E EXCLUSOES ---\n");
    printf("10 - Alterar jogador\n");
    printf("11 - Excluir jogador\n");
    printf("12 - Alterar personagem\n");
    printf("13 - Excluir personagem\n");
    printf("14 - Alterar sessao\n");
    printf("15 - Excluir sessao\n");
    printf("\n0 - Sair\n");
    printf("\nEscolha uma opcao: ");
}

void lerDadosJogador(Jogador *j, int lerID) {
    printf("Nome: ");
    lerTexto(j->nome, 102);
    printf("Data de registro (DD/MM/AAAA): ");
    j->data_registro = lerData();
    printf("E-mail: ");
    lerTexto(j->email, 102);
    if (lerID == 1) {
        printf("ID do jogador: ");
        lerTexto(j->ID_jogador, 22);
    }
}

void lerDadosPersonagem(Personagem *p, int lerID) {
    printf("Nome: ");
    lerTexto(p->nome, 102);
    printf("Classe (1-Guerreiro 2-Patrulheiro 3-Mago 4-Clerigo 5-Paladino 6-Barbaro 7-Bruxo 8-Druida): ");
    scanf("%d", &p->classe);
    limparBuffer();
    printf("Especie (1-Anao 2-Humano 3-Elfo 4-Orc 5-Tiefling 6-Halfling 7-Draconato 8-Gnomo): ");
    scanf("%d", &p->especie);
    limparBuffer();
    if (lerID == 1) {
        printf("ID do personagem: ");
        lerTexto(p->ID_personagem, 22);
    }
    printf("Nivel (1 a 20): ");
    scanf("%d", &p->nivel);
    limparBuffer();
    printf("Experiencia atual: ");
    scanf("%f", &p->exp);
    limparBuffer();
    printf("Forca, agilidade e magia (1 a 100): ");
    scanf("%f %f %f", &p->stats.forca, &p->stats.agilidade, &p->stats.magia);
    limparBuffer();
}

void lerDadosSessao(Sessao *s, int lerNumero) {
    if (lerNumero == 1) {
        printf("Numero da sessao: ");
        scanf("%d", &s->numero);
        limparBuffer();
    }
    printf("ID do personagem: ");
    lerTexto(s->ID_personagem, 22);
    printf("ID do jogador: ");
    lerTexto(s->ID_jogador, 22);
    printf("Data da sessao (DD/MM/AAAA): ");
    s->data_sessao = lerData();
    printf("Experiencia recebida: ");
    scanf("%f", &s->exp_recebida);
    limparBuffer();
    printf("Dano causado: ");
    scanf("%d", &s->dano_causado);
    limparBuffer();
}

void mostrarJogador(Jogador j) {
    printf("ID: %s\n", j.ID_jogador);
    printf("Nome: %s\n", j.nome);
    printf("Data de registro: ");
    imprimirData(j.data_registro);
    printf("\n");
    printf("E-mail: %s\n\n", j.email);
}

void mostrarPersonagem(Personagem p) {
    char cNome[30], eNome[30];
    nomeClasse(p.classe, cNome);
    nomeEspecie(p.especie, eNome);

    printf("ID: %s\n", p.ID_personagem);
    printf("Nome: %s\n", p.nome);
    printf("Classe: %d (%s)\n", p.classe, cNome);
    printf("Especie: %d (%s)\n", p.especie, eNome);
    printf("Nivel: %d\n", p.nivel);
    printf("Experiencia: %.2f\n", p.exp);
    printf("Forca: %.2f\n", p.stats.forca);
    printf("Agilidade: %.2f\n", p.stats.agilidade);
    printf("Magia: %.2f\n\n", p.stats.magia);
}

void mostrarSessao(Sessao s) {
    printf("Numero: %d\n", s.numero);
    printf("ID do personagem: %s\n", s.ID_personagem);
    printf("ID do jogador: %s\n", s.ID_jogador);
    printf("Data da sessao: ");
    imprimirData(s.data_sessao);
    printf("\n");
    printf("Experiencia recebida: %.2f\n", s.exp_recebida);
    printf("Dano causado: %d\n\n", s.dano_causado);
}


// CRUD DO JOGADOR

int buscarJogador(Jogador *jogador, int quantidade, char ID[]) {

    if (jogador == NULL || ID == NULL || quantidade < 0) {
        return -1;
    }
    for (int i = 0; i < quantidade; i++) {
        if (strcmp(jogador[i].ID_jogador, ID) == 0) {
            return i;
        }
    }

    return -1;
}

int cadastrarJogador(Jogador **jogador, int *quantidade, int *capacidade, Jogador novo) {

    if (jogador == NULL || quantidade == NULL || capacidade == NULL || *quantidade < 0 || *capacidade < 0) {
        return 0;
    }

    if (buscarJogador(*jogador, *quantidade, novo.ID_jogador) != -1|| emailEmUso(*jogador, *quantidade, novo.email, -1)) {
        return 0;
    }

    // se encheu, aumenta mais 5 posicoes
    if (*quantidade >= *capacidade) {
        int novaCap = *capacidade + BLOCO;
        Jogador *temp = (Jogador *) realloc(*jogador, novaCap * sizeof(Jogador));
        if (temp == NULL) {
            printf("Erro: memoria insuficiente!\n");
            return 0;
        }
        *jogador = temp;
        *capacidade = novaCap;
    }

    (*jogador)[*quantidade] = novo;
    (*quantidade)++;

    return 1;
}

void listarJogadores(Jogador *jogador, int quantidade) {

    if (jogador == NULL || quantidade <= 0) {
        printf("Nenhum jogador cadastrado.\n");
        return;
    }

    for (int i = 0; i < quantidade; i++) {
        printf("--- Jogador %d ---\n", i + 1);
        mostrarJogador(jogador[i]);
    }
}

int alterarJogador(Jogador *jogador, int quantidade, char ID[], Jogador atualizado) {

    int posicao = buscarJogador(jogador, quantidade, ID);

    if (posicao == -1 || emailEmUso(jogador, quantidade, atualizado.email, posicao)) {
        return 0;
    }
    strcpy(atualizado.ID_jogador, jogador[posicao].ID_jogador);
    jogador[posicao] = atualizado;

    return 1;
}

int excluirJogador(Jogador **jogador, int *quantidade, int *capacidade, char ID[],Sessao *sessao, int qtdSessoes) {

    if (jogador == NULL || quantidade == NULL || capacidade == NULL) {
        return 0;
    }
    int posicao = buscarJogador(*jogador, *quantidade, ID);

    if (posicao == -1 || jogadorVinculadoASessao(sessao, qtdSessoes, ID)) {
        return 0;
    }
    for (int i = posicao; i < *quantidade - 1; i++) {
        (*jogador)[i] = (*jogador)[i + 1];
    }
    (*quantidade)--;

    // nao deixa passar de 5 posicoes livres
    if ((*capacidade - *quantidade) > BLOCO && *capacidade > BLOCO) {
        int novaCap = *capacidade - BLOCO;
        if (novaCap < BLOCO) {
            novaCap = BLOCO;
        }
        Jogador *temp = (Jogador *) realloc(*jogador, novaCap * sizeof(Jogador));
        if (temp != NULL) {
            *jogador = temp;
            *capacidade = novaCap;
        }
    }

    return 1;
}


// CRUD DO PERSONAGEM

int buscarPersonagem(Personagem *personagem, int quantidade, char ID[]) {

    if (personagem == NULL || ID == NULL || quantidade < 0) {
        return -1;
    }

    for (int i = 0; i < quantidade; i++) {
        if (strcmp(personagem[i].ID_personagem, ID) == 0) {
            return i;
        }
    }

    return -1;
}

int cadastrarPersonagem(Personagem **personagem, int *quantidade, int *capacidade, Personagem novo) {

    if (personagem == NULL || quantidade == NULL || capacidade == NULL || *quantidade < 0 || *capacidade < 0 || !personagemValido(novo)) {
        return 0;
    }

    if (buscarPersonagem(*personagem, *quantidade, novo.ID_personagem) != -1) {
        return 0;
    }

    if (*quantidade >= *capacidade) {
        int novaCap = *capacidade + BLOCO;
        Personagem *temp = (Personagem *) realloc(*personagem, novaCap * sizeof(Personagem));
        if (temp == NULL) {
            printf("Erro: memoria insuficiente!\n");
            return 0;
        }
        *personagem = temp;
        *capacidade = novaCap;
    }

    (*personagem)[*quantidade] = novo;
    (*quantidade)++;

    return 1;
}

void listarPersonagens(Personagem *personagem, int quantidade) {

    if (personagem == NULL || quantidade <= 0) {
        printf("Nenhum personagem cadastrado.\n");
        return;
    }

    for (int i = 0; i < quantidade; i++) {
        printf("--- Personagem %d ---\n", i + 1);
        mostrarPersonagem(personagem[i]);
    }
}

int alterarPersonagem(Personagem *personagem, int quantidade, char ID[], Personagem atualizado) {

    int posicao = buscarPersonagem(personagem, quantidade, ID);

    if (posicao == -1 || !personagemValido(atualizado)) {
        return 0;
    }

    strcpy(atualizado.ID_personagem, personagem[posicao].ID_personagem);
    personagem[posicao] = atualizado;

    return 1;
}

int excluirPersonagem(Personagem **personagem, int *quantidade, int *capacidade, char ID[], Sessao *sessao, int qtdSessoes) {

    if (personagem == NULL || quantidade == NULL || capacidade == NULL) {
        return 0;
    }

    int posicao = buscarPersonagem(*personagem, *quantidade, ID);

    if (posicao == -1 || personagemVinculadoASessao(sessao, qtdSessoes, ID)) {
        return 0;
    }
    for (int i = posicao; i < *quantidade - 1; i++) {
        (*personagem)[i] = (*personagem)[i + 1];
    }

    (*quantidade)--;

    // reduz se tiver mais de 5 espacos livres
    if ((*capacidade - *quantidade) > BLOCO && *capacidade > BLOCO) {
        int novaCap = *capacidade - BLOCO;
        if (novaCap < BLOCO) {
            novaCap = BLOCO;
        }
        Personagem *temp = (Personagem *) realloc(*personagem, novaCap * sizeof(Personagem));
        if (temp != NULL) {
            *personagem = temp;
            *capacidade = novaCap;
        }
    }

    return 1;
}


// CRUD DA SESSAO

int buscarSessao(Sessao *sessao, int quantidade, int numero) {

    if (sessao == NULL || quantidade < 0) {
        return -1;
    }

    for (int i = 0; i < quantidade; i++) {
        if (sessao[i].numero == numero) {
            return i;
        }
    }

    return -1;
}

int cadastrarSessao(Sessao **sessao, int *quantidade, int *capacidade, Sessao nova,Jogador *jogador, int qtdJogadores,Personagem *personagem, int qtdPersonagens) {

    if (sessao == NULL || quantidade == NULL || capacidade == NULL || *quantidade < 0 || *capacidade < 0|| 
        buscarJogador(jogador, qtdJogadores, nova.ID_jogador) == -1 ||
        buscarPersonagem(personagem, qtdPersonagens, nova.ID_personagem) == -1 ||
        !isfinite(nova.exp_recebida) || nova.exp_recebida < 0){
        return 0;
    }
    if (buscarSessao(*sessao, *quantidade, nova.numero) != -1) {
        return 0;
    }

    if (*quantidade >= *capacidade) {
        int novaCap = *capacidade + BLOCO;
        Sessao *temp = (Sessao *) realloc(*sessao, novaCap * sizeof(Sessao));
        if (temp == NULL) {
            printf("Erro: memoria insuficiente!\n");
            return 0;
        }
        *sessao = temp;
        *capacidade = novaCap;
    }
    //  A sessão só é adicionada depois de passar pelas validações. 
    (*sessao)[*quantidade] = nova;
    (*quantidade)++;

    //  Atualiza a experiência do personagem vinculado à sessão e, se necessário, aumenta o nível e os atributos do personagem. 
    int posPersonagem =
        buscarPersonagem(personagem, qtdPersonagens, nova.ID_personagem);
    Personagem *p = &personagem[posPersonagem];

    p->exp += nova.exp_recebida;

    if (nova.exp_recebida > p->nivel / 2.0) {
        /* Mantém os limites definidos para os dados do personagem. */
        if (p->nivel < 20) {
            p->nivel++;
        }
        if (p->stats.forca < 100) {
            p->stats.forca++;
        }
        if (p->stats.agilidade < 100) {
            p->stats.agilidade++;
        }
        if (p->stats.magia < 100) {
            p->stats.magia++;
        }
    }


    return 1;
}

void listarSessoes(Sessao *sessao, int quantidade) {

    if (sessao == NULL || quantidade <= 0) {
        printf("Nenhuma sessao cadastrada.\n");
        return;
    }
    for (int i = 0; i < quantidade; i++) {
        printf("--- Sessao %d ---\n", i + 1);
        mostrarSessao(sessao[i]);
    }
}

int alterarSessao(Sessao *sessao, int quantidade, int numero, Sessao atualizada, Jogador *jogador, int qtdJogadores,Personagem *personagem, int qtdPersonagens) {

    int posicao = buscarSessao(sessao, quantidade, numero);

    if (posicao == -1 || buscarJogador(jogador, qtdJogadores, atualizada.ID_jogador) == -1 ||
        buscarPersonagem(personagem, qtdPersonagens, atualizada.ID_personagem) == -1 ||
        !isfinite(atualizada.exp_recebida) || atualizada.exp_recebida < 0 ) {
        return 0;
    }

    atualizada.numero = sessao[posicao].numero;
    sessao[posicao] = atualizada;

    return 1;
}

int excluirSessao(Sessao **sessao, int *quantidade, int *capacidade, int numero) {

    if (sessao == NULL || quantidade == NULL || capacidade == NULL) {
        return 0;
    }
    int posicao = buscarSessao(*sessao, *quantidade, numero);

    if (posicao == -1) {
        return 0;
    }
    for (int i = posicao; i < *quantidade - 1; i++) {
        (*sessao)[i] = (*sessao)[i + 1];
    }

    (*quantidade)--;

    if ((*capacidade - *quantidade) > BLOCO && *capacidade > BLOCO) {
        int novaCap = *capacidade - BLOCO;
        if (novaCap < BLOCO) {
            novaCap = BLOCO;
        }
        Sessao *temp = (Sessao *) realloc(*sessao, novaCap * sizeof(Sessao));
        if (temp != NULL) {
            *sessao = temp;
            *capacidade = novaCap;
        }
    }

    return 1;
}
