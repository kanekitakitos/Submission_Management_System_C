#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <limits.h>
#include <string.h>
#include <math.h>
#include "our_ints.h"
#include "our_doubles.h"
#include "lista.h"

const char *author = "Brandon Mejia";

typedef int (*Comparar) (const void*, const void*);

typedef enum e_Grupo
{
    students,
    profs
} Group;

typedef enum e_Estado
{
    pending,
    final
} State;

typedef enum e_Resultado
{
    Accepted,
    Presentation_E,
    Wrong_A,
    Output_LE,
    Memory_LE,
    Time_LE,
    Invalid_F,
    Runtime_E,
    Compile_TE,
    Invalid_S,
    Program_SE,
    Requires_R,
    Evaluating
} Result;

typedef struct S_Moonshak
{
    int n_submissao;
    char *data;
    int pontos;
    Group grupo;
    char *login;
    char *nome;
    char *nome2;
    int codigo;
    char problema;
    char linguagem;
    Result resultado;
    State estado;

} Submissions;

typedef struct S_problema
{
    char problema[15];
    int pontos[15];
    int tentativas[15];

} Problems;

typedef struct S_ranking
{
    int id;
    char *nome;
    char *nome2;
    int grupo;
    char problema[15];
    int pontos[15];
    int tentativas[15];
    int max_tenta;
    int total;
} Ranking;

const char *STRINGS_RESULTADO[13] = {"Accepted", "Presentation Error", "Wrong Answer", "Output Limit Exceeded", "Memory Limit Exceeded", "Time Limit Exceeded", "Invalid Function", "Runtime Error", "Compile Time Error", "Invalid Submission", "Program Size Exceeded", "Requires Reevaluation", "Evaluating"};
const char *STRINGS_GRUPO[2] = {"students", "profs"};
const char *STRINGS_ESTADO[2] = {"pending", "final"};

//! Contrutor de tipo submissoes - TESTE 1
Submissions *submissoes(int n_submissao, char*data, int pontos, int grupo, char *login,char * nome,char *nome2 ,int codigo, char problema, char linguagem, int resultado, int estado)
{
    Submissions *a = calloc(1, sizeof(Submissions));

    a->n_submissao = n_submissao;
    a->data = strdup(data);
    a->pontos = pontos;
    a->grupo = (Group)grupo;
    a->login = strdup(login);
    a->nome = strdup(nome);
    a->nome2 = strdup(nome2);
    a->codigo = codigo;
    a->problema = problema;
    a->linguagem = linguagem;
    a->resultado = (Result)resultado;
    a->estado = (State)estado;

    return a;
}


//! Liberta memoria alocada  - PRA TUDO 
void free_submissoes(Submissions *sub)
{
    free(sub->data);
    free(sub->login);
    free(sub->nome);
    free(sub->nome2);
    free(sub);
}


//& Ranking free
void free_ranking(Ranking *rank)
{
    free(rank->nome);
    free(rank->nome2);
    free(rank);
}

//! uma funçao pra procurar nos trez tipos enumerados - TESTE 1
int string_to_enum(char *s, const char *STRING[], int n)
{
    int i = 0;
    while (n > i)
    {
        if (strcmp(s, STRING[i]) == 0)
            return i;
        i++;
    }
    return -1;
}


//! get_submissoes_from_file(); - TESTE 1
int leitura_simple(FILE *f, Submissions *sub[])
{
    int n_submissao,pontos,codigo, i = 0;
    char grupo[100], estado[100], resultado[100]; //? tipo enumerado
    char login[100], problema, linguagem, nome[100], nome2[100], data[100];

    char buffer[300];
    while (fgets(buffer, 300, f) && sscanf(buffer, "%d %[^\t]\t%d\t%s\t%s\t%s\t%s\t%d\t%c\t%c\t%[^\t]\t%s\n", &n_submissao, data , &pontos, grupo, login,nome,nome2,&codigo, &problema, &linguagem, resultado, estado))
    {
        sub[i++] = submissoes(n_submissao, data , pontos, string_to_enum(grupo, STRINGS_GRUPO, 2), login,nome,nome2,codigo, problema, linguagem, string_to_enum(resultado, STRINGS_RESULTADO, 13), string_to_enum(estado, STRINGS_ESTADO, 2));
    }
    return i;
}


//! verifica as submissoes que sao aceite  - TESTE 1
int submissoes_estado(Submissions *in[], Submissions *out[], int n, const char **STRING, int indice)
{
    int j = 0;
    for (int i = 0; i < n; i++)
    {
        if (STRING[indice] == STRING[in[i]->resultado])
            out[j++] = in[i];
    }
    return j;
}


