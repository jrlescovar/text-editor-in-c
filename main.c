#include "comandos.h"
#include "visual.h"

// cria um no de caractere novo
// cada letra do texto vira um no desse tipo
void criarNoChar(NoChar **novo, char c)
{
    *novo = (NoChar *)malloc(sizeof(NoChar));

    // se conseguiu alocar memoria, inicializa tudo certinho
    if (*novo != NULL)
    {
        (*novo)->letra = c;
        (*novo)->ant = NULL;
        (*novo)->prox = NULL;
    }
}

// cria uma linha vazia do editor
// essa linha ja nasce com um sentinela no final
// sentinela eh um no especial so pra marcar o fim da linha
void criarLinhaVazia(Linha **nova, int numero)
{
    NoChar *sent;

    *nova = (Linha *)malloc(sizeof(Linha));

    if (*nova != NULL)
    {
        criarNoChar(&sent, '\0');

        (*nova)->nro = numero;
        (*nova)->inicio = NULL;
        (*nova)->sentinela = sent;
        (*nova)->ant = NULL;
        (*nova)->prox = NULL;
    }
}

// inicializa o editor inteiro
// aqui comeca tudo vazio, com uma linha pronta pra digitar
void inicializarEditor(Editor *ed)
{
    Linha *l1;

    criarLinhaVazia(&l1, 1);

    // primeira e ultima linha sao a mesma no comeco
    ed->top = l1;
    ed->bottom = l1;

    // a linha atual eh essa linha inicial
    ed->linhaAtual = l1;

    // o cursor comeca no fim da linha vazia, ou seja, no sentinela
    ed->cursor = l1->sentinela;

    // posicao inicial do cursor
    ed->col = 1;
    ed->lin = 1;

    // comeca no modo insert
    ed->insertLigado = TRUE;

    // topo da tela comeca mostrando a primeira linha
    ed->topoTela = 1;

    // configuracoes usadas no f5 exibir formatado
    ed->primeiraLinha = 15;
    ed->recuoEsq = 5;
    ed->recuoDir = 75;

    // corretor comeca vazio
    ed->palavras = NULL;
    ed->sugestao[0] = '\0';

    // sem nome de arquivo ainda
    ed->nomeArquivo[0] = '\0';
}

// cria uma nova linha no fim do texto
// essa funcao eh mais util quando eu quero so ir empilhando linhas embaixo
void encadearLinhaAbaixo(Editor *ed)
{
    Linha *nova;

    criarLinhaVazia(&nova, ed->bottom->nro + 1);

    if (nova != NULL)
    {
        nova->ant = ed->bottom;
        ed->bottom->prox = nova;
        ed->bottom = nova;
    }
}

// insere um novo caractere exatamente antes do cursor
// isso eh o comportamento normal do modo insert
void inserirAntesDoCursor(Editor *ed, char c)
{
    NoChar *novo;
    Linha *L;

    L = ed->linhaAtual;
    criarNoChar(&novo, c);

    if (novo != NULL)
    {
        // o novo no vai apontar pro lugar onde o cursor estava
        novo->prox = ed->cursor;

        if (ed->cursor != NULL)
        {
            novo->ant = ed->cursor->ant;
            ed->cursor->ant = novo;
        }

        // se existia alguem antes, liga ele no novo no
        if (novo->ant != NULL)
        {
            novo->ant->prox = novo;
        }
        else
        {
            // se nao existia ninguem antes, esse novo vira o inicio da linha
            L->inicio = novo;
        }

        // depois de inserir, a coluna anda uma casa
        ed->col++;
    }
}

// sobrescreve o caractere atual
// isso eh usado quando o modo insert esta desligado
void sobrescreverNoCursor(Editor *ed, char c)
{
    // se nao estou no sentinela, troco o caractere atual
    if (ed->cursor != NULL && ed->cursor != ed->linhaAtual->sentinela)
    {
        ed->cursor->letra = c;
        ed->cursor = ed->cursor->prox;
        ed->col++;
    }
    else
    {
        // se estiver no fim da linha, nao tem o que sobrescrever
        // entao acaba inserindo mesmo
        inserirAntesDoCursor(ed, c);
    }
}

// essa funcao cuida da quebra automatica quando a linha enche
// a ideia eh evitar quebrar palavra no meio de forma feia
void quebrarLinhaNaDigitacao(Editor *ed, char c)
{
    NoChar *aux;
    NoChar *inicioPalavra;
    int deslocamento;
    int i;

    inicioPalavra = NULL;
    deslocamento = 0;

    // se estou digitando uma letra, tento mover a palavra inteira pra baixo
    if (ehCaracterePalavra(c) == TRUE)
    {
        aux = ed->cursor;

        // volta ate o inicio da palavra atual
        while (aux != NULL &&
               aux->ant != NULL &&
               ehCaracterePalavra(aux->ant->letra) == TRUE)
        {
            aux = aux->ant;
            deslocamento++;
        }

        inicioPalavra = aux;

        // se achei uma palavra no meio da linha, quebro a linha antes dela
        if (inicioPalavra != NULL &&
            inicioPalavra != ed->cursor &&
            inicioPalavra != ed->linhaAtual->inicio)
        {
            ed->cursor = inicioPalavra;
            enterBasico(ed);

            // depois reposiciono o cursor mais a frente dentro da palavra
            for (i = 0; i < deslocamento; i++)
            {
                moverDireita(ed);
            }
        }
        else
        {
            // se nao der pra mover a palavra inteira, quebra onde estiver mesmo
            enterBasico(ed);
        }

        // depois da quebra, insere o caractere normalmente
        if (ed->insertLigado == TRUE)
        {
            inserirAntesDoCursor(ed, c);
        }
        else
        {
            sobrescreverNoCursor(ed, c);
        }
    }
    else
    {
        // se nao eh letra, so quebra a linha
        enterBasico(ed);

        // se nao for espaco/tab, ainda insere esse caractere na linha nova
        if (c != ' ' && c != '\t')
        {
            if (ed->insertLigado == TRUE)
            {
                inserirAntesDoCursor(ed, c);
            }
            else
            {
                sobrescreverNoCursor(ed, c);
            }
        }
    }
}

// funcao principal da digitacao
// ela decide se vai inserir, sobrescrever ou quebrar a linha automaticamente
void digitarCaractere(Editor *ed, char c)
{
    int tamLinha;

    obterTamLinha(ed->linhaAtual, &tamLinha);

    // se estiver em overwrite e nao estiver no fim da linha, sobrescreve
    if (ed->insertLigado == FALSE && ed->cursor != ed->linhaAtual->sentinela)
    {
        sobrescreverNoCursor(ed, c);
    }
    // se ainda cabe na linha, digita normal
    else if (tamLinha < MAX_LINHA)
    {
        if (ed->insertLigado == TRUE)
        {
            inserirAntesDoCursor(ed, c);
        }
        else
        {
            sobrescreverNoCursor(ed, c);
        }
    }
    else
    {
        // se a linha ja lotou, chama a rotina de quebra automatica
        quebrarLinhaNaDigitacao(ed, c);
    }
}

