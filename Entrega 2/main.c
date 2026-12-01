
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "conexao.h"
#include "Abrigo.h"
#include "Pessoa.h"
#include "Animal.h"
#include "Consultas.h"

/* Listas utilizadas pelo sistema */
lista_Abrigos lista_abrigos;
lista_Pessoas lista_pessoas;
lista_Animais lista_animais;


/* Le um numero inteiro e limpa o restante da linha */
int ler_opcao() {
    int opcao;

    if (scanf("%d", &opcao) != 1) {
        while (getchar() != '\n');
        return -1;
    }

    while (getchar() != '\n');

    return opcao;
}


/* Menu de gerenciamento de abrigos */
void menu_Abrigos() {
    int opcao;
    int ID;
    Abrigo abrigo;

    do {
        printf("\n========== GERENCIAR ABRIGOS ==========\n");
        printf("1 - Cadastrar abrigo\n");
        printf("2 - Listar abrigos\n");
        printf("3 - Acessar abrigo\n");
        printf("4 - Remover abrigo\n");
        printf("0 - Voltar\n");
        printf("Opcao: ");

        opcao = ler_opcao();

        switch (opcao) {
            case 1:
                abrigo = cadastrar_Abrigo();
                insert_Abrigo(&lista_abrigos, &abrigo);
                break;

            case 2:
                show_Abrigo(&lista_abrigos);
                break;

            case 3:
                printf("Informe o ID do abrigo: ");
                ID = ler_opcao();

                abrigo = acessar_Abrigo(&lista_abrigos, ID);

                if (abrigo.ID > 0) {
                    printf("\nNome: %s\n", abrigo.nome);
                    printf("Endereco: %s\n", abrigo.endereco);
                    printf("Telefone: %s\n", abrigo.telefone);
                    printf("Email: %s\n", abrigo.email);
                } else {
                    printf("Abrigo nao encontrado.\n");
                }
                break;

            case 4:
                printf("Informe o ID do abrigo: ");
                ID = ler_opcao();

                remover_Abrigo(&lista_abrigos, ID);
                break;

            case 0:
                break;

            default:
                printf("Opcao invalida.\n");
        }

    } while (opcao != 0);
}


/* Menu de gerenciamento de pessoas */
void menu_Pessoas() {
    int opcao;
    char CPF[12];
    Pessoa pessoa;

    do {
        printf("\n========== GERENCIAR PESSOAS ==========\n");
        printf("1 - Cadastrar pessoa\n");
        printf("2 - Listar pessoas\n");
        printf("3 - Acessar pessoa\n");
        printf("4 - Remover pessoa\n");
        printf("0 - Voltar\n");
        printf("Opcao: ");

        opcao = ler_opcao();

        switch (opcao) {
            case 1:
                pessoa = cadastrar_Pessoa();
                insert_Pessoa(&lista_pessoas, pessoa);
                break;

            case 2:
                show_Pessoa(&lista_pessoas);
                break;

            case 3:
                printf("Informe o CPF: ");
                scanf("%11s", CPF);
                while (getchar() != '\n');

                pessoa = acessar_Pessoa(&lista_pessoas, CPF);

                if (pessoa.CPF[0] != '\0') {
                    printf("\nNome: %s\n", pessoa.nome_completo);
                    printf("CPF: %s\n", pessoa.CPF);
                    printf("Email: %s\n", pessoa.email);
                    printf("Endereco: %s\n", pessoa.endereco);
                    printf("Telefone: %s\n", pessoa.telefone);
                } else {
                    printf("Pessoa nao encontrada.\n");
                }
                break;

            case 4:
                printf("Informe o CPF: ");
                scanf("%11s", CPF);
                while (getchar() != '\n');

                remover_Pessoa(&lista_pessoas, CPF);
                break;

            case 0:
                break;

            default:
                printf("Opcao invalida.\n");
        }

    } while (opcao != 0);
}


/* Menu de gerenciamento de animais */
void menu_Animais() {
    int opcao;
    int registro;
    int ID_Abrigo;
    char nova_situacao[31];
    Animal animal;

    do {
        printf("\n========== GERENCIAR ANIMAIS ==========\n");
        printf("1 - Cadastrar animal\n");
        printf("2 - Listar animais\n");
        printf("3 - Acessar animal\n");
        printf("4 - Alterar situacao do animal\n");
        printf("5 - Alterar abrigo do animal\n");
        printf("6 - Remover animal\n");
        printf("0 - Voltar\n");
        printf("Opcao: ");

        opcao = ler_opcao();

        switch (opcao) {
            case 1:
                animal = cadastrar_Animal();
                insert_Animal(&lista_animais, &animal);
                break;

            case 2:
                show_Animal(&lista_animais);
                break;

            case 3:
                printf("Informe o registro do animal: ");
                registro = ler_opcao();

                animal = acessar_Animal(&lista_animais, registro);

                if (animal.registro > 0) {
                    printf("\nNome: %s\n", animal.nome);
                    printf("Registro: %d\n", animal.registro);
                    printf("Situacao: %s\n", animal.sit_animal);
                    printf("Cor: %s\n", animal.cor);
                    printf("Porte: %s\n", animal.porte);
                    printf("Especie: %s\n", animal.especie);
                    printf("Raca: %s\n", animal.raca);
                    printf("Sexo: %s\n", animal.sexo);
                    printf("Data de nascimento aproximada: %s\n",
                           animal.data_nasc_aprox);

                    if (animal.ID_Abrigo > 0) {
                        printf("ID do abrigo: %d\n", animal.ID_Abrigo);
                    } else {
                        printf("Animal sem abrigo associado.\n");
                    }
                } else {
                    printf("Animal nao encontrado.\n");
                }
                break;

            case 4:
                printf("Informe o registro do animal: ");
                registro = ler_opcao();

                printf("Informe a nova situacao: ");
                scanf("%30s", nova_situacao);
                while (getchar() != '\n');

                altera_situacao_Animal(
                    &lista_animais,
                    registro,
                    nova_situacao
                );
                break;

            case 5:
                printf("Informe o registro do animal: ");
                registro = ler_opcao();

                printf("Informe o ID do novo abrigo (0 para remover o vinculo): ");
                ID_Abrigo = ler_opcao();

                altera_Abrigo_Animal(
                    &lista_animais,
                    registro,
                    ID_Abrigo
                );
                break;

            case 6:
                printf("Informe o registro do animal: ");
                registro = ler_opcao();

                remover_Animal(&lista_animais, registro);
                break;

            case 0:
                break;

            default:
                printf("Opcao invalida.\n");
        }

    } while (opcao != 0);
}


/* Menu de consultas */
void menu_Consultas() {
    int opcao;

    do {
        printf("\n========== CONSULTAS ==========\n");
        printf("1 - Animais por abrigo\n");
        printf("2 - Historico de adocoes\n");
        printf("3 - Historico de interesses\n");
        printf("0 - Voltar\n");
        printf("Opcao: ");

        opcao = ler_opcao();

        switch (opcao) {
            case 1:
                consulta_Animais_por_Abrigo();
                break;

            case 2:
                consulta_Historico_Adocoes();
                break;

            case 3:
                consulta_Historico_Interesses();
                break;

            case 0:
                break;

            default:
                printf("Opcao invalida.\n");
        }

    } while (opcao != 0);
}


/* Menu de interacoes */
void menu_Interacoes() {
    int opcao;

    do {
        printf("\n========== INTERACOES ==========\n");
        printf("1 - Registrar interesse em um animal\n");
        printf("2 - Realizar adocao\n");
        printf("0 - Voltar\n");
        printf("Opcao: ");

        opcao = ler_opcao();

        switch (opcao) {
            case 1:
                registrar_Interesse(&lista_animais);
                break;

            case 2:
                realizar_Adocao(&lista_animais);
                break;

            case 0:
                break;

            default:
                printf("Opcao invalida.\n");
        }

    } while (opcao != 0);
}


/* Funcao principal */
int main() {

    /* Inicializa as listas vazias */
    lista_abrigos.cabeca = NULL;
    lista_abrigos.tamanho = 0;

    lista_pessoas.cabeca = NULL;
    lista_pessoas.tamanho = 0;

    lista_animais.cabeca = NULL;
    lista_animais.tamanho = 0;

    /* Estabelece a conexao com o banco */
    if (conectar_BD() == NULL) {
        printf("Nao foi possivel iniciar o sistema.\n");
        return 1;
    }

    /* Carrega os registros do banco para as listas */
    carregar_Abrigo(&lista_abrigos);
    carregar_Pessoa(&lista_pessoas);
    carregar_Animal(&lista_animais);

    int opcao;

    do {
        printf("\n========== SISTEMA DE ADOCAO ==========\n");
        printf("1 - Gerenciar abrigos\n");
        printf("2 - Gerenciar pessoas\n");
        printf("3 - Gerenciar animais\n");
        printf("4 - Consultas\n");
        printf("5 - Interacoes\n");
        printf("0 - Sair\n");
        printf("Opcao: ");

        opcao = ler_opcao();

        switch (opcao) {
            case 1:
                menu_Abrigos();
                break;

            case 2:
                menu_Pessoas();
                break;

            case 3:
                menu_Animais();
                break;

            case 4:
                menu_Consultas();
                break;

            case 5:
                menu_Interacoes();
                break;

            case 0:
                printf("Encerrando o sistema...\n");
                break;

            default:
                printf("Opcao invalida.\n");
        }

    } while (opcao != 0);

    /* Libera a memoria utilizada pelas listas */
    liberar_Abrigo(&lista_abrigos);
    liberar_Pessoa(&lista_pessoas);
    liberar_Animal(&lista_animais);

    /* Encerra a conexao com o banco */
    desconectar_BD(conexao);

    return 0;
}
