/*+----------------------------------------------------------------+
  |           UNIFAL - Universidade Federal de Alfenas.            |
  |           BACHARELADO EM CIÊNCIAS DA COMPUTAÇÃO.               |
  |                                                                |
  |  Trabalho..: Geracao de codigo MIPS                            |
  |  Disciplina: Compiladores                                      |
  |  Professor.: Luiz Eduardo da Silva                             |
  |  Aluno.....: José Olavo M.T.P da Silva                         |
  |  Data......: 13/12/2024                                        |
  +----------------------------------------------------------------+*/

// Tabela de Simbolos
FILE * yyout;
enum
{
    INT,
    LOG
};

#define TAM_TAB 100

struct elemTabSimbolos
{
    char id[100]; // nome do identificador
    int end;      // endereco
    int tip;      // tipo
} tabSimb[TAM_TAB], elemTab;

struct tabelaVariaveis
{
    char nome[10];
    char conteudo[255];
}tabStr[TAM_TAB], elemStr;

int posTab = 0;
int posStr = 0;

void insereString(char* str)
{
    int i;
    if (posStr == TAM_TAB)
        yyerror("Tabela de Variaveis cheia!");
    char tmp[10];
    sprintf(tmp, "_const%d", posStr);
    strcpy (elemStr.nome, tmp);
    strcpy (elemStr.conteudo, str);
    tabStr [posStr++] = elemStr;
}
void imprimeString()
{
    fprintf(yyout, ".data\n");
    for (int i = 0; i < posTab; i++)
    {
        fprintf(yyout, "\t%s: .word 1\n", tabSimb[i].id);
    }
    fprintf(yyout, "\t_esp: .asciiz \" \"\n");
    fprintf(yyout, "\t_ent: .asciiz \"\\n\"\n");
    for (int i = 0; i < posStr; i++)
    {
        fprintf(yyout, "\t%s: .asciiz %s\n", tabStr[i].nome, tabStr[i].conteudo);
    }
}


int buscaSimbolo(char *s)
{
    int i;
    for (i = posTab; strcmp(tabSimb[i].id, s) && i >= 0; i--)
        ;
    if (i == -1)
    {
        char msg[200];
        sprintf(msg, "Identificador [%s] não encontrado!", s);
        yyerror(msg);
    }
    return i;
}

void insereSimbolo(struct elemTabSimbolos elem)
{
    int i;
    if (posTab == TAM_TAB)
        yyerror("Tabela de Simbolos cheia!");
    for (i = posTab - 1; strcmp(tabSimb[i].id, elem.id) && i >= 0; i--)
        ;

    if (i != -1)
    {
        char msg[200];
        sprintf(msg, "Identificador [%s] duplicado", elem.id);
        yyerror(msg);
    }
    tabSimb[posTab++] = elem;
}

// Pilha semantica

#define TAM_PIL 100
int pilha[TAM_PIL];
int topo = -1;

void empilha(int valor)
{
    if (topo == TAM_PIL)
    {
        yyerror("Pilha Semantica cheia");
    }
    pilha[++topo] = valor;
}

int desempilha(void)
{
    if (topo == -1)
    {
        yyerror("Pilha Semantica vazia!");
    }
    return pilha[topo--];
}

void testaTipo(int tipo1, int tipo2, int ret)
{
    int t1 = desempilha();
    int t2 = desempilha();
    if (t1 != tipo1 || t2 != tipo2)
        yyerror("Imcopatibilidade de tipo!");
    empilha(ret);
}