// insere a marca interna do negrito
// o programa usa o ascii 21 pra marcar inicio/fim do trecho em negrito
void inserirMarcaNegrito(Editor *ed)
{
    digitarCaractere(ed, MARCA_NEGRITO);
}

// move o cursor pro inicio da linha atual
void irInicioLinha(Editor *ed)
{
    ed->cursor = ed->linhaAtual->inicio;
    ed->col = 1;

    // se a linha estiver vazia, o inicio dela eh o sentinela
    if (ed->cursor == NULL)
    {
        ed->cursor = ed->linhaAtual->sentinela;
    }
}

// move o cursor pro fim da linha atual
void irFimLinha(Editor *ed)
{
    NoChar *aux;
    int c;

    aux = ed->linhaAtual->inicio;
    c = 1;

    if (aux == NULL)
    {
        ed->cursor = ed->linhaAtual->sentinela;
        ed->col = 1;
    }
    else
    {
        // anda ate o fim contando a coluna
        while (aux != NULL && aux != ed->linhaAtual->sentinela)
        {
            c++;
            aux = aux->prox;
        }

        ed->cursor = ed->linhaAtual->sentinela;
        ed->col = c;
    }
}

// anda o cursor uma casa pra direita
void moverDireita(Editor *ed)
{
    if (ed->cursor != NULL && ed->cursor != ed->linhaAtual->sentinela)
    {
        ed->cursor = ed->cursor->prox;
        ed->col++;
    }
}

// anda o cursor uma casa pra esquerda
void moverEsquerda(Editor *ed)
{
    if (ed->cursor != NULL && ed->cursor->ant != NULL)
    {
        ed->cursor = ed->cursor->ant;
        ed->col--;
    }
}

// backspace apaga o caractere antes do cursor
// se estiver no inicio da linha, junta com a linha anterior
void backspace(Editor *ed)
{
    NoChar *apagar;

    if (ed->cursor != NULL && ed->cursor->ant != NULL)
    {
        apagar = ed->cursor->ant;

        if (apagar->ant != NULL)
        {
            apagar->ant->prox = ed->cursor;
        }
        else
        {
            ed->linhaAtual->inicio = ed->cursor;
        }

        ed->cursor->ant = apagar->ant;
        free(apagar);
        ed->col--;
    }
    else if (ed->linhaAtual->ant != NULL)
    {
        unirComLinhaAnterior(ed);
    }
}

// delete apaga o caractere em cima do cursor
// se estiver no fim da linha, junta com a proxima linha
void del(Editor *ed)
{
    NoChar *apagar;

    if (ed->cursor != NULL && ed->cursor != ed->linhaAtual->sentinela)
    {
        apagar = ed->cursor;
        ed->cursor = apagar->prox;

        if (apagar->ant != NULL)
        {
            apagar->ant->prox = apagar->prox;
        }
        else
        {
            ed->linhaAtual->inicio = apagar->prox;
        }

        if (apagar->prox != NULL)
        {
            apagar->prox->ant = apagar->ant;
        }

        free(apagar);
    }
    else if (ed->linhaAtual->prox != NULL)
    {
        unirComLinhaSeguinte(ed);
    }
}

// cria um no da lista generalizada do corretor
void criarNoPal(NoPal **novo, char c)
{
    *novo = (NoPal *)malloc(sizeof(NoPal));

    if (*novo != NULL)
    {
        (*novo)->letra = c;
        (*novo)->final = FALSE;
        (*novo)->prim = NULL;
        (*novo)->prox = NULL;
    }
}

// procura uma letra no mesmo nivel da lista generalizada
// "irmao" aqui quer dizer outra opcao no mesmo nivel da arvore
void procurarIrmao(NoPal *lista, char c, NoPal **achou, NoPal **ant)
{
    *achou = NULL;
    *ant = NULL;

    while (lista != NULL && *achou == NULL)
    {
        if (lista->letra == c)
        {
            *achou = lista;
        }
        else
        {
            *ant = lista;
            lista = lista->prox;
        }
    }
}

// insere uma palavra completa na lista generalizada
// essa eh a base do corretor/auto completar
void inserirPalavraLG(NoPal **raiz, char palavra[])
{
    int i, tam;
    NoPal *atual;
    NoPal *achou;
    NoPal *ant;
    NoPal *novo;
    NoPal **listaAtual;

    tam = strlen(palavra);
    listaAtual = raiz;
    atual = NULL;

    for (i = 0; i < tam; i++)
    {
        procurarIrmao(*listaAtual, palavra[i], &achou, &ant);

        if (achou == NULL)
        {
            criarNoPal(&novo, palavra[i]);

            if (novo != NULL)
            {
                if (*listaAtual == NULL)
                {
                    *listaAtual = novo;
                }
                else
                {
                    ant->prox = novo;
                }

                atual = novo;
            }
        }
        else
        {
            atual = achou;
        }

        if (atual != NULL)
        {
            listaAtual = &(atual->prim);
        }
    }

    // marca que ali termina uma palavra valida
    if (atual != NULL)
    {
        atual->final = TRUE;
    }
}

// converte string pra minusculas
// isso eh usado pra mostrar sugestao mais bonitinha no rodape
void stringParaMinusculas(char s[])
{
    int i;

    i = 0;

    while (s[i] != '\0')
    {
        s[i] = (char)tolower((unsigned char)s[i]);
        i++;
    }
}

// desenha o caractere no editor
// se for a marca de negrito, no teu terminal voce optou por mostrar "*"
// porque o simbolo real nao tava aparecendo direito
void desenharCaractereEditor(char c)
{
    if (c == MARCA_NEGRITO)
    {
        //printf("%c",21); nao ta saindo o simbolo  §  no meu terminal
        printf("*");
    }
    else
    {
        printf("%c", c);
    }
}

// diz se um caractere faz parte de palavra pro corretor
// no teu caso, so letras entram como palavra

// verifica se o caractere eh letra
int ehCaracterePalavra(char c)
{
    if (isalpha((unsigned char)c))
    {
        return TRUE;
    }

    return FALSE;
}

// inverte uma string
// isso aqui eh util porque o prefixo eh pego voltando a partir do cursor
void inverterString(char s[])
{
    int i;
    int j;
    char aux;

    j = strlen(s) - 1;
    i = 0;

    while (i < j)
    {
        aux = s[i];
        s[i] = s[j];
        s[j] = aux;
        i++;
        j--;
    }
}

// pega o prefixo atual da palavra antes do cursor
// exemplo:
// se o usuario digitou "pri", essa funcao tenta montar "PRI"
void obterPrefixoAtual(Editor *ed, char prefixo[])
{
    NoChar *aux;
    int tam;

    tam = 0;
    prefixo[0] = '\0';

    aux = ed->cursor;

    if (aux != NULL)
    {
        aux = aux->ant;
    }

    // vai voltando enquanto os caracteres forem letras
    while (aux != NULL && ehCaracterePalavra(aux->letra))
    {
        if (tam < 79)
        {
            prefixo[tam] = (char)toupper((unsigned char)aux->letra);
            tam++;
        }

        aux = aux->ant;
    }

    prefixo[tam] = '\0';
    inverterString(prefixo);
}

// conta quantas palavras finais existem em uma lista da arvore
int contarPalavrasLista(NoPal *lista)
{
    int total;

    total = 0;

    while (lista != NULL)
    {
        if (lista->final == TRUE)
        {
            total++;
        }

        total = total + contarPalavrasLista(lista->prim);
        lista = lista->prox;
    }

    return total;
}

// conta quantas palavras existem a partir de um no especifico
int contarPalavrasAPartirDoNo(NoPal *no)
{
    int total;

    total = 0;

    if (no != NULL)
    {
        if (no->final == TRUE)
        {
            total++;
        }

        total = total + contarPalavrasLista(no->prim);
    }

    return total;
}

// funcao antiga da logica de sufixo unico
// acabou ficando no codigo porque em algum momento foi usada no corretor
void montarSufixoUnico(NoPal *no, char sufixo[])
{
    NoPal *filho;
    int pos;

    filho = NULL;
    pos = strlen(sufixo);

    if (no != NULL)
    {
        if (no->prim != NULL)
        {
            filho = no->prim;

            while (filho != NULL && contarPalavrasAPartirDoNo(filho) == 0)
            {
                filho = filho->prox;
            }

            if (filho != NULL)
            {
                sufixo[pos] = filho->letra;
                sufixo[pos + 1] = '\0';
                montarSufixoUnico(filho, sufixo);
            }
        }
    }
}

// busca uma sugestao no corretor a partir do prefixo digitado
void buscarSugestaoLG(NoPal *raiz, char prefixo[], char sugestao[])
{
    NoPal *lista;
    NoPal *achou;
    NoPal *ant;
    NoPal *atual;
    char sufixo[80];
    int i;

    sugestao[0] = '\0';
    sufixo[0] = '\0';
    atual = NULL;
    lista = raiz;

    if (strlen(prefixo) > 0)
    {
        i = 0;

        // percorre a arvore seguindo as letras do prefixo
        while (prefixo[i] != '\0' && lista != NULL)
        {
            procurarIrmao(lista, prefixo[i], &achou, &ant);

            if (achou != NULL)
            {
                atual = achou;
                lista = atual->prim;
                i++;
            }
            else
            {
                atual = NULL;
                lista = NULL;
            }
        }

        // se achei o prefixo, tenta achar o menor sufixo possivel
        if (atual != NULL)
        {
            if (montarMenorSufixo(atual, sufixo) == TRUE)
            {
                strcpy(sugestao, prefixo);
                strcat(sugestao, sufixo);
                stringParaMinusculas(sugestao);
            }
        }
    }
}

// busca recursivamente o menor sufixo possivel
// essa parte ajuda o corretor a sugerir primeiro a palavra menor
int buscarMenorSufixoRec(NoPal *lista, char atual[], char melhor[])
{
    char proxAtual[80];
    int achou;
    int tamMelhor;
    int tamAtual;

    achou = FALSE;

    while (lista != NULL)
    {
        strcpy(proxAtual, atual);
        tamAtual = strlen(proxAtual);

        if (tamAtual < 79)
        {
            proxAtual[tamAtual] = lista->letra;
            proxAtual[tamAtual + 1] = '\0';

            if (lista->final == TRUE)
            {
                if (melhor[0] == '\0' || strlen(proxAtual) < strlen(melhor))
                {
                    strcpy(melhor, proxAtual);
                }

                achou = TRUE;
            }

            if (buscarMenorSufixoRec(lista->prim, proxAtual, melhor) == TRUE)
            {
                achou = TRUE;
            }
        }

        lista = lista->prox;
    }

    return achou;
}

// funcao de apoio pra montar o menor sufixo a partir de um no
int montarMenorSufixo(NoPal *no, char sufixo[])
{
    char atual[80];

    sufixo[0] = '\0';
    atual[0] = '\0';

    if (no == NULL)
    {
        return FALSE;
    }

    return buscarMenorSufixoRec(no->prim, atual, sufixo);
}

// atualiza a sugestao do corretor no rodape
// toda vez que o usuario digita, move cursor, apaga etc
void atualizarSugestao(Editor *ed)
{
    char prefixo[80];

    prefixo[0] = '\0';
    ed->sugestao[0] = '\0';

    obterPrefixoAtual(ed, prefixo);

    if (strlen(prefixo) > 0)
    {
        buscarSugestaoLG(ed->palavras, prefixo, ed->sugestao);
    }
}

// quando o usuario termina uma palavra, essa funcao faz o corretor "aprender" ela
void aprenderPalavraAtual(Editor *ed)
{
    char palavra[80];

    palavra[0] = '\0';
    obterPrefixoAtual(ed, palavra);

    if (strlen(palavra) > 2)
    {
        inserirPalavraLG(&(ed->palavras), palavra);
    }
}

// verifica se o cursor esta no fim de uma palavra
// isso ajuda a decidir se o enter vai completar a sugestao ou quebrar linha
int cursorNoFimDaPalavra(Editor *ed)
{
    if (ed->cursor == NULL)
    {
        return TRUE;
    }

    if (ed->cursor == ed->linhaAtual->sentinela)
    {
        return TRUE;
    }

    if (ehCaracterePalavra(ed->cursor->letra))
    {
        return FALSE;
    }

    return TRUE;
}

// completa o resto da sugestao atual
// exemplo: se escrevi "pri" e a sugestao eh "printf", ele digita o resto sozinho
void completarSugestaoAtual(Editor *ed)
{
    char prefixo[80];
    int i;
    int inicio;

    prefixo[0] = '\0';
    obterPrefixoAtual(ed, prefixo);
    inicio = strlen(prefixo);
    i = inicio;

    while (ed->sugestao[i] != '\0')
    {
        digitarCaractere(ed, ed->sugestao[i]);
        i++;
    }
}

// libera toda a memoria da lista generalizada
void liberarListaPalavras(NoPal *lista)
{
    NoPal *aux;
    NoPal *apagar;

    aux = lista;

    while (aux != NULL)
    {
        liberarListaPalavras(aux->prim);
        apagar = aux;
        aux = aux->prox;
        free(apagar);
    }
}

