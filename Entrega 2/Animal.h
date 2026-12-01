#ifndef ANIMAL_H
#define ANIMAL_H

typedef struct Animal{
    int registro;
    char sit_animal[31];
    char cor[11];
    char nome[41];
    char porte[11];
    char especie[26];
    char raca[26];
    char sexo[11];
    char data_nasc_aprox[8];
    int ID_Abrigo;
} Animal;

typedef struct No_Animal{
    Animal animal;
    struct No_Animal *proximo;
} No_Animal;

typedef struct lista_Animais{
    struct No_Animal *cabeca;
    int tamanho;
} lista_Animais;

void carregar_Animal(lista_Animais *lista); /*carrega os animais do banco para a lista*/

Animal cadastrar_Animal(); /*Cadastra um novo animal*/

void insert_Animal(lista_Animais *lista, Animal *animal); /*insere um novo animal*/

void show_Animal(lista_Animais *lista); /*mostra todos os animais da lista*/

Animal acessar_Animal(lista_Animais *lista, int registro); /*acessa um animal especifico da lista*/

void altera_situacao_Animal(lista_Animais *lista, int registro, const char *nova_situacao); /*altera a situação do animal*/

void altera_Abrigo_Animal(lista_Animais *lista, int registro, int ID_Abrigo); /*altera o abrigo do animal, ao receber um ID <= 0 remove o animal do abrigo atual*/

void remover_Animal(lista_Animais *lista, int registro); /*remove um animal da lista*/

void liberar_Animal(lista_Animais *lista); /*libera todos os nos da lista*/

#endif