//! Calcula as estatisticas - TESTE 2
int estatisticas_submissoes(Submissions *sub[], int n, int valores[], char problema)
{
    int i = 0;
    while(i < n)
    {
            if( sub[i]->problema == problema )
            {
                valores[0]+=1 ;
                if(sub[i]->resultado == Accepted) valores[1] +=1;
                else if(sub[i]->resultado == Presentation_E) valores[2] +=1;
                else if(sub[i]->resultado == Wrong_A) valores[3] +=1;
                else if(sub[i]->resultado == Memory_LE) valores[4] +=1;
                else if(sub[i]->resultado == Time_LE) valores[5] +=1;
                else if(sub[i]->resultado == Runtime_E) valores[6] +=1;
                else if(sub[i]->resultado == Compile_TE) valores[7] +=1;
                else { valores[8] +=1; }
            }
        i++;
    }
    return i;
}


//! Adiciona pntos a uma submissao - TESTE 3
int atualizacao_submissoes(Submissions *sub[], int n,int  n_submissao, int pontos_plus)
{
    for (int i = 0; i < n; i++)
        if (sub[i]->n_submissao == n_submissao)
        {
           sub[i]->pontos = pontos_plus;
           sub[i]->estado = final;
           sub[i]->resultado = Accepted;
           return i;
        }
    return -1;
}


//& cada problema diferente sem repetir
int get_number_problems(Submissions *sub[], int n, int n_problems[])
{
    int j = -1;
    int codigo_velho = -1; // Cambio en la inicialización

    char problema_velho = '\0';
    for (int i = 0; i < n; i++)
    {
        if(sub[i]->codigo != codigo_velho)
        {
            j++;
            n_problems[j] = 1; // Se inicializa el contador para el nuevo problema
            codigo_velho = sub[i]->codigo;
            problema_velho = sub[i]->problema;
        }
        else if(sub[i]->problema != problema_velho)
        {
            n_problems[j]++;
            problema_velho = sub[i]->problema;
        }
    }
    return j+1;
}


//&guarda os problemas , tentativas e pontos em arrays
int get_problem_submissions(Submissions *sub[], int n, char *problem_sub, int *tentativas, int *pontos) 
{
    int j = -1; //* Inicializamos j en -1 para que el primer problema sea 0

    for (int i = 0; i < n; i++)
    {   //* salvamos o problema 
        if (i == 0 || sub[i]->codigo != sub[i-1]->codigo || sub[i]->problema != sub[i-1]->problema)
        {
            j++;
            problem_sub[j] = sub[i]->problema;
        }

        tentativas[j]++; //* mais uma tentativa ao problema que este passando 

        if (pontos[j] < sub[i]->pontos) //* é maior?, muda o valor
        { 
            pontos[j] = sub[i]->pontos; 
            
        }
    }
    return j+1; //* Devolvemos j+1 para obtener el número total de problemas diferentes
}


//& ranking primeira parte
int get_ranking_submissions(Submissions *sub[], int n, Ranking **rank, int *n_problem) 
{
    int j = 0;
    int codigo_velho = 0;
    for (int i = 0; i < n; i++)
    {
        if (sub[i]->codigo != codigo_velho)
        {
            rank[j] = calloc(1, sizeof(Ranking));
            rank[j]->id = sub[i]->codigo;
            rank[j]->nome = strdup(sub[i]->nome);
            rank[j]->nome2 = strdup(sub[i]->nome2);
            rank[j]->grupo = sub[i]->grupo;
            rank[j]->n_problem = n_problem[j];
            j++;
            codigo_velho = sub[i]->codigo;
        }
    }
    return j;
}


//& guarda na estrutura pra que seja msi facil de ordenar
void problem_to_struc(Ranking *rank[], int n,Problems *pro[], char *problem_sub, int *tentativas, int *pontos)
{
    int k = 0;
    for (int i = 0; i < n; i++)
    {
        pro[i] = malloc( sizeof(Problems));
       for (int j = 0; j < rank[i]->n_problem; j++)
       {
            pro[i]->problema[j] = problem_sub[k];
            pro[i]->tentativas[j] = tentativas[k];
            pro[i]->pontos[j] = pontos[k];
            k++;
        }
    }
}


//& Procura problemas diferentes(A B C), quantidade 3
void all_problems(Submissions *sub[], int n, char *problemas)
{
    int j = 0;
    char problema_velho = '\0';
   for (int i = 0; i < n; i++)
   {
    if(sub[i]->problema != problema_velho)
    {
        problemas[j++] = sub[i]->problema;
        problema_velho = sub[i]->problema;
    }
   }
}


