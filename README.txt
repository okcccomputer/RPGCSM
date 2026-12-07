============================================================
  RPGCSM - Gerenciador de Personagens e Sessoes de RPG
  FACOM32201 - Algoritmos e Programacao II (UFU)
  Prof. Dr. Thiago Pirola Ribeiro - Turma 2026-2
============================================================

INTEGRANTES DO GRUPO:
- David de Oliveira Goncalves       | Matricula: 12611BSI222
- Eduardo Caetano de Araujo         | Matricula: 12611BSI223
- Felipe Kendy Mori                 | Matricula: 12611BSI202
- Rubens Ramos del Padre            | Matricula: 12611BSI216
- Thiago Brito Almeida Santos       | Matricula: 12411BSI280

------------------------------------------------------------
ARQUIVOS DO PROJETO:
- RPGCSM.c         : Programa principal (menu e controle geral)
- rpgstructs.h     : Definicao das structs (Atributos, Jogador, Personagem, Sessao)
- rpgfunc.h        : Prototipos das funcoes e constantes (BLOCO = 5)
- rpgfunc.c        : Implementacao dos CRUDs, alocacao dinamica, validacoes,
                     persistencia binaria, consultas filtradas e relatorios .txt
- jogadores.bin    : Arquivo binario pre-preenchido com 10 jogadores
- personagens.bin  : Arquivo binario pre-preenchido com 10 personagens
- sessoes.bin      : Arquivo binario pre-preenchido com 12 sessoes
- .vscode/tasks.json : Configuracao de compilacao para o Visual Studio Code

------------------------------------------------------------
COMO COMPILAR E EXECUTAR:

Pelo terminal (Linux ou Windows com MinGW/gcc):
  gcc RPGCSM.c rpgfunc.c -o RPGCSM

Para executar:
  Linux   : ./RPGCSM
  Windows : RPGCSM.exe

Pelo Visual Studio Code:
  Abra a pasta do projeto no VS Code e execute a task de build
  (Ctrl+Shift+B) configurada em .vscode/tasks.json.

------------------------------------------------------------
OBSERVACOES DE USO:
- Os arquivos jogadores.bin, personagens.bin e sessoes.bin devem estar
  no mesmo diretorio de onde o executavel for rodado para carregar os
  registros pre-preenchidos automaticamente.
- As datas sao digitadas e exibidas no formato DD/MM/AAAA (ex: 08/11/2026),
  sendo armazenadas internamente no inteiro AAAAMMDD para comparacao cronologica.
- Classes validas (1 a 8):
  1-Guerreiro, 2-Patrulheiro, 3-Mago, 4-Clerigo,
  5-Paladino, 6-Barbaro, 7-Bruxo, 8-Druida.
- Especies validas (1 a 8):
  1-Anao, 2-Humano, 3-Elfo, 4-Orc,
  5-Tiefling, 6-Halfling, 7-Draconato, 8-Gnomo.
- Os relatorios gerados pela opcao 17 sao salvos na mesma pasta do programa:
  relatorio_jogador.txt, relatorio_personagem.txt e relatorio_sessoes.txt.
