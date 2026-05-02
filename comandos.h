#ifndef COMANDOS_H
#define COMANDOS_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <conio.h>
#include <conio2.h>

// quantidade maxima de caracteres por linha
#define MAX_LINHA 78

// quantidade de linhas visiveis dentro da area do editor
#define LINHAS_TELA 21

// so pra deixar o codigo mais legivel
#define TRUE 1
#define FALSE 0

// codigos das teclas especiais
// isso evita ficar jogando numero solto no codigo kkk
#define TEC_CIMA 72
#define TEC_BAIXO 80
#define TEC_ESQ 75
#define TEC_DIR 77
#define TEC_HOME 71
#define TEC_END 79
#define TEC_PGUP 73
#define TEC_PGDN 81
#define TEC_INS 82
#define TEC_DEL 83
#define TEC_F2 60
#define TEC_F3 61
#define TEC_F4 62
#define TEC_F5 63
#define TEC_F10 68
#define TEC_F7 65

// marca interna do negrito
// o programa usa o ascii 21 pra saber onde o negrito comeca e termina
#define MARCA_NEGRITO 21

// nochar representa 1 unico caractere dentro de uma linha
// como a linha eh uma lista duplamente encadeada,
// cada letra aponta pra anterior e pra proxima
typedef struct NoChar
{
    char letra;
    struct NoChar *ant;
    struct NoChar *prox;
} NoChar;

// linha representa uma linha inteira do texto
// ela guarda:
// nro -> numero da linha
// inicio -> primeiro caractere real
// sentinela -> no especial que marca o final da linha
// ant/prox -> ligacao com a linha de cima e de baixo
typedef struct Linha
{
    int nro;
    NoChar *inicio;
    NoChar *sentinela;
    struct Linha *ant;
    struct Linha *prox;
} Linha;

// nopal eh a estrutura da lista generalizada do corretor
// cada no guarda uma letra de alguma palavra aprendida
//
// letra -> letra daquele ponto da palavra
// final -> diz se ali termina uma palavra valida
// prim -> aponta pro proximo nivel da palavra
// prox -> aponta pra outra opcao no mesmo nivel
typedef struct NoPal
{
    char letra;
    int final;
    struct NoPal *prim;
    struct NoPal *prox;
} NoPal;

// editor eh a estrutura principal do programa
// aqui fica guardado praticamente o estado inteiro do editor
typedef struct Editor
{
    // primeira linha do texto
    Linha *top;
    // ultima linha do texto
    Linha *bottom;
    // linha atual onde o cursor esta
    Linha *linhaAtual;
    // caractere atual onde o cursor esta posicionado
    NoChar *cursor;
    // coluna atual do cursor
    int col;
    // linha atual do cursor
    int lin;
    // controla se esta em modo insert ou overwrite
    int insertLigado;
    // primeira linha visivel na tela
    int topoTela;
    // configuracoes usadas no f5 exibir formatado
    int primeiraLinha;
    int recuoEsq;
    int recuoDir;
    // raiz da lista generalizada de palavras
    NoPal *palavras;
    // sugestao atual do corretor
    char sugestao[80];
    // nome do arquivo atual, limitado a 16 caracteres + '\0'
    char nomeArquivo[17];
} Editor;

/* =========================
   funcoes base do editor
   ========================= */

// cria um no de caractere
void criarNoChar(NoChar **novo, char c);

// cria uma linha vazia com sentinela
void criarLinhaVazia(Linha **nova, int numero);

// inicializa o editor inteiro
void inicializarEditor(Editor *ed);

// encadeia uma nova linha no fim do texto
void encadearLinhaAbaixo(Editor *ed);

// insere um caractere antes do cursor
void inserirAntesDoCursor(Editor *ed, char c);

// sobrescreve o caractere atual
void sobrescreverNoCursor(Editor *ed, char c);

// funcao principal de digitacao
void digitarCaractere(Editor *ed, char c);

// move pro inicio da linha
void irInicioLinha(Editor *ed);

// move pro fim da linha
void irFimLinha(Editor *ed);

// move o cursor uma casa pra direita
void moverDireita(Editor *ed);

// move o cursor uma casa pra esquerda
void moverEsquerda(Editor *ed);

// apaga antes do cursor
void backspace(Editor *ed);

// apaga em cima do cursor
void del(Editor *ed);

// conta o tamanho real da linha
void obterTamLinha(Linha *L, int *tam);

// libera os caracteres de uma linha
void liberarCharsLinha(Linha *L);

// limpa o texto inteiro do editor, mas mantem a estrutura pronta pra continuar usando
void limparTextoEditor(Editor *ed);

// junta com a linha anterior
void unirComLinhaAnterior(Editor *ed);

// junta com a linha seguinte
void unirComLinhaSeguinte(Editor *ed);

// pede nome do arquivo na tela
void pedirNomeArquivo(char nome[], char titulo[]);

// mostra uma mensagem simples em tela
void mostrarMensagem(char msg[]);

// abre um arquivo do disco
void abrirArquivo(Editor *ed);

// salva um arquivo no disco
void salvarArquivo(Editor *ed);

/* =========================
   lista generalizada
   ========================= */

// cria um no da lista generalizada
void criarNoPal(NoPal **novo, char c);

// procura uma letra entre os "irmaos" do mesmo nivel
void procurarIrmao(NoPal *lista, char c, NoPal **achou, NoPal **ant);

// insere uma palavra na lista generalizada
void inserirPalavraLG(NoPal **raiz, char palavra[]);

// deixa uma palavra em maiusculas
void normalizarPalavra(char s[]);

/* =========================
   navegacao e edicao
   ========================= */

// renumera as linhas depois de inserir/apagar/juntar
void renumerarLinhas(Editor *ed);

// cria uma linha abaixo da atual
void criarLinhaAbaixoDaAtual(Editor *ed);

// quebra a linha atual no ponto do cursor
void enterBasico(Editor *ed);

// posiciona o cursor em uma coluna especifica da linha
void posicionarNaColuna(Editor *ed, int alvo);

// sobe uma linha mantendo a coluna o maximo possivel
void subirLinha(Editor *ed);

// desce uma linha mantendo a coluna o maximo possivel
void descerLinha(Editor *ed);

// ajusta o topo da tela pra acompanhar o cursor
void ajustarTopoTela(Editor *ed);

// pega uma linha pelo numero dela
Linha *obterLinhaPorNumero(Editor *ed, int numero);

// sobe uma pagina
void pageUp(Editor *ed);

// desce uma pagina
void pageDown(Editor *ed);

// limpa uma linha da area interna da moldura
void limparLinhaTela(int y);

// desenha a tela principal do editor
void desenharTela(Editor *ed);

// quebra automatica quando a palavra nao cabe na linha
void quebrarLinhaNaDigitacao(Editor *ed, char c);

// le a tecla pressionada
void lerTecla(int *t1, int *t2);

// processa letra, enter, backspace e afins
void processarTeclaNormal(Editor *ed, int tecla);

// processa f2, f3, setas, del, home, end e afins
void processarTeclaEspecial(Editor *ed, int tecla, int *sair);

// prepara a tela do f5
void prepararTelaExibicao(Editor *ed, int pagina);

// espera comando na tela de exibicao
void esperarComandoExibicao(int *sair);

// insere a marca interna de negrito
void inserirMarcaNegrito(Editor *ed);

// pega o ultimo caractere visivel da linha
void obterUltimoVisivelLinha(Linha *L, char *ultimo);

// avanca uma linha na tela formatada
void avancarLinhaFormatada(Editor *ed, int *x, int *y, int *pagina, int *sair, int margem);

// imprime uma palavra na tela formatada
void imprimirPalavraFormatada(char palavra[], int tam, Editor *ed, int *x, int *y, int *pagina, int *sair, int margem, int *negrito);

// mostra o texto formatado no f5
void exibirTextoFormatado(Editor *ed);

// converte string pra minusculo
void stringParaMinusculas(char s[]);

// desenha um caractere no editor
void desenharCaractereEditor(char c);

// prototipo repetido no teu arquivo atual
void pedirNomeArquivo(char nome[], char titulo[]);

// diz se o caractere eh parte de palavra
int ehCaracterePalavra(char c);

// inverte string
void inverterString(char s[]);

// pega o prefixo atual antes do cursor
void obterPrefixoAtual(Editor *ed, char prefixo[]);

// conta quantas palavras existem numa lista
int contarPalavrasLista(NoPal *lista);

// conta quantas palavras existem a partir de um no
int contarPalavrasAPartirDoNo(NoPal *no);

// funcao antiga que ficou listada no teu .h
void montarSufixoUnico(NoPal *no, char sufixo[]);

// busca sugestao no corretor
void buscarSugestaoLG(NoPal *raiz, char prefixo[], char sugestao[]);

// atualiza a sugestao atual
void atualizarSugestao(Editor *ed);

// aprende a palavra atual
void aprenderPalavraAtual(Editor *ed);

// verifica se o cursor esta no fim da palavra
int cursorNoFimDaPalavra(Editor *ed);

// completa a sugestao atual
void completarSugestaoAtual(Editor *ed);

// libera a lista generalizada inteira
void liberarListaPalavras(NoPal *lista);

// reconstrui a lista generalizada lendo o texto
void reconstruirListaPalavras(Editor *ed);

/* =========================
   destruicao e finalizacao
   ========================= */

// libera todas as linhas do texto
void destruirTodasLinhas(Editor *ed);

// destroi o editor inteiro
void destruirEditor(Editor *ed);

/* =========================
   interface e nome do arquivo
   ========================= */

// define o nome do arquivo atual
void definirNomeArquivoAtual(Editor *ed, char nome[]);

// mostra o titulo la em cima com nome do arquivo
void mostrarTituloArquivo(char tituloBase[], char nomeArquivo[]);

// mostra o rodape colorido do editor
void mostrarRodapeEditor(void);

// mostra o rodape da exibicao formatada
void mostrarRodapeExibicao(Editor *ed, int pagina, int fim);

// espera esc na exibicao formatada
void esperarEscExibicao(void);

// cria um novo documento em branco
void novoArquivo(Editor *ed);

// mostra o corretor no rodape
void mostrarCorretor(Editor *ed);

// le o nome do arquivo com limite de tamanho
void lerNomeArquivoLimitado(char nome[], int x, int y, int max);

// limpa buffer de entrada
void limparBufferEntrada(void);

// valida se o nome do arquivo esta dentro do limite
int nomeArquivoDentroDoLimite(char nome[]);

// busca menor sufixo possivel na arvore do corretor
int buscarMenorSufixoRec(NoPal *lista, char atual[], char melhor[]);

// monta o menor sufixo encontrado
int montarMenorSufixo(NoPal *no, char sufixo[]);

#endif
