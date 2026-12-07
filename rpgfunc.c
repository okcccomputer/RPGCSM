#include <stdio.h>
#include <stdlib.h>
#include <string.h>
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

void escreverData(FILE *arq, int data) {
    int ano = data / 10000;
    int mes = (data / 100) % 100;
    int dia = data % 100;
    fprintf(arq, "%02d/%02d/%04d", dia, mes, ano);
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

    printf("\n--- FILTROS E RELATORIOS ---\n");
    printf("16 - Consultar sessoes por caracteristica\n");
    printf("17 - Gerar relatorio de sessoes (.txt)\n");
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


// PERSISTENCIA EM ARQUIVOS BINARIOS

void carregarJogadores(Jogador **jogador, int *quantidade, int *capacidade) {
    FILE *arq = fopen(ARQ_JOGADORES, "rb");
    int total = 0;
    Jogador aux;

    if (arq == NULL) {
        *quantidade = 0;
        *capacidade = BLOCO;
        *jogador = (Jogador *) malloc((*capacidade) * sizeof(Jogador));
        if (*jogador == NULL) {
            printf("Erro: memoria insuficiente!\n");
            exit(1);
        }
        return;
    }

    while (fread(&aux, sizeof(Jogador), 1, arq) == 1) {
        total++;
    }
    rewind(arq);

    *capacidade = total + BLOCO;
    *jogador = (Jogador *) malloc((*capacidade) * sizeof(Jogador));
    if (*jogador == NULL) {
        printf("Erro: memoria insuficiente!\n");
        fclose(arq);
        exit(1);
    }

    if (total > 0) {
        fread(*jogador, sizeof(Jogador), total, arq);
    }
    *quantidade = total;
    fclose(arq);
}

void salvarJogadores(Jogador *jogador, int quantidade) {
    FILE *arq = fopen(ARQ_JOGADORES, "wb");
    if (arq == NULL) {
        printf("Erro ao abrir arquivo de jogadores para salvar.\n");
        return;
    }
    if (quantidade > 0) {
        fwrite(jogador, sizeof(Jogador), quantidade, arq);
    }
    fclose(arq);
}

void carregarPersonagens(Personagem **personagem, int *quantidade, int *capacidade) {
    FILE *arq = fopen(ARQ_PERSONAGENS, "rb");
    int total = 0;
    Personagem aux;

    if (arq == NULL) {
        *quantidade = 0;
        *capacidade = BLOCO;
        *personagem = (Personagem *) malloc((*capacidade) * sizeof(Personagem));
        if (*personagem == NULL) {
            printf("Erro: memoria insuficiente!\n");
            exit(1);
        }
        return;
    }

    while (fread(&aux, sizeof(Personagem), 1, arq) == 1) {
        total++;
    }
    rewind(arq);

    *capacidade = total + BLOCO;
    *personagem = (Personagem *) malloc((*capacidade) * sizeof(Personagem));
    if (*personagem == NULL) {
        printf("Erro: memoria insuficiente!\n");
        fclose(arq);
        exit(1);
    }

    if (total > 0) {
        fread(*personagem, sizeof(Personagem), total, arq);
    }
    *quantidade = total;
    fclose(arq);
}

void salvarPersonagens(Personagem *personagem, int quantidade) {
    FILE *arq = fopen(ARQ_PERSONAGENS, "wb");
    if (arq == NULL) {
        printf("Erro ao abrir arquivo de personagens para salvar.\n");
        return;
    }
    if (quantidade > 0) {
        fwrite(personagem, sizeof(Personagem), quantidade, arq);
    }
    fclose(arq);
}

void carregarSessoes(Sessao **sessao, int *quantidade, int *capacidade) {
    FILE *arq = fopen(ARQ_SESSOES, "rb");
    int total = 0;
    Sessao aux;

    if (arq == NULL) {
        *quantidade = 0;
        *capacidade = BLOCO;
        *sessao = (Sessao *) malloc((*capacidade) * sizeof(Sessao));
        if (*sessao == NULL) {
            printf("Erro: memoria insuficiente!\n");
            exit(1);
        }
        return;
    }

    while (fread(&aux, sizeof(Sessao), 1, arq) == 1) {
        total++;
    }
    rewind(arq);

    *capacidade = total + BLOCO;
    *sessao = (Sessao *) malloc((*capacidade) * sizeof(Sessao));
    if (*sessao == NULL) {
        printf("Erro: memoria insuficiente!\n");
        fclose(arq);
        exit(1);
    }

    if (total > 0) {
        fread(*sessao, sizeof(Sessao), total, arq);
    }
    *quantidade = total;
    fclose(arq);
}

void salvarSessoes(Sessao *sessao, int quantidade) {
    FILE *arq = fopen(ARQ_SESSOES, "wb");
    if (arq == NULL) {
        printf("Erro ao abrir arquivo de sessoes para salvar.\n");
        return;
    }
    if (quantidade > 0) {
        fwrite(sessao, sizeof(Sessao), quantidade, arq);
    }
    fclose(arq);
}


// VALIDACOES E INTEGRIDADE

int buscarJogadorPorEmail(Jogador *jogador, int quantidade, char email[]) {
    if (jogador == NULL || email == NULL || quantidade < 0) {
        return -1;
    }
    for (int i = 0; i < quantidade; i++) {
        if (strcmp(jogador[i].email, email) == 0) {
            return i;
        }
    }
    return -1;
}

int validarPersonagem(Personagem p) {
    if (p.classe < 1 || p.classe > 8) {
        return 0;
    }
    if (p.especie < 1 || p.especie > 8) {
        return 0;
    }
    if (p.nivel < 1 || p.nivel > 20) {
        return 0;
    }
    if (p.exp < 0) {
        return 0;
    }
    if (p.stats.forca < 1 || p.stats.forca > 100 ||
        p.stats.agilidade < 1 || p.stats.agilidade > 100 ||
        p.stats.magia < 1 || p.stats.magia > 100) {
        return 0;
    }
    return 1;
}

int jogadorTemSessao(Sessao *sessao, int qtdSessoes, char ID[]) {
    if (sessao == NULL || ID == NULL) {
        return 0;
    }
    for (int i = 0; i < qtdSessoes; i++) {
        if (strcmp(sessao[i].ID_jogador, ID) == 0) {
            return 1;
        }
    }
    return 0;
}

int personagemTemSessao(Sessao *sessao, int qtdSessoes, char ID[]) {
    if (sessao == NULL || ID == NULL) {
        return 0;
    }
    for (int i = 0; i < qtdSessoes; i++) {
        if (strcmp(sessao[i].ID_personagem, ID) == 0) {
            return 1;
        }
    }
    return 0;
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

    if (jogador == NULL || quantidade == NULL || capacidade == NULL || *quantidade < 0) {
        return 0;
    }

    if (buscarJogador(*jogador, *quantidade, novo.ID_jogador) != -1) {
        return -1;
    }

    if (buscarJogadorPorEmail(*jogador, *quantidade, novo.email) != -1) {
        return -2;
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

    if (posicao == -1) {
        return 0;
    }

    // nao pode colocar um email que ja e de outro jogador
    int posEmail = buscarJogadorPorEmail(jogador, quantidade, atualizado.email);
    if (posEmail != -1 && posEmail != posicao) {
        return -2;
    }

    strcpy(atualizado.ID_jogador, jogador[posicao].ID_jogador);
    jogador[posicao] = atualizado;

    return 1;
}

int excluirJogador(Jogador **jogador, int *quantidade, int *capacidade, char ID[],
                   Sessao *sessao, int qtdSessoes) {

    if (jogador == NULL || quantidade == NULL || capacidade == NULL) {
        return 0;
    }
    int posicao = buscarJogador(*jogador, *quantidade, ID);

    if (posicao == -1) {
        return 0;
    }

    // nao pode remover se estiver em alguma sessao
    if (jogadorTemSessao(sessao, qtdSessoes, ID)) {
        return -2;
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

    if (personagem == NULL || quantidade == NULL || capacidade == NULL || *quantidade < 0) {
        return 0;
    }

    if (buscarPersonagem(*personagem, *quantidade, novo.ID_personagem) != -1) {
        return -1;
    }

    if (!validarPersonagem(novo)) {
        return -3;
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

    if (posicao == -1) {
        return 0;
    }

    if (!validarPersonagem(atualizado)) {
        return -3;
    }

    strcpy(atualizado.ID_personagem, personagem[posicao].ID_personagem);
    personagem[posicao] = atualizado;

    return 1;
}

int excluirPersonagem(Personagem **personagem, int *quantidade, int *capacidade, char ID[],
                      Sessao *sessao, int qtdSessoes) {

    if (personagem == NULL || quantidade == NULL || capacidade == NULL) {
        return 0;
    }

    int posicao = buscarPersonagem(*personagem, *quantidade, ID);

    if (posicao == -1) {
        return 0;
    }

    if (personagemTemSessao(sessao, qtdSessoes, ID)) {
        return -2;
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

int cadastrarSessao(Sessao **sessao, int *quantidade, int *capacidade, Sessao nova,
                    Jogador *jogador, int qtdJogadores,
                    Personagem *personagem, int qtdPersonagens) {

    if (sessao == NULL || quantidade == NULL || capacidade == NULL || *quantidade < 0) {
        return 0;
    }
    if (buscarSessao(*sessao, *quantidade, nova.numero) != -1) {
        return -1;
    }

    // verifica se jogador e personagem existem mesmo
    int posJog = buscarJogador(jogador, qtdJogadores, nova.ID_jogador);
    int posPers = buscarPersonagem(personagem, qtdPersonagens, nova.ID_personagem);
    if (posJog == -1 || posPers == -1) {
        return -2;
    }

    if (nova.exp_recebida < 0 || nova.dano_causado < 0) {
        return -3;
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

    (*sessao)[*quantidade] = nova;
    (*quantidade)++;

    // regra da 1a entrega: atualiza exp e sobe nivel se exp_recebida > metade do nivel
    personagem[posPers].exp = personagem[posPers].exp + nova.exp_recebida;
    if (nova.exp_recebida > (personagem[posPers].nivel / 2.0)) {
        if (personagem[posPers].nivel < 20) {
            personagem[posPers].nivel++;
        }
        if (personagem[posPers].stats.forca < 100.0) {
            personagem[posPers].stats.forca += 1.0;
            if (personagem[posPers].stats.forca > 100.0) {
                personagem[posPers].stats.forca = 100.0;
            }
        }
        if (personagem[posPers].stats.agilidade < 100.0) {
            personagem[posPers].stats.agilidade += 1.0;
            if (personagem[posPers].stats.agilidade > 100.0) {
                personagem[posPers].stats.agilidade = 100.0;
            }
        }
        if (personagem[posPers].stats.magia < 100.0) {
            personagem[posPers].stats.magia += 1.0;
            if (personagem[posPers].stats.magia > 100.0) {
                personagem[posPers].stats.magia = 100.0;
            }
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

int alterarSessao(Sessao *sessao, int quantidade, int numero, Sessao atualizada,
                  Jogador *jogador, int qtdJogadores,
                  Personagem *personagem, int qtdPersonagens) {

    int posicao = buscarSessao(sessao, quantidade, numero);

    if (posicao == -1) {
        return 0;
    }

    if (buscarJogador(jogador, qtdJogadores, atualizada.ID_jogador) == -1 ||
        buscarPersonagem(personagem, qtdPersonagens, atualizada.ID_personagem) == -1) {
        return -2;
    }

    if (atualizada.exp_recebida < 0 || atualizada.dano_causado < 0) {
        return -3;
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


// CONSULTAS FILTRADAS DA ESTRUTURA 3 (ITEM 5F)

void mostrarSessaoDetalhada(Sessao s, Jogador *jogador, int qtdJogadores,
                            Personagem *personagem, int qtdPersonagens) {
    int posJog = buscarJogador(jogador, qtdJogadores, s.ID_jogador);
    int posPers = buscarPersonagem(personagem, qtdPersonagens, s.ID_personagem);
    char cNome[30], eNome[30];

    printf("----------------------------------------\n");
    printf("Sessao Numero: %d | Data: ", s.numero);
    imprimirData(s.data_sessao);
    printf("\n");
    printf("Exp recebida: %.2f | Dano causado: %d\n", s.exp_recebida, s.dano_causado);

    if (posJog != -1) {
        printf("Jogador: %s (ID: %s | E-mail: %s)\n",
               jogador[posJog].nome, jogador[posJog].ID_jogador, jogador[posJog].email);
    } else {
        printf("Jogador: ID %s (nao encontrado)\n", s.ID_jogador);
    }

    if (posPers != -1) {
        nomeClasse(personagem[posPers].classe, cNome);
        nomeEspecie(personagem[posPers].especie, eNome);
        printf("Personagem: %s (ID: %s | Classe: %s | Especie: %s | Nivel: %d)\n",
               personagem[posPers].nome, personagem[posPers].ID_personagem,
               cNome, eNome, personagem[posPers].nivel);
    } else {
        printf("Personagem: ID %s (nao encontrado)\n", s.ID_personagem);
    }
    printf("----------------------------------------\n");
}

void consultarSessoesPorJogador(Sessao *sessao, int qtdSessoes,
                                Jogador *jogador, int qtdJogadores,
                                Personagem *personagem, int qtdPersonagens,
                                char idJog[]) {
    int achou = 0;

    printf("\n=== SESSOES DO JOGADOR %s ===\n", idJog);
    for (int i = 0; i < qtdSessoes; i++) {
        if (strcmp(sessao[i].ID_jogador, idJog) == 0) {
            mostrarSessaoDetalhada(sessao[i], jogador, qtdJogadores, personagem, qtdPersonagens);
            achou++;
        }
    }
    if (achou == 0) {
        printf("Nenhuma sessao encontrada para esse jogador.\n");
    } else {
        printf("Total encontrado: %d sessao(oes).\n", achou);
    }
}

void consultarSessoesPorPersonagem(Sessao *sessao, int qtdSessoes,
                                   Jogador *jogador, int qtdJogadores,
                                   Personagem *personagem, int qtdPersonagens,
                                   char idPers[]) {
    int achou = 0;

    printf("\n=== SESSOES DO PERSONAGEM %s ===\n", idPers);
    for (int i = 0; i < qtdSessoes; i++) {
        if (strcmp(sessao[i].ID_personagem, idPers) == 0) {
            mostrarSessaoDetalhada(sessao[i], jogador, qtdJogadores, personagem, qtdPersonagens);
            achou++;
        }
    }
    if (achou == 0) {
        printf("Nenhuma sessao encontrada para esse personagem.\n");
    } else {
        printf("Total encontrado: %d sessao(oes).\n", achou);
    }
}

void consultarSessoesPorNumero(Sessao *sessao, int qtdSessoes,
                               Jogador *jogador, int qtdJogadores,
                               Personagem *personagem, int qtdPersonagens,
                               int numMin) {
    int achou = 0;

    printf("\n=== SESSOES A PARTIR DO NUMERO %d ===\n", numMin);
    for (int i = 0; i < qtdSessoes; i++) {
        if (sessao[i].numero >= numMin) {
            mostrarSessaoDetalhada(sessao[i], jogador, qtdJogadores, personagem, qtdPersonagens);
            achou++;
        }
    }
    if (achou == 0) {
        printf("Nenhuma sessao encontrada a partir desse numero.\n");
    } else {
        printf("Total encontrado: %d sessao(oes).\n", achou);
    }
}

void consultarSessoesPorData(Sessao *sessao, int qtdSessoes,
                             Jogador *jogador, int qtdJogadores,
                             Personagem *personagem, int qtdPersonagens,
                             int dataMin) {
    int achou = 0;

    printf("\n=== SESSOES A PARTIR DA DATA ");
    imprimirData(dataMin);
    printf(" ===\n");
    for (int i = 0; i < qtdSessoes; i++) {
        if (sessao[i].data_sessao >= dataMin) {
            mostrarSessaoDetalhada(sessao[i], jogador, qtdJogadores, personagem, qtdPersonagens);
            achou++;
        }
    }
    if (achou == 0) {
        printf("Nenhuma sessao encontrada a partir dessa data.\n");
    } else {
        printf("Total encontrado: %d sessao(oes).\n", achou);
    }
}

void menuConsultaSessoes(Sessao *sessao, int qtdSessoes,
                         Jogador *jogador, int qtdJogadores,
                         Personagem *personagem, int qtdPersonagens) {
    int opc, valor;
    char idBusca[22];

    printf("\n--- CONSULTAR SESSOES POR CARACTERISTICA ---\n");
    printf("1 - Por ID do jogador\n");
    printf("2 - Por ID do personagem\n");
    printf("3 - A partir de um numero de sessao\n");
    printf("4 - A partir de uma data (DD/MM/AAAA)\n");
    printf("0 - Voltar\n");
    printf("Escolha: ");
    scanf("%d", &opc);
    limparBuffer();

    if (opc == 1) {
        printf("Digite o ID do jogador: ");
        lerTexto(idBusca, 22);
        consultarSessoesPorJogador(sessao, qtdSessoes, jogador, qtdJogadores,
                                   personagem, qtdPersonagens, idBusca);
    } else if (opc == 2) {
        printf("Digite o ID do personagem: ");
        lerTexto(idBusca, 22);
        consultarSessoesPorPersonagem(sessao, qtdSessoes, jogador, qtdJogadores,
                                      personagem, qtdPersonagens, idBusca);
    } else if (opc == 3) {
        printf("Digite o numero inicial da sessao: ");
        scanf("%d", &valor);
        limparBuffer();
        consultarSessoesPorNumero(sessao, qtdSessoes, jogador, qtdJogadores,
                                  personagem, qtdPersonagens, valor);
    } else if (opc == 4) {
        printf("Digite a data inicial (DD/MM/AAAA): ");
        valor = lerData();
        consultarSessoesPorData(sessao, qtdSessoes, jogador, qtdJogadores,
                                personagem, qtdPersonagens, valor);
    } else if (opc != 0) {
        printf("Opcao invalida!\n");
    }
}


// RELATORIOS EM ARQUIVO TEXTO (ITEM 5G)

void escreverSessaoRelatorio(FILE *arq, Sessao s, Jogador *jogador, int qtdJogadores,
                             Personagem *personagem, int qtdPersonagens) {
    int posJog = buscarJogador(jogador, qtdJogadores, s.ID_jogador);
    int posPers = buscarPersonagem(personagem, qtdPersonagens, s.ID_personagem);
    char cNome[30], eNome[30];

    fprintf(arq, "--------------------------------------------------\n");
    fprintf(arq, "SESSAO #%d\n", s.numero);
    fprintf(arq, "  Data da sessao: ");
    escreverData(arq, s.data_sessao);
    fprintf(arq, "\n");
    fprintf(arq, "  Experiencia recebida: %.2f\n", s.exp_recebida);
    fprintf(arq, "  Dano causado: %d\n", s.dano_causado);

    fprintf(arq, "\n  [Dados do Jogador]\n");
    if (posJog != -1) {
        fprintf(arq, "  ID: %s\n", jogador[posJog].ID_jogador);
        fprintf(arq, "  Nome: %s\n", jogador[posJog].nome);
        fprintf(arq, "  E-mail: %s\n", jogador[posJog].email);
        fprintf(arq, "  Data de registro: ");
        escreverData(arq, jogador[posJog].data_registro);
        fprintf(arq, "\n");
    } else {
        fprintf(arq, "  ID: %s (cadastro nao encontrado)\n", s.ID_jogador);
    }

    fprintf(arq, "\n  [Dados do Personagem]\n");
    if (posPers != -1) {
        nomeClasse(personagem[posPers].classe, cNome);
        nomeEspecie(personagem[posPers].especie, eNome);
        fprintf(arq, "  ID: %s\n", personagem[posPers].ID_personagem);
        fprintf(arq, "  Nome: %s\n", personagem[posPers].nome);
        fprintf(arq, "  Classe: %s | Especie: %s\n", cNome, eNome);
        fprintf(arq, "  Nivel: %d | Exp atual: %.2f\n",
                personagem[posPers].nivel, personagem[posPers].exp);
        fprintf(arq, "  Atributos -> Forca: %.2f | Agilidade: %.2f | Magia: %.2f\n",
                personagem[posPers].stats.forca,
                personagem[posPers].stats.agilidade,
                personagem[posPers].stats.magia);
    } else {
        fprintf(arq, "  ID: %s (cadastro nao encontrado)\n", s.ID_personagem);
    }
    fprintf(arq, "--------------------------------------------------\n\n");
}

void relatorioPorJogador(Sessao *sessao, int qtdSessoes,
                         Jogador *jogador, int qtdJogadores,
                         Personagem *personagem, int qtdPersonagens,
                         char idJog[]) {
    FILE *arq = fopen("relatorio_jogador.txt", "w");
    int cont = 0;

    if (arq == NULL) {
        printf("Erro ao criar o arquivo relatorio_jogador.txt!\n");
        return;
    }

    fprintf(arq, "==================================================\n");
    fprintf(arq, "     RELATORIO DE SESSOES POR JOGADOR (RPGCSM)\n");
    fprintf(arq, "     Filtro - ID do Jogador: %s\n", idJog);
    fprintf(arq, "==================================================\n\n");

    for (int i = 0; i < qtdSessoes; i++) {
        if (strcmp(sessao[i].ID_jogador, idJog) == 0) {
            escreverSessaoRelatorio(arq, sessao[i], jogador, qtdJogadores,
                                    personagem, qtdPersonagens);
            cont++;
        }
    }

    if (cont == 0) {
        fprintf(arq, "Nenhuma sessao encontrada para o jogador informado.\n");
    } else {
        fprintf(arq, "Total de sessoes no relatorio: %d\n", cont);
    }

    fclose(arq);
    printf("Relatorio salvo em 'relatorio_jogador.txt' (%d sessao(oes)).\n", cont);
}

void relatorioPorPersonagem(Sessao *sessao, int qtdSessoes,
                            Jogador *jogador, int qtdJogadores,
                            Personagem *personagem, int qtdPersonagens,
                            char idPers[]) {
    FILE *arq = fopen("relatorio_personagem.txt", "w");
    int cont = 0;

    if (arq == NULL) {
        printf("Erro ao criar o arquivo relatorio_personagem.txt!\n");
        return;
    }

    fprintf(arq, "==================================================\n");
    fprintf(arq, "   RELATORIO DE SESSOES POR PERSONAGEM (RPGCSM)\n");
    fprintf(arq, "   Filtro - ID do Personagem: %s\n", idPers);
    fprintf(arq, "==================================================\n\n");

    for (int i = 0; i < qtdSessoes; i++) {
        if (strcmp(sessao[i].ID_personagem, idPers) == 0) {
            escreverSessaoRelatorio(arq, sessao[i], jogador, qtdJogadores,
                                    personagem, qtdPersonagens);
            cont++;
        }
    }

    if (cont == 0) {
        fprintf(arq, "Nenhuma sessao encontrada para o personagem informado.\n");
    } else {
        fprintf(arq, "Total de sessoes no relatorio: %d\n", cont);
    }

    fclose(arq);
    printf("Relatorio salvo em 'relatorio_personagem.txt' (%d sessao(oes)).\n", cont);
}

void relatorioPorNumeroSessao(Sessao *sessao, int qtdSessoes,
                              Jogador *jogador, int qtdJogadores,
                              Personagem *personagem, int qtdPersonagens,
                              int numMin) {
    FILE *arq = fopen("relatorio_sessoes.txt", "w");
    int cont = 0;

    if (arq == NULL) {
        printf("Erro ao criar o arquivo relatorio_sessoes.txt!\n");
        return;
    }

    fprintf(arq, "==================================================\n");
    fprintf(arq, "   RELATORIO DE SESSOES A PARTIR DE NUMERO\n");
    fprintf(arq, "   Filtro - Sessoes a partir do numero: %d\n", numMin);
    fprintf(arq, "==================================================\n\n");

    for (int i = 0; i < qtdSessoes; i++) {
        if (sessao[i].numero >= numMin) {
            escreverSessaoRelatorio(arq, sessao[i], jogador, qtdJogadores,
                                    personagem, qtdPersonagens);
            cont++;
        }
    }

    if (cont == 0) {
        fprintf(arq, "Nenhuma sessao encontrada a partir do numero informado.\n");
    } else {
        fprintf(arq, "Total de sessoes no relatorio: %d\n", cont);
    }

    fclose(arq);
    printf("Relatorio salvo em 'relatorio_sessoes.txt' (%d sessao(oes)).\n", cont);
}

void menuRelatorios(Sessao *sessao, int qtdSessoes,
                    Jogador *jogador, int qtdJogadores,
                    Personagem *personagem, int qtdPersonagens) {
    int opc, numMin;
    char idBusca[22];

    printf("\n--- GERAR RELATORIO DE SESSOES (.TXT) ---\n");
    printf("1 - Relatorio por ID do jogador\n");
    printf("2 - Relatorio por ID do personagem\n");
    printf("3 - Relatorio a partir de um numero de sessao\n");
    printf("0 - Voltar\n");
    printf("Escolha: ");
    scanf("%d", &opc);
    limparBuffer();

    if (opc == 1) {
        printf("Digite o ID do jogador: ");
        lerTexto(idBusca, 22);
        relatorioPorJogador(sessao, qtdSessoes, jogador, qtdJogadores,
                            personagem, qtdPersonagens, idBusca);
    } else if (opc == 2) {
        printf("Digite o ID do personagem: ");
        lerTexto(idBusca, 22);
        relatorioPorPersonagem(sessao, qtdSessoes, jogador, qtdJogadores,
                               personagem, qtdPersonagens, idBusca);
    } else if (opc == 3) {
        printf("Digite o numero inicial da sessao: ");
        scanf("%d", &numMin);
        limparBuffer();
        relatorioPorNumeroSessao(sessao, qtdSessoes, jogador, qtdJogadores,
                                 personagem, qtdPersonagens, numMin);
    } else if (opc != 0) {
        printf("Opcao invalida!\n");
    }
}