//& todos tem o mesmo n_problemas
int same_problem(Ranking *rank[], int n, char* first_problem) 
{
    //? o mesmo numero de problemas pra todos
   for (int i = 0; i < n; i++) 
   {
        for (int j = 0; j < strlen(first_problem); j++) 
        {
            rank[i]->problema[j] = first_problem[j];
            rank[i]->tentativas[j] = 0;
            rank[i]->pontos[j] = 0;
           
        }
    }
    return strlen(first_problem);
}


//& atualiza valores do Ranking
void make_ranking(Ranking *rank[], int n, Problems *pro[], int max_problems)
{
    int k = 0;
     for (int i = 0; i < n; i++)
    {
            for ( int j = 0; j < max_problems; j++)
            {
                if (rank[i]->problema[j] == pro[i]->problema[k])
                {
                    rank[i]->tentativas[j] = pro[i]->tentativas[k];
                    rank[i]->pontos[j] = pro[i]->pontos[k];
                    rank[i]->total += pro[i]->pontos[k];
                    rank[i]->max_tenta += rank[i]->tentativas[j];
                    k++;
                }
            }
            k = 0;
        }

}

//? atualiza o ficheiro
void println_arquivo(FILE *f, Submissions **nova_sub, int n)
{
    for (size_t i = 0; i < n; i++)
    fprintf(f,"%d\t%s\t%d\t%s\t%s\t%s %s %d\t%c\t%c\t%s\t%s\n", nova_sub[i]->n_submissao, nova_sub[i]->data, nova_sub[i]->pontos, STRINGS_GRUPO[nova_sub[i]->grupo], nova_sub[i]->login, nova_sub[i]->nome, nova_sub[i]->nome2, nova_sub[i]->codigo, nova_sub[i]->problema, nova_sub[i]->linguagem, STRINGS_RESULTADO[nova_sub[i]->resultado], STRINGS_ESTADO[nova_sub[i]->estado]);

}


//? imprime uma submissao
void prinln_submissao(Submissions *sub)
{
        printf("%d,%s,%d,%s,%c,%s,%s\n", sub->n_submissao, sub->data, sub->pontos, sub->login, sub->problema, STRINGS_RESULTADO[sub->resultado], STRINGS_ESTADO[sub->estado]);
}


//? imprime as submissoes
void println_submissoes(Submissions *sub[], int n)
{
    for (int i = 0; i < n; i++)
        prinln_submissao(sub[i]);
}


//? imprime as estatisticas
void prinln_estadisticas(int values[],int j)
{
    printf("Total Submissions: %d\nAccepted: %d\nPresentation Error: %d\nWrong Answer: %d\nMemory Limit Exceeded: %d\nTime Limit Exceeded: %d\nRun Time Error: %d\nCompile Time Error: %d\nOther Errors: %d\n"
    ,values[0], values[1], values[2], values[3], values[4], values[5],values[6],values[7],values[8]);
}


//? imprime o ranking
void printf_ranking(Ranking* rank[],int n, int max_problem)
{
  if(n > 15) n = 15;

  for (int i = 0; i < n; i++)
  {
      printf("%d\t%s %s %s %d\t", i+1,STRINGS_GRUPO[rank[i]->grupo], rank[i]->nome, rank[i]->nome2, rank[i]->id);
      
      for (int j = 0;j < max_problem ; j++)
      {
          printf("%c:%d(%d)\t", rank[i]->problema[j], rank[i]->pontos[j],rank[i]->tentativas[j]);
      }
      printf("Total:%d\n",rank[i]->total);
      
  }
}


//^ Ordenaçao de submissoes descrescente
int number_descending(Submissions **sub1, Submissions **sub2)
{
    if ((*sub1)->n_submissao == (*sub2)->n_submissao)
        return 1;
    else
        return ((*sub1)->n_submissao < (*sub2)->n_submissao ? 1 : -1);
}


//^ Ordenaçao de submissoes crescente
int number_ascending(Submissions **sub1, Submissions **sub2)
{
    if ((*sub1)->n_submissao == (*sub2)->n_submissao)
        return -1;
    else
        return ((*sub1)->n_submissao < (*sub2)->n_submissao ? -1 : 1);
}


