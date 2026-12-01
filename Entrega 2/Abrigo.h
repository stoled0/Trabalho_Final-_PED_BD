#ifndef ABRIGO_H
#define ABRIGO_H

typedef struct Abrigo{
    int ID; /*deve ser obrigatoriamente maior do que 0*/
    char nome[41]; 
    char endereco[201];
    char telefone[12];
    char email[41];
} Abrigo;

typedef struct No_Abrigo{
    Abrigo abrigo;
    struct No_Abrigo *proximo;
} No_Abrigo;

typedef struct lista_Abrigos{
    struct No_Abrigo *cabeca;
    int tamanho;
} lista_Abrigos;

void carregar_Abrigo(lista_Abrigos *lista); /*carrega os abrigos do banco de dados para a lista*/

Abrigo cadastrar_Abrigo(); /*Cadastra um novo abrigo*/

void insert_Abrigo(lista_Abrigos *lista, Abrigo *abrigo); /*insere um novo abrigo*/

void show_Abrigo(lista_Abrigos *lista); /*mostra todos os abrigos da lista*/

Abrigo acessar_Abrigo(lista_Abrigos *lista, int ID); /*acessa um abrigo especifico da lista*/

void remover_Abrigo(lista_Abrigos *lista, int ID); /*remove um abrigo da lista*/

void liberar_Abrigo(lista_Abrigos *lista); /*libera todos os nos da lista*/

#endif