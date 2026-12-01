#ifndef PESSOA_H
#define PESSOA_H

typedef struct Pessoa{
    char CPF[12];
    char nome_completo[41];
    char email[41];
    char endereco[201];
    char telefone[12];
}Pessoa;

typedef struct No_Pessoa{
    Pessoa pessoa;
    struct No_Pessoa *proximo;
} No_Pessoa;

typedef struct lista_Pessoas{
    struct No_Pessoa *cabeca;
    int tamanho;
} lista_Pessoas;

void carregar_Pessoa(lista_Pessoas *lista); /*Carrega pessoas do banco*/

Pessoa cadastrar_Pessoa(); /*Cadastra uma nova pessoa*/ 

void insert_Pessoa (lista_Pessoas *lista, Pessoa pessoa);/*insere uma nova pessoa */

void show_Pessoa (lista_Pessoas *lista);/*mostra todas as pessoas da lista*/

Pessoa acessar_Pessoa (lista_Pessoas *lista, char CPF[]);/*acessa uma pessoa especifica da lista*/

void remover_Pessoa (lista_Pessoas *lista, char CPF[]);/*remove uma pessoa da lista*/

void liberar_Pessoa (lista_Pessoas *lista);/*libera todos os nós da lista*/

#endif