//^ Ordenaçao de submissoes por Afabetico
int ordena_ID(Submissions **sub1, Submissions **sub2)
{
  if (strcmp((*sub1)->nome, (*sub2)->nome) < 0 ) return -1;
  else if (strcmp((*sub1)->nome, (*sub2)->nome) > 0 ) return 1;
  else if (strcmp((*sub1)->nome, (*sub2)->nome) == 0 )
            {
                if (strcmp((*sub1)->nome2, (*sub2)->nome2) < 0 ) return -1;
                else if (strcmp((*sub1)->nome2, (*sub2)->nome2) > 0 ) return 1;
                 else { return (*sub1)->n_submissao - (*sub2)->n_submissao > 0 ? -1 : 1; }
            }
    return 0;
}


//^ Ordenaçao de submissoes por problema
int ordena_problema(Submissions **sub1, Submissions **sub2)
{
  if((*sub1)->problema - (*sub2)->problema < 0) return -1;
  else if ((*sub1)->problema - (*sub2)->problema > 0) return 1;
  else {return (*sub1)->n_submissao - (*sub2)->n_submissao > 0 ? -1 : 1;}
}


//^ Ordenaçao de Ranking
int Ordena_ranking(Ranking **rank1, Ranking **rank2)
{
    if ((*rank1)->total != (*rank2)->total)
    {
        return (*rank2)->total - (*rank1)->total;
    }
    else if ((*rank1)->max_tenta != (*rank2)->max_tenta)
    {
        return (*rank1)->max_tenta - (*rank2)->max_tenta;
    }
    else
    {
        if (strcmp((*rank1)->nome, (*rank2)->nome) < 0)return -1;
        else if (strcmp((*rank1)->nome, (*rank2)->nome) > 0)return 1;
        else
        {
            return 1;
        }

    }
}


//^ Ordenaçao de pre_ranking
int Ordena_pre_ranking(Submissions **sub1, Submissions **sub2)
{
   if ( (*sub1)->codigo - (*sub2)->codigo < 0 ) return 1;
  else if ((*sub1)->codigo - (*sub2)->codigo > 0 ) return -1;
  else if ((*sub1)->codigo - (*sub2)->codigo == 0 )
            {
                if ((*sub1)->problema - (*sub2)->problema < 0 ) return -1;
                else if ((*sub1)->problema - (*sub2)->problema > 0 ) return 1;
                 else { return 0; }
            }
    return 0;
}

//^Orden alfabetico
int Orden_alfabetico(Submissions **sub1, Submissions **sub2)
{
    return (*sub1)->problema - (*sub2)->problema;
}

//~ funçao teste imrpime as submissoes aceites
void teste_leitura_simples(void)
{
    char filename[30], buffer[1000];
    int n = 0, j = 0;
    Submissions *sub[1000], *out[1000];

    //? procura o arquivo
    scanf("%s", filename);
    FILE *f = fopen(filename, "r");
    if (f == NULL)
        printf("Not found!");

    fscanf(f, "%d", &n);
    fgets(buffer, 1000, f);//?tira a primeira linha
    n = leitura_simple(f, sub);
    j = submissoes_estado(sub, out, n, STRINGS_RESULTADO, Accepted);
    println_submissoes(out, j);


    fclose(f);
    for (int i = 0; i < n; i++)
    {
        free_submissoes(sub[i]);
    }
}


//~ funçao teste que calcula as estatisticas
void teste_estatisticas(void)
{
    char filename[30], problema, option[10], buffer[1000];
    int n = 0, j = 0,estadistica_value[11] = {};

    scanf("%s", filename); //? procura o arquivo
    FILE *f = fopen(filename, "r");
    if (f == NULL) printf("Not found!");

    fscanf(f, "%d", &n);
    Submissions *sub[1000];

    fgets(buffer, 1000, f);//?tira a primeira linha
    n = leitura_simple(f, sub);
    while (scanf("%s %c", option, &problema) != EOF) //* STATS 'A'
    {
        if(strcmp(option, "STATS") == 0 )
        {
            j = estatisticas_submissoes(sub,n,estadistica_value,problema);

            printf("Problem: %c\n",problema);

            prinln_estadisticas(estadistica_value,j);

            memset(estadistica_value, 0, sizeof(estadistica_value));
        }
    }

    fclose(f);
   for (int i = 0; i < n; i++)
        free_submissoes(sub[i]);

}