// reconstrui toda a lista generalizada lendo o texto inteiro
// isso eh muito util depois de abrir um arquivo
void reconstruirListaPalavras(Editor *ed)
{
    Linha *L;
    NoChar *C;
    char palavra[80];
    int tam;

    if (ed->palavras != NULL)
    {
        liberarListaPalavras(ed->palavras);
        ed->palavras = NULL;
    }

    palavra[0] = '\0';
    tam = 0;
    L = ed->top;

    while (L != NULL)
    {
        C = L->inicio;

        while (C != NULL && C != L->sentinela)
        {
            if (ehCaracterePalavra(C->letra))
            {
                if (tam < 79)
                {
                    palavra[tam] = (char)toupper((unsigned char)C->letra);
                    tam++;
                    palavra[tam] = '\0';
                }
            }
            else
            {
                if (tam > 2)
                {
                    inserirPalavraLG(&(ed->palavras), palavra);
                }

                palavra[0] = '\0';
                tam = 0;
            }

            C = C->prox;
        }

        if (tam > 2)
        {
            inserirPalavraLG(&(ed->palavras), palavra);
        }

        palavra[0] = '\0';
        tam = 0;
        L = L->prox;
    }
}

/* ========= proxima etapa ========= */

// renumera todas as linhas do texto
// sempre que cria/apaga/junta linhas, isso mantem os numeros corretos
void renumerarLinhas(Editor *ed)
{
    Linha *aux;
    int n;

    aux = ed->top;
    n = 1;

    while (aux != NULL)
    {
        aux->nro = n;
        aux = aux->prox;
        n++;
    }

    ed->lin = ed->linhaAtual->nro;
}

// conta quantos caracteres reais a linha tem
void obterTamLinha(Linha *L, int *tam)
{
    NoChar *aux;

    *tam = 0;
    aux = L->inicio;

    while (aux != NULL && aux != L->sentinela)
    {
        (*tam)++;
        aux = aux->prox;
    }
}

// libera todos os caracteres de uma linha
void liberarCharsLinha(Linha *L)
{
    NoChar *aux;
    NoChar *apagar;

    aux = L->inicio;

    while (aux != NULL && aux != L->sentinela)
    {
        apagar = aux;
        aux = aux->prox;
        free(apagar);
    }

    L->inicio = NULL;
    L->sentinela->ant = NULL;
}

// limpa o texto do editor, mas mantem o editor pronto pra continuar sendo usado
void limparTextoEditor(Editor *ed)
{
    Linha *aux;
    Linha *apagar;
    Linha *nova;
    NoPal *palavras;
    int insertLigado;
    int primeiraLinha;
    int recuoEsq;
    int recuoDir;

    // guarda configuracoes que precisam permanecer
    palavras = ed->palavras;
    insertLigado = ed->insertLigado;
    primeiraLinha = ed->primeiraLinha;
    recuoEsq = ed->recuoEsq;
    recuoDir = ed->recuoDir;

    aux = ed->top;

    while (aux != NULL)
    {
        apagar = aux;
        aux = aux->prox;

        liberarCharsLinha(apagar);
        free(apagar->sentinela);
        free(apagar);
    }

    criarLinhaVazia(&nova, 1);

    if (nova != NULL)
    {
        ed->top = nova;
        ed->bottom = nova;
        ed->linhaAtual = nova;
        ed->cursor = nova->sentinela;

        ed->col = 1;
        ed->lin = 1;
        ed->insertLigado = insertLigado;
        ed->topoTela = 1;

        ed->primeiraLinha = primeiraLinha;
        ed->recuoEsq = recuoEsq;
        ed->recuoDir = recuoDir;

        ed->palavras = palavras;
    }
    ed->sugestao[0] = '\0';
}

// libera todas as linhas do texto
void destruirTodasLinhas(Editor *ed)
{
    Linha *aux;
    Linha *apagar;

    aux = ed->top;

    while (aux != NULL)
    {
        apagar = aux;
        aux = aux->prox;

        liberarCharsLinha(apagar);
        free(apagar->sentinela);
        free(apagar);
    }

    ed->top = NULL;
    ed->bottom = NULL;
    ed->linhaAtual = NULL;
    ed->cursor = NULL;
}

// destruidor geral do editor
// libera texto e lista generalizada
void destruirEditor(Editor *ed)
{
    destruirTodasLinhas(ed);

    if (ed->palavras != NULL)
    {
        liberarListaPalavras(ed->palavras);
        ed->palavras = NULL;
    }

    ed->sugestao[0] = '\0';
    ed->col = 0;
    ed->lin = 0;
    ed->topoTela = 1;
}

// junta a linha atual com a linha anterior
// isso acontece por exemplo no backspace no inicio da linha
void unirComLinhaAnterior(Editor *ed)
{
    Linha *atual;
    Linha *anterior;
    Linha *proxima;
    NoChar *inicioMovido;
    NoChar *fimMovido;
    NoChar *fimAnterior;
    int tamAnterior;

    atual = ed->linhaAtual;
    anterior = atual->ant;
    proxima = atual->prox;

    inicioMovido = atual->inicio;
    fimMovido = atual->sentinela->ant;
    fimAnterior = anterior->sentinela->ant;

    obterTamLinha(anterior, &tamAnterior);
    ed->col = tamAnterior + 1;

    if (inicioMovido != NULL)
    {
        if (fimAnterior != NULL)
        {
            fimAnterior->prox = inicioMovido;
            inicioMovido->ant = fimAnterior;
        }
        else
        {
            anterior->inicio = inicioMovido;
            inicioMovido->ant = NULL;
        }

        fimMovido->prox = anterior->sentinela;
        anterior->sentinela->ant = fimMovido;
        ed->cursor = inicioMovido;
    }
    else
    {
        ed->cursor = anterior->sentinela;
    }

    anterior->prox = proxima;

    if (proxima != NULL)
    {
        proxima->ant = anterior;
    }
    else
    {
        ed->bottom = anterior;
    }

    free(atual->sentinela);
    free(atual);

    ed->linhaAtual = anterior;
    renumerarLinhas(ed);
    ajustarTopoTela(ed);
}

// junta a linha atual com a proxima
// isso acontece por exemplo no del no fim da linha
void unirComLinhaSeguinte(Editor *ed)
{
    Linha *atual;
    Linha *proxima;
    Linha *depois;
    NoChar *inicioMovido;
    NoChar *fimMovido;
    NoChar *fimAtual;

    atual = ed->linhaAtual;
    proxima = atual->prox;
    depois = proxima->prox;

    inicioMovido = proxima->inicio;
    fimMovido = proxima->sentinela->ant;
    fimAtual = atual->sentinela->ant;

    if (inicioMovido != NULL)
    {
        if (fimAtual != NULL)
        {
            fimAtual->prox = inicioMovido;
            inicioMovido->ant = fimAtual;
        }
        else
        {
            atual->inicio = inicioMovido;
            inicioMovido->ant = NULL;
        }

        fimMovido->prox = atual->sentinela;
        atual->sentinela->ant = fimMovido;
        ed->cursor = inicioMovido;
    }
    else
    {
        ed->cursor = atual->sentinela;
    }

    atual->prox = depois;

    if (depois != NULL)
    {
        depois->ant = atual;
    }
    else
    {
        ed->bottom = atual;
    }

    free(proxima->sentinela);
    free(proxima);

    renumerarLinhas(ed);
    ajustarTopoTela(ed);
}