//~ funçao teste que atualiza as submissoes
 void teste_atualizacao(void)
{
    char filename[30], option[10], buffer[1000];
    int n = 0 , pontos , n_submissao, j;
    Submissions *sub[1000];

    scanf("%s", filename); //? procura o arquivo
    FILE *f = fopen(filename, "r+");
    if (f == NULL) printf("Not found!");

    fscanf(f, "%d", &n);
    fgets(buffer, 1000, f);//?tira a primeira linha
    n = leitura_simple(f, sub);

   while( scanf("%s  %d %d", option, &n_submissao,&pontos) != EOF )
    {
        if(strcmp(option,"UPDATE") == 0)
        {
            j = atualizacao_submissoes(sub,n,n_submissao,pontos);
            if(j != -1)
            { prinln_submissao(sub[j]); }
            else { printf("Invalid Submission!\n"); }
        }
    }

    f = fopen(filename, "w");
    fprintf(f,"%s",buffer);
    println_arquivo(f,sub,n);


    fclose(f);
   for (int i = 0; i < n; i++)
        free_submissoes(sub[i]);
}


//~ funçao teste que ordena as submissoes
void teste_ordenacao(void)
{      
    char filename[30], option[10], how_doing[20], buffer[1000];
    int n = 0, number_print = 0;
    Submissions *sub[1000];

    scanf("%s", filename); //? procura o arquivo
    FILE *f = fopen(filename, "r");
    if (f == NULL) printf("Not found!");

    fscanf(f, "%d", &n);
    fgets(buffer, 1000, f);
    n = leitura_simple(f, sub);

   while(scanf("%s",option) != EOF)
   {
    if( strcmp(option,"ORDER") == 0) 
        {
            scanf("%s", how_doing);

                //? ordena as submissoes Ascendente
                if(strcmp(how_doing,"number_ascending")==0) 
                qsort(sub, n, sizeof(Submissions *), (Comparar)number_ascending);

                //? ordena as submissoes Descendente
                else if( strcmp(how_doing,"number_descending")==0 )
                 qsort(sub, n, sizeof(Submissions *), (Comparar)number_descending);

                //? ordena as submissoes pelo ID ou Codigo
                else if(strcmp(how_doing,"id")==0 )
                {qsort(sub, n, sizeof(Submissions *), (Comparar)ordena_ID);}

                //? ordena as submissoes pelo problema
                else if( strcmp(how_doing,"problem")==0 )
                 qsort(sub, n, sizeof(Submissions *), (Comparar)ordena_problema);
        }


    else if( strcmp(option,"PRINT") == 0)
        {   
            scanf("%d",&number_print);
    
            //? imprime as submissoes menos number_print
            if( number_print != 0)
            {
                println_submissoes(sub,number_print);
                number_print = 0;
            }

            //? imprime todas as submissoes
            else if (number_print == 0)
            { 
                println_submissoes(sub,n); 
            }

        }
   }

    fclose(f);
   for (int i = 0; i < n; i++)
        free_submissoes(sub[i]);
}


//~ funçao teste que cria um ranking
void teste_ranking(void)
{
    char filename[30], buffer[1000], first[15];
    int n = 0, n_problem[1000] = {}, j = 0, max_problems = 0;
    Submissions *sub[1000];
    Problems *pro[1000];

    char  problem_sub[1000] = {};
    int tentativas[1000] = {};
    int pontos[1000] = {};

    scanf("%s", filename); //? procura o arquivo
    FILE *f = fopen(filename, "r");
    if (f == NULL) printf("Not found!");

    fscanf(f, "%d", &n);
    fgets(buffer, 1000, f);
    n = leitura_simple(f, sub);
    qsort(sub, n, sizeof(Submissions *), (Comparar)Ordena_pre_ranking);

    //&faz o tipo ranking
    j = get_number_problems(sub, n, n_problem); //? quantidade de rankings
    Ranking **rank = calloc(j ,sizeof(Ranking));
    get_ranking_submissions(sub, n,rank,n_problem);//? faz a primeira parte do ranking
    get_problem_submissions(sub,n,problem_sub,tentativas,pontos); //? tira todos os problemas
    problem_to_struc(rank,j,pro,problem_sub,tentativas,pontos); //? passa os problemas a uma estrutura


    qsort(sub, n, sizeof(Submissions *), (Comparar)Orden_alfabetico);
    all_problems(sub,n,first);//? qual é o padrao de problemas
    max_problems =  same_problem(rank,j, first);
    make_ranking(rank,j, pro, max_problems); //? muda os valores do ranking

    //&ordena o ranking
    qsort(rank, j, sizeof(Ranking *), (Comparar)Ordena_ranking);

    printf_ranking(rank,j, max_problems);

    fclose(f);
    for (int i = 0; i < n; i++)
    {
        free_submissoes(sub[i]);
    }

}

int main(void)
{
    teste_ranking();
    return 0;
}