// limpa o restante do buffer padrao
void limparBufferEntrada(void)
{
    int c;

    c = getchar();

    while (c != '\n' && c != EOF)
    {
        c = getchar();
    }
}

// verifica se o nome do arquivo esta dentro do limite
// no teu caso, maximo 16 caracteres
int nomeArquivoDentroDoLimite(char nome[])
{
    if (strlen(nome) > 16)
    {
        return FALSE;
    }

    return TRUE;
}

// le o nome do arquivo em modo limitado
// aqui a pessoa nao consegue digitar mais do que o maximo
// e ainda pode apertar esc pra voltar
void lerNomeArquivoLimitado(char nome[], int x, int y, int max)
{
    int t;
    int tam;

    tam = 0;
    nome[0] = '\0';

    gotoxy(x, y);

    while (1)
    {
        t = getch();

        // esc cancela a operacao
        if (t == 27)
        {
            nome[0] = '\0';
            break;
        }
        // enter confirma
        else if (t == 13)
        {
            nome[tam] = '\0';
            break;
        }
        // backspace apaga um caractere
        else if (t == 8)
        {
            if (tam > 0)
            {
                tam--;
                nome[tam] = '\0';

                gotoxy(x + tam, y);
                putch(' ');
                gotoxy(x + tam, y);
            }
        }
        // caractere normal entra se ainda couber
        else if (isprint(t))
        {
            if (tam < max)
            {
                nome[tam] = (char)t;
                tam++;
                nome[tam] = '\0';

                putch((char)t);
            }
        }
    }
}

// mostra a tela para digitar nome do arquivo
// usada tanto no abrir quanto no salvar
void pedirNomeArquivo(char nome[], char titulo[])
{
    nome[0] = '\0';

    clrscr();
    padrao();

    Moldura(1, 1, 80, 23);
    Moldura(20, 8, 60, 15);

    gotoxy(3, 1);
    printf(" Editor de Texto ");

    gotoxy(22, 9);
    printf("%s", titulo);

    gotoxy(22, 10);
    printf("------------------------------");

    gotoxy(22, 11);
    printf("Nome do Arquivo (max 16):");

    gotoxy(22, 13);
    printf("> ");

    gotoxy(21, 16);
    textcolor(12);
    printf("ESC - Voltar");
    textcolor(7);

    lerNomeArquivoLimitado(nome, 24, 13, 16);
}

// mostra uma mensagem centralizada em uma caixinha
void mostrarMensagem(char msg[])
{
    clrscr();
    padrao();

    Moldura(1, 1, 80, 23);
    Moldura(18, 9, 63, 15);

    gotoxy(3, 1);
    printf(" Editor de Texto ");

    gotoxy(20, 11);
    printf("%s", msg);

    gotoxy(20, 13);
    printf("Pressione qualquer tecla...");
    getch();
}

// limpa uma linha inteira do console
// usada mais no rodape
void limparLinhaConsole(int y)
{
    int i;

    gotoxy(1, y);

    for (i = 1; i <= 80; i++)
    {
        putch(' ');
    }
}

// define o nome atual do arquivo para mostrar la no topo
// para no ponto do '.' ou em 16 caracteres
void definirNomeArquivoAtual(Editor *ed, char nome[])
{
    int i;

    i = 0;

    while (nome[i] != '\0' && nome[i] != '.' && i < 16)
    {
        ed->nomeArquivo[i] = nome[i];
        i++;
    }

    ed->nomeArquivo[i] = '\0';
}

// mostra o titulo no topo da moldura
// se tiver nome de arquivo, mostra junto
void mostrarTituloArquivo(char tituloBase[], char nomeArquivo[])
{
    gotoxy(3, 1);

    if (nomeArquivo[0] != '\0')
    {
        printf(" %s: %s ", tituloBase, nomeArquivo);
    }
    else
    {
        printf(" %s ", tituloBase);
    }
}

// mostra o rodape principal do editor com as funcoes e cores
void mostrarRodapeEditor(void)
{
    limparLinhaConsole(24);

    gotoxy(1, 24);

    textcolor(14);
    printf("F2");
    textcolor(7);
    printf(" Abrir  ");

    textcolor(14);
    printf("F3");
    textcolor(7);
    printf(" Salvar  ");

    textcolor(10);
    printf("F7");
    textcolor(7);
    printf(" Novo  ");

    textcolor(12);
    printf("F4");
    textcolor(7);
    printf(" Sair  ");

    textcolor(13);
    printf("F5");
    textcolor(7);
    printf(" Exibir  ");

    highvideo();
    printf("F10 Negrito");
    normvideo();
    textcolor(7);
}

// mostra o corretor no rodape
// a parte que ja foi digitada fica destacada
// e a parte que falta fica normal
void mostrarCorretor(Editor *ed)
{
    char prefixo[80];
    char resto[80];
    int i;
    int j;

    prefixo[0] = '\0';
    resto[0] = '\0';

    obterPrefixoAtual(ed, prefixo);
    stringParaMinusculas(prefixo);

    gotoxy(1, 25);
    printf("Linha:%d  Col:%d  Modo:%s  Corretor: ",
           ed->linhaAtual->nro,
           ed->col,
           ed->insertLigado == TRUE ? "INSERT" : "OVER");

    if (ed->sugestao[0] != '\0')
    {
        highvideo();
        printf("%s", prefixo);
        normvideo();

        i = strlen(prefixo);
        j = 0;

        while (ed->sugestao[i] != '\0' && j < 79)
        {
            resto[j] = ed->sugestao[i];
            i++;
            j++;
        }

        resto[j] = '\0';

        textcolor(7);
        printf("%s", resto);
        textcolor(7);
    }
    else
    {
        printf("-");
    }
}

// rodape usado no f5 exibir formatado
void mostrarRodapeExibicao(Editor *ed, int pagina, int fim)
{
    limparLinhaConsole(24);
    limparLinhaConsole(25);

    gotoxy(1, 24);

    if (fim == FALSE)
    {
        textcolor(7);
        printf("ENTER/ESPACO/PGDN: proxima pagina   ");
    }

    textcolor(12);
    printf("ESC - Sair/Voltar");
    textcolor(7);

    gotoxy(1, 25);
    printf("Pagina:%d  PrimeiraLinha:%d  RecuoEsq:%d  RecuoDir:%d",
           pagina,
           ed->primeiraLinha,
           ed->recuoEsq,
           ed->recuoDir);
}

// no final da exibicao formatada, ele espera so o esc pra voltar
void esperarEscExibicao(void)
{
    int t1;
    int t2;
    int fim;

    fim = FALSE;

    while (fim == FALSE)
    {
        lerTecla(&t1, &t2);

        if (t1 == 27)
        {
            fim = TRUE;
        }
    }
}

// cria um novo arquivo em branco
void novoArquivo(Editor *ed)
{
    limparTextoEditor(ed);

    if (ed->palavras != NULL)
    {
        liberarListaPalavras(ed->palavras);
        ed->palavras = NULL;
    }

    ed->sugestao[0] = '\0';
    ed->nomeArquivo[0] = '\0';
}

// prepara a tela do f5
void prepararTelaExibicao(Editor *ed, int pagina)
{
    int y;

    normvideo();
    clrscr();
    padrao();

    Moldura(1, 1, 80, 23);
    mostrarTituloArquivo("Exibicao Formatada", ed->nomeArquivo);

    for (y = 1; y <= LINHAS_TELA; y++)
    {
        limparLinhaTela(y);
    }

    mostrarRodapeExibicao(ed, pagina, FALSE);
}

// espera comando na tela formatada
// enter, espaco ou pgdn avancam
// esc sai/volta
void esperarComandoExibicao(int *sair)
{
    int t1;
    int t2;
    int fim;

    fim = FALSE;

    while (fim == FALSE)
    {
        lerTecla(&t1, &t2);

        if (t1 == 13 || t1 == ' ')
        {
            fim = TRUE;
        }
        else if ((t1 == 0 || t1 == 224) && t2 == TEC_PGDN)
        {
            fim = TRUE;
        }
        else if (t1 == 27)
        {
            *sair = TRUE;
            fim = TRUE;
        }
    }
}

// pega o ultimo caractere visivel de uma linha
// isso eh usado pra decidir quando um paragrafo termina no f5
void obterUltimoVisivelLinha(Linha *L, char *ultimo)
{
    NoChar *aux;

    *ultimo = '\0';
    aux = L->inicio;

    while (aux != NULL && aux != L->sentinela)
    {
        if (aux->letra != ' ' && aux->letra != '\t' && aux->letra != MARCA_NEGRITO)
        {
            *ultimo = aux->letra;
        }

        aux = aux->prox;
    }
}

// avanca uma linha dentro da exibicao formatada
// se passar da ultima linha visivel, vai pra proxima pagina
void avancarLinhaFormatada(Editor *ed, int *x, int *y, int *pagina, int *sair, int margem)
{
    *y = *y + 1;
    *x = margem;

    if (*y > LINHAS_TELA)
    {
        mostrarRodapeExibicao(ed, *pagina, FALSE);
        esperarComandoExibicao(sair);

        if (*sair == FALSE)
        {
            *pagina = *pagina + 1;
            prepararTelaExibicao(ed, *pagina);
            *y = 1;
            *x = margem;
        }
    }
}

// imprime uma palavra na exibicao formatada
// respeitando recuo, quebra de linha e negrito
void imprimirPalavraFormatada(char palavra[], int tam, Editor *ed, int *x, int *y, int *pagina, int *sair, int margem, int *negrito)
{
    int i;
    int margemLocal;

    margemLocal = margem;

    // se nao cabe mais na linha, quebra antes de imprimir
    if (*x > margemLocal && *x + tam > ed->recuoDir + 1)
    {
        avancarLinhaFormatada(ed, x, y, pagina, sair, ed->recuoEsq);
        margemLocal = ed->recuoEsq;
    }

    // coloca espaco entre palavras quando precisa
    if (*sair == FALSE && *x > margemLocal)
    {
        gotoxy(*x + 1, *y + 1);
        putch(' ');
        *x = *x + 1;
    }

    i = 0;

    while (palavra[i] != '\0' && *sair == FALSE)
    {
        // marca de negrito liga/desliga o destaque
        if (palavra[i] == MARCA_NEGRITO)
        {
            if (*negrito == FALSE)
            {
                *negrito = TRUE;
                highvideo();
            }
            else
            {
                *negrito = FALSE;
                normvideo();
            }
        }
        else
        {
            // se passou do recuo direito, quebra a linha
            if (*x > ed->recuoDir)
            {
                avancarLinhaFormatada(ed, x, y, pagina, sair, ed->recuoEsq);
                margemLocal = ed->recuoEsq;
            }

            if (*sair == FALSE)
            {
                gotoxy(*x + 1, *y + 1);

                if (*negrito == TRUE)
                {
                    highvideo();
                }
                else
                {
                    normvideo();
                }

                putch(palavra[i]);
                *x = *x + 1;
            }
        }

        i++;
    }
}

// f5 exibir formatado
// essa funcao percorre o texto e remonta ele como paragrafo formatado
void exibirTextoFormatado(Editor *ed)
{
    Linha *L;
    NoChar *C;
    char palavra[120];
    char ultimo;
    int tamPalavra;
    int margemAtual;
    int x;
    int y;
    int pagina;
    int sair;
    int negrito;
    int i;

    palavra[0] = '\0';
    tamPalavra = 0;
    margemAtual = ed->primeiraLinha;
    x = margemAtual;
    y = 1;
    pagina = 1;
    sair = FALSE;
    negrito = FALSE;

    prepararTelaExibicao(ed, pagina);

    L = ed->top;

    while (L != NULL && sair == FALSE)
    {
        obterUltimoVisivelLinha(L, &ultimo);

        C = L->inicio;
        palavra[0] = '\0';
        tamPalavra = 0;

        while (C != NULL && C != L->sentinela && sair == FALSE)
        {
            // quando acha separador, imprime a palavra acumulada
            if (C->letra == ' ' || C->letra == '\t')
            {
                if (palavra[0] != '\0')
                {
                    imprimirPalavraFormatada(palavra, tamPalavra, ed, &x, &y, &pagina, &sair, margemAtual, &negrito);
                    palavra[0] = '\0';
                    tamPalavra = 0;
                    margemAtual = ed->recuoEsq;
                }
            }
            else
            {
                i = strlen(palavra);

                if (i < 118)
                {
                    palavra[i] = C->letra;
                    palavra[i + 1] = '\0';

                    // a marca de negrito nao conta como largura visivel
                    if (C->letra != MARCA_NEGRITO)
                    {
                        tamPalavra++;
                    }
                }
            }

            C = C->prox;
        }

        // imprime a ultima palavra da linha, se existir
        if (palavra[0] != '\0' && sair == FALSE)
        {
            imprimirPalavraFormatada(palavra, tamPalavra, ed, &x, &y, &pagina, &sair, margemAtual, &negrito);
            palavra[0] = '\0';
            tamPalavra = 0;
            margemAtual = ed->recuoEsq;
        }

        // linha vazia ou linha terminada em . ! ? inicia novo paragrafo
        if (ultimo == '\0')
        {
            avancarLinhaFormatada(ed, &x, &y, &pagina, &sair, ed->primeiraLinha);
            margemAtual = ed->primeiraLinha;
        }
        else if (ultimo == '.' || ultimo == '!' || ultimo == '?')
        {
            avancarLinhaFormatada(ed, &x, &y, &pagina, &sair, ed->primeiraLinha);
            margemAtual = ed->primeiraLinha;
        }

        L = L->prox;
    }

    normvideo();

    // quando termina a exibicao, espera esc pra voltar
    if (sair == FALSE)
    {
        mostrarRodapeExibicao(ed, pagina, TRUE);
        esperarEscExibicao();
    }

    normvideo();
}

// abre um arquivo e joga o conteudo pra dentro das estruturas do editor
void abrirArquivo(Editor *ed)
{
    FILE *arq;
    char nome[100];
    int c;
    int i;

    pedirNomeArquivo(nome, "Abrir arquivo");

    if (strlen(nome) > 0)
    {
        arq = fopen(nome, "r");

        if (arq != NULL)
        {
            limparTextoEditor(ed);

            c = fgetc(arq);

            while (c != EOF)
            {
                // ignora carriage return
                if (c == '\r')
                {
                }
                // quebra de linha do arquivo vira nova linha do editor
                else if (c == '\n')
                {
                    enterBasico(ed);
                }
                // tab vira 4 espacos
                else if (c == '\t')
                {
                    for (i = 0; i < 4; i++)
                    {
                        digitarCaractere(ed, ' ');
                    }
                }
                else
                {
                    digitarCaractere(ed, (char)c);
                }

                c = fgetc(arq);
            }

            fclose(arq);

            // atualiza nome e reconstrui o corretor a partir do texto aberto
            definirNomeArquivoAtual(ed, nome);
            reconstruirListaPalavras(ed);
            atualizarSugestao(ed);

            // reposiciona o editor no inicio
            ed->linhaAtual = ed->top;
            ed->col = 1;
            ed->lin = 1;
            ed->topoTela = 1;

            if (ed->top->inicio != NULL)
            {
                ed->cursor = ed->top->inicio;
            }
            else
            {
                ed->cursor = ed->top->sentinela;
            }

            mostrarMensagem("Arquivo aberto com sucesso.");
        }
        else
        {
            mostrarMensagem("Nao foi possivel abrir o arquivo.");
        }
    }
}

// salva o conteudo do editor em arquivo
void salvarArquivo(Editor *ed)
{
    FILE *arq;
    char nome[100];
    Linha *L;
    NoChar *C;

    pedirNomeArquivo(nome, "Salvar arquivo");

    if (strlen(nome) > 0)
    {
        arq = fopen(nome, "w");

        if (arq != NULL)
        {
            L = ed->top;

            while (L != NULL)
            {
                C = L->inicio;

                while (C != NULL && C != L->sentinela)
                {
                    fputc(C->letra, arq);
                    C = C->prox;
                }

                if (L->prox != NULL)
                {
                    fputc('\n', arq);
                }

                L = L->prox;
            }

            fclose(arq);
            definirNomeArquivoAtual(ed, nome);
            mostrarMensagem("Arquivo salvo com sucesso.");
        }
        else
        {
            mostrarMensagem("Nao foi possivel salvar o arquivo.");
        }
    }
}

// cria uma linha logo abaixo da linha atual
void criarLinhaAbaixoDaAtual(Editor *ed)
{
    Linha *nova;
    Linha *atual;
    Linha *proxima;

    atual = ed->linhaAtual;
    proxima = atual->prox;

    criarLinhaVazia(&nova, 0);

    if (nova != NULL)
    {
        nova->ant = atual;
        nova->prox = proxima;
        atual->prox = nova;

        if (proxima != NULL)
        {
            proxima->ant = nova;
        }
        else
        {
            ed->bottom = nova;
        }

        renumerarLinhas(ed);
    }
}

// enter basico quebra a linha atual em duas
// o que esta depois do cursor vai pra linha nova
void enterBasico(Editor *ed)
{
    Linha *nova;
    Linha *atual;
    Linha *proxima;
    NoChar *inicioDireita;
    NoChar *fimDireita;
    NoChar *fimEsquerda;

    atual = ed->linhaAtual;
    proxima = atual->prox;

    inicioDireita = ed->cursor;
    fimDireita = atual->sentinela->ant;
    fimEsquerda = NULL;

    if (ed->cursor != NULL)
    {
        fimEsquerda = ed->cursor->ant;
    }

    criarLinhaVazia(&nova, 0);

    if (nova != NULL)
    {
        nova->ant = atual;
        nova->prox = proxima;
        atual->prox = nova;

        if (proxima != NULL)
        {
            proxima->ant = nova;
        }
        else
        {
            ed->bottom = nova;
        }

        // parte da direita vai pra linha nova
        if (inicioDireita != atual->sentinela)
        {
            nova->inicio = inicioDireita;
            inicioDireita->ant = NULL;
            fimDireita->prox = nova->sentinela;
            nova->sentinela->ant = fimDireita;
        }
        else
        {
            nova->inicio = NULL;
            nova->sentinela->ant = NULL;
        }

        // parte da esquerda fica na linha antiga
        if (fimEsquerda != NULL)
        {
            fimEsquerda->prox = atual->sentinela;
            atual->sentinela->ant = fimEsquerda;
        }
        else
        {
            atual->inicio = NULL;
            atual->sentinela->ant = NULL;
        }

        ed->linhaAtual = nova;
        ed->lin = nova->nro;
        ed->col = 1;

        if (nova->inicio != NULL)
        {
            ed->cursor = nova->inicio;
        }
        else
        {
            ed->cursor = nova->sentinela;
        }

        renumerarLinhas(ed);
        ajustarTopoTela(ed);
    }
}

// posiciona o cursor numa coluna alvo dentro da linha atual
// sem passar do fim da linha
void posicionarNaColuna(Editor *ed, int alvo)
{
    irInicioLinha(ed);

    while (ed->col < alvo && ed->cursor != ed->linhaAtual->sentinela)
    {
        moverDireita(ed);
    }

    ed->lin = ed->linhaAtual->nro;
}

// sobe uma linha mantendo a coluna o maximo possivel
void subirLinha(Editor *ed)
{
    int alvo;

    alvo = ed->col;

    if (ed->linhaAtual->ant != NULL)
    {
        ed->linhaAtual = ed->linhaAtual->ant;
        posicionarNaColuna(ed, alvo);
        ajustarTopoTela(ed);
    }
}

// desce uma linha mantendo a coluna o maximo possivel
void descerLinha(Editor *ed)
{
    int alvo;

    alvo = ed->col;

    if (ed->linhaAtual->prox != NULL)
    {
        ed->linhaAtual = ed->linhaAtual->prox;
        posicionarNaColuna(ed, alvo);
        ajustarTopoTela(ed);
    }
}

// acha uma linha especifica pelo numero
Linha *obterLinhaPorNumero(Editor *ed, int numero)
{
    Linha *aux;

    aux = ed->top;

    while (aux != NULL && aux->nro != numero)
    {
        aux = aux->prox;
    }

    return aux;
}

// page up sobe uma tela inteira
void pageUp(Editor *ed)
{
    int alvoCol;
    int desloc;
    int novoTopo;
    int novaLinha;
    Linha *destino;

    alvoCol = ed->col;
    desloc = ed->linhaAtual->nro - ed->topoTela;

    novoTopo = ed->topoTela - LINHAS_TELA;

    if (novoTopo < 1)
    {
        novoTopo = 1;
    }

    novaLinha = novoTopo + desloc;

    if (novaLinha < 1)
    {
        novaLinha = 1;
    }

    destino = obterLinhaPorNumero(ed, novaLinha);

    if (destino != NULL)
    {
        ed->topoTela = novoTopo;
        ed->linhaAtual = destino;
        posicionarNaColuna(ed, alvoCol);
    }
}

// page down desce uma tela inteira
void pageDown(Editor *ed)
{
    int alvoCol;
    int desloc;
    int novoTopo;
    int maxTopo;
    int novaLinha;
    Linha *destino;

    alvoCol = ed->col;
    desloc = ed->linhaAtual->nro - ed->topoTela;

    maxTopo = ed->bottom->nro - LINHAS_TELA + 1;

    if (maxTopo < 1)
    {
        maxTopo = 1;
    }

    novoTopo = ed->topoTela + LINHAS_TELA;

    if (novoTopo > maxTopo)
    {
        novoTopo = maxTopo;
    }

    novaLinha = novoTopo + desloc;

    if (novaLinha > ed->bottom->nro)
    {
        novaLinha = ed->bottom->nro;
    }

    destino = obterLinhaPorNumero(ed, novaLinha);

    if (destino != NULL)
    {
        ed->topoTela = novoTopo;
        ed->linhaAtual = destino;
        posicionarNaColuna(ed, alvoCol);
    }
}

// ajusta o topo da tela pra garantir que o cursor continue visivel
void ajustarTopoTela(Editor *ed)
{
    if (ed->linhaAtual->nro < ed->topoTela)
    {
        ed->topoTela = ed->linhaAtual->nro;
    }

    if (ed->linhaAtual->nro >= ed->topoTela + LINHAS_TELA)
    {
        ed->topoTela = ed->linhaAtual->nro - LINHAS_TELA + 1;
    }

    ed->lin = ed->linhaAtual->nro;
}

// limpa uma linha da area interna da moldura do editor
void limparLinhaTela(int y)
{
    int i;

    gotoxy(2, y + 1);

    for (i = 2; i <= 79; i++)
    {
        putch(' ');
    }
}

// desenha a tela principal do editor
void desenharTela(Editor *ed)
{
    Linha *L;
    NoChar *C;
    int linhaTela;
    int yCursor;

    clrscr();
    padrao();

    Moldura(1, 1, 80, 23);
    mostrarTituloArquivo("Editor de Texto", ed->nomeArquivo);

    L = ed->top;

    while (L != NULL && L->nro < ed->topoTela)
    {
        L = L->prox;
    }

    linhaTela = 1;

    while (linhaTela <= LINHAS_TELA)
    {
        limparLinhaTela(linhaTela);
        gotoxy(2, linhaTela + 1);

        if (L != NULL)
        {
            C = L->inicio;

            while (C != NULL && C != L->sentinela)
            {
                desenharCaractereEditor(C->letra);
                C = C->prox;
            }

            L = L->prox;
        }

        linhaTela++;
    }

    mostrarRodapeEditor();

    limparLinhaConsole(25);
    mostrarCorretor(ed);

    yCursor = ed->linhaAtual->nro - ed->topoTela + 1;

    // posiciona o cursor visual dentro da moldura
    if (yCursor >= 1 && yCursor <= LINHAS_TELA)
    {
        gotoxy(ed->col + 1, yCursor + 1);
    }
}

// le uma tecla do teclado
// se for especial, vem em dois passos
void lerTecla(int *t1, int *t2)
{
    *t1 = getch();
    *t2 = -1;

    if (*t1 == 0 || *t1 == 224)
    {
        *t2 = getch();
    }
}

// processa tecla normal
// aqui entram letras, enter, backspace e etc
void processarTeclaNormal(Editor *ed, int tecla)
{
    if (tecla == 8)
    {
        backspace(ed);
    }
    else if (tecla == 13)
    {
        // se tem sugestao ativa e o cursor esta no fim da palavra,
        // enter completa a palavra
        if (ed->sugestao[0] != '\0' && cursorNoFimDaPalavra(ed) == TRUE)
        {
            completarSugestaoAtual(ed);
        }
        else
        {
            // senao, aprende a palavra atual e quebra a linha
            aprenderPalavraAtual(ed);
            enterBasico(ed);
        }
    }
    else if (isprint(tecla))
    {
        // se digitou espaco ou pontuacao, entende que terminou uma palavra
        if (tecla == ' ' || ispunct((unsigned char)tecla))
        {
            aprenderPalavraAtual(ed);
        }

        digitarCaractere(ed, (char)tecla);
    }

    atualizarSugestao(ed);
}

// processa tecla especial
// setas, home, end, del, f2, f3, f4, f5, f7, f10 e por ai vai
void processarTeclaEspecial(Editor *ed, int tecla, int *sair)
{
    if (tecla == TEC_ESQ)
    {
        moverEsquerda(ed);
    }
    else if (tecla == TEC_DIR)
    {
        moverDireita(ed);
    }
    else if (tecla == TEC_CIMA)
    {
        subirLinha(ed);
    }
    else if (tecla == TEC_BAIXO)
    {
        descerLinha(ed);
    }
    else if (tecla == TEC_HOME)
    {
        irInicioLinha(ed);
    }
    else if (tecla == TEC_END)
    {
        irFimLinha(ed);
    }
    else if (tecla == TEC_PGUP)
    {
        pageUp(ed);
    }
    else if (tecla == TEC_PGDN)
    {
        pageDown(ed);
    }
    else if (tecla == TEC_INS)
    {
        if (ed->insertLigado == TRUE)
        {
            ed->insertLigado = FALSE;
        }
        else
        {
            ed->insertLigado = TRUE;
        }
    }
    else if (tecla == TEC_DEL)
    {
        del(ed);
    }
    else if (tecla == TEC_F2)
    {
        abrirArquivo(ed);
    }
    else if (tecla == TEC_F3)
    {
        salvarArquivo(ed);
    }
    else if (tecla == TEC_F4)
    {
        *sair = TRUE;
    }
    else if (tecla == TEC_F5)
    {
        exibirTextoFormatado(ed);
    }
    else if (tecla == TEC_F7)
    {
        novoArquivo(ed);
    }
    else if (tecla == TEC_F10)
    {
        inserirMarcaNegrito(ed);
    }

    atualizarSugestao(ed);
}

// funcao principal
// aqui o programa cria o editor, entra no loop principal
// desenha tela, le tecla e chama a funcao certa
int main()
{
    Editor ed;
    int t1, t2;
    int sair;

    inicializarEditor(&ed);
    sair = FALSE;

    while (sair == FALSE)
    {
        desenharTela(&ed);
        lerTecla(&t1, &t2);

        if (t1 == 0 || t1 == 224)
        {
            processarTeclaEspecial(&ed, t2, &sair);
        }
        else
        {
            processarTeclaNormal(&ed, t1);
        }
    }

    // quando sai do loop, limpa toda a memoria usada
    destruirEditor(&ed);
    clrscr();
}
