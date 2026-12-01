
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <mysql.h>

#include "Animal.h"
#include "conexao.h"


/* Recebe os dados de um novo animal */
Animal cadastrar_Animal() {

    Animal animal;

    printf("\n--- Cadastro de Animal ---\n");

    printf("Situacao do animal: ");
    scanf(" %30[^\n]", animal.sit_animal);

    printf("Cor: ");
    scanf(" %10[^\n]", animal.cor);

    printf("Nome: ");
    scanf(" %40[^\n]", animal.nome);

    printf("Porte: ");
    scanf(" %10[^\n]", animal.porte);

    printf("Especie: ");
    scanf(" %25[^\n]", animal.especie);

    printf("Raca: ");
    scanf(" %25[^\n]", animal.raca);

    printf("Sexo: ");
    scanf(" %10[^\n]", animal.sexo);

    printf("Data de nascimento aproximada (MM/AAAA): ");
    scanf(" %7s", animal.data_nasc_aprox);

    printf("ID do abrigo (0 para nenhum): ");
    scanf("%d", &animal.ID_Abrigo);

    // O banco gera o registro automaticamente
    animal.registro = 0;

    return animal;
}


/* Insere um animal no banco e na lista */
void insert_Animal(lista_Animais *lista, Animal *animal) {

    No_Animal *novo;
    No_Animal *atual;

    MYSQL_STMT *stmt;
    MYSQL_BIND parametros[9];

    unsigned long tamanhos[8];
    my_bool abrigo_nulo;

    if (conexao == NULL) {
        printf("Erro: banco de dados nao conectado.\n");
        return;
    }

    if (lista == NULL || animal == NULL) {
        printf("Erro: lista ou animal invalido.\n");
        return;
    }

    novo = malloc(sizeof(No_Animal));

    if (novo == NULL) {
        printf("Erro ao alocar memoria para o animal.\n");
        return;
    }

    stmt = mysql_stmt_init(conexao);

    if (stmt == NULL) {
        printf("Erro ao inicializar o comando SQL.\n");
        free(novo);
        return;
    }

    const char *sql =
        "INSERT INTO Animal "
        "(sit_animal, cor, nome, porte, especie, raca, sexo, data_nasc_aprox, ID_Abrigo) "
        "VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?)";

    if (mysql_stmt_prepare(stmt, sql, (unsigned long)strlen(sql)) != 0) {
        printf("Erro ao preparar INSERT: %s\n", mysql_stmt_error(stmt));
        mysql_stmt_close(stmt);
        free(novo);
        return;
    }

    memset(parametros, 0, sizeof(parametros));

    // Configura os oito campos de texto
    char *campos[8] = {
        animal->sit_animal,
        animal->cor,
        animal->nome,
        animal->porte,
        animal->especie,
        animal->raca,
        animal->sexo,
        animal->data_nasc_aprox
    };

    unsigned long capacidades[8] = {
        sizeof(animal->sit_animal),
        sizeof(animal->cor),
        sizeof(animal->nome),
        sizeof(animal->porte),
        sizeof(animal->especie),
        sizeof(animal->raca),
        sizeof(animal->sexo),
        sizeof(animal->data_nasc_aprox)
    };

    for (int i = 0; i < 8; i++) {

        parametros[i].buffer_type = MYSQL_TYPE_STRING;
        parametros[i].buffer = campos[i];
        parametros[i].buffer_length = capacidades[i];

        tamanhos[i] = (unsigned long)strlen(campos[i]);
        parametros[i].length = &tamanhos[i];
    }

    // Configura o ID do abrigo
    abrigo_nulo = (animal->ID_Abrigo <= 0);

    parametros[8].buffer_type = MYSQL_TYPE_LONG;
    parametros[8].buffer = &animal->ID_Abrigo;
    parametros[8].buffer_length = sizeof(animal->ID_Abrigo);
    parametros[8].is_null = &abrigo_nulo;

    if (mysql_stmt_bind_param(stmt, parametros) != 0) {
        printf("Erro ao vincular parametros: %s\n", mysql_stmt_error(stmt));
        mysql_stmt_close(stmt);
        free(novo);
        return;
    }

    if (mysql_stmt_execute(stmt) != 0) {
        printf("Erro ao cadastrar animal: %s\n", mysql_stmt_error(stmt));
        mysql_stmt_close(stmt);
        free(novo);
        return;
    }

    // Recupera o registro gerado pelo banco
    animal->registro = (int)mysql_stmt_insert_id(stmt);

    mysql_stmt_close(stmt);

    if (animal->registro <= 0) {
        printf("Erro: registro do animal invalido.\n");
        free(novo);
        return;
    }

    // Insere o animal no final da lista
    novo->animal = *animal;
    novo->proximo = NULL;

    if (lista->cabeca == NULL) {
        lista->cabeca = novo;
    } else {

        atual = lista->cabeca;

        while (atual->proximo != NULL) {
            atual = atual->proximo;
        }

        atual->proximo = novo;
    }

    lista->tamanho++;

    printf("Animal cadastrado com sucesso! Registro: %d\n",
        animal->registro);
}


/* Exibe todos os animais da lista */
void show_Animal(lista_Animais *lista) {

    No_Animal *atual;

    if (lista == NULL) {
        printf("Lista invalida.\n");
        return;
    }

    if (lista->cabeca == NULL) {
        printf("Nenhum animal cadastrado.\n");
        return;
    }

    atual = lista->cabeca;

    printf("\n--- Lista de Animais ---\n");

    while (atual != NULL) {

        printf("\nRegistro: %d\n", atual->animal.registro);
        printf("Situacao: %s\n", atual->animal.sit_animal);
        printf("Cor: %s\n", atual->animal.cor);
        printf("Nome: %s\n", atual->animal.nome);
        printf("Porte: %s\n", atual->animal.porte);
        printf("Especie: %s\n", atual->animal.especie);
        printf("Raca: %s\n", atual->animal.raca);
        printf("Sexo: %s\n", atual->animal.sexo);
        printf("Nascimento: %s\n", atual->animal.data_nasc_aprox);

        if (atual->animal.ID_Abrigo > 0) {
            printf("ID do abrigo: %d\n", atual->animal.ID_Abrigo);
        } else {
            printf("Abrigo: Nenhum\n");
        }

        atual = atual->proximo;
    }
}


/* Busca um animal pelo registro */
Animal acessar_Animal(lista_Animais *lista, int registro) {

    Animal vazio = {0};
    No_Animal *atual;

    if (lista == NULL || registro <= 0) {
        printf("Erro: lista ou registro invalido.\n");
        return vazio;
    }

    atual = lista->cabeca;

    while (atual != NULL) {

        if (atual->animal.registro == registro) {
            return atual->animal;
        }

        atual = atual->proximo;
    }

    printf("Animal com registro %d nao encontrado.\n", registro);

    return vazio;
}


/* Carrega os animais do banco para a lista */
void carregar_Animal(lista_Animais *lista) {

    MYSQL_RES *resultado;
    MYSQL_ROW linha;

    No_Animal *novo;
    No_Animal *atual;

    if (conexao == NULL) {
        printf("Erro: banco de dados nao conectado.\n");
        return;
    }

    if (lista == NULL) {
        printf("Erro: lista invalida.\n");
        return;
    }

    if (lista->cabeca != NULL) {
        printf("Erro: a lista ja possui elementos.\n");
        return;
    }

    if (mysql_query(conexao,
        "SELECT registro, sit_animal, cor, nome, porte, especie, "
        "raca, sexo, data_nasc_aprox, ID_Abrigo "
        "FROM Animal ORDER BY registro") != 0) {

        printf("Erro ao consultar animais: %s\n", mysql_error(conexao));
        return;
    }

    resultado = mysql_store_result(conexao);

    if (resultado == NULL) {
        printf("Erro ao obter resultado: %s\n", mysql_error(conexao));
        return;
    }

    while ((linha = mysql_fetch_row(resultado)) != NULL) {

        novo = malloc(sizeof(No_Animal));

        if (novo == NULL) {
            printf("Erro ao alocar memoria para um animal.\n");
            break;
        }

        novo->animal.registro = atoi(linha[0]);

        strncpy(novo->animal.sit_animal, linha[1], 30);
        novo->animal.sit_animal[30] = '\0';

        strncpy(novo->animal.cor, linha[2], 10);
        novo->animal.cor[10] = '\0';

        strncpy(novo->animal.nome, linha[3], 40);
        novo->animal.nome[40] = '\0';

        strncpy(novo->animal.porte, linha[4], 10);
        novo->animal.porte[10] = '\0';

        strncpy(novo->animal.especie, linha[5], 25);
        novo->animal.especie[25] = '\0';

        strncpy(novo->animal.raca, linha[6], 25);
        novo->animal.raca[25] = '\0';

        strncpy(novo->animal.sexo, linha[7], 10);
        novo->animal.sexo[10] = '\0';

        strncpy(novo->animal.data_nasc_aprox, linha[8], 7);
        novo->animal.data_nasc_aprox[7] = '\0';

        // NULL no banco será representado por zero no programa
        if (linha[9] == NULL) {
            novo->animal.ID_Abrigo = 0;
        } else {
            novo->animal.ID_Abrigo = atoi(linha[9]);
        }

        novo->proximo = NULL;

        // Insere no final da lista
        if (lista->cabeca == NULL) {
            lista->cabeca = novo;
        } else {

            atual = lista->cabeca;

            while (atual->proximo != NULL) {
                atual = atual->proximo;
            }

            atual->proximo = novo;
        }

        lista->tamanho++;
    }

    mysql_free_result(resultado);

    printf("Animais carregados: %d\n", lista->tamanho);
}


/* Altera a situacao de um animal */
void altera_situacao_Animal(lista_Animais *lista, int registro, const char *nova_situacao) {

    No_Animal *atual;

    MYSQL_STMT *stmt;
    MYSQL_BIND parametros[2];

    unsigned long tamanho;

    if (conexao == NULL) {
        printf("Erro: banco de dados nao conectado.\n");
        return;
    }

    if (lista == NULL || registro <= 0 || nova_situacao == NULL) {
        printf("Erro: dados invalidos.\n");
        return;
    }

    if (strlen(nova_situacao) > 30) {
        printf("Erro: a situacao deve ter no maximo 30 caracteres.\n");
        return;
    }

    atual = lista->cabeca;

    while (atual != NULL && atual->animal.registro != registro) {
        atual = atual->proximo;
    }

    if (atual == NULL) {
        printf("Animal com registro %d nao encontrado na lista.\n", registro);
        return;
    }

    stmt = mysql_stmt_init(conexao);

    if (stmt == NULL) {
        printf("Erro ao inicializar o comando SQL.\n");
        return;
    }

    const char *sql =
        "UPDATE Animal SET sit_animal = ? WHERE registro = ?";

    if (mysql_stmt_prepare(stmt, sql, (unsigned long)strlen(sql)) != 0) {
        printf("Erro ao preparar UPDATE: %s\n", mysql_stmt_error(stmt));
        mysql_stmt_close(stmt);
        return;
    }

    memset(parametros, 0, sizeof(parametros));

    tamanho = (unsigned long)strlen(nova_situacao);

    parametros[0].buffer_type = MYSQL_TYPE_STRING;
    parametros[0].buffer = (void *)nova_situacao;
    parametros[0].buffer_length = 31;
    parametros[0].length = &tamanho;

    parametros[1].buffer_type = MYSQL_TYPE_LONG;
    parametros[1].buffer = &registro;
    parametros[1].buffer_length = sizeof(registro);

    if (mysql_stmt_bind_param(stmt, parametros) != 0) {
        printf("Erro ao vincular parametros: %s\n", mysql_stmt_error(stmt));
        mysql_stmt_close(stmt);
        return;
    }

    if (mysql_stmt_execute(stmt) != 0) {
        printf("Erro ao alterar situacao: %s\n", mysql_stmt_error(stmt));
        mysql_stmt_close(stmt);
        return;
    }

    mysql_stmt_close(stmt);

    // Atualiza a lista depois do sucesso no banco
    strncpy(atual->animal.sit_animal, nova_situacao, 30);
    atual->animal.sit_animal[30] = '\0';

    printf("Situacao do animal alterada com sucesso!\n");
}


/* Altera o abrigo associado ao animal */
void altera_Abrigo_Animal(lista_Animais *lista, int registro, int ID_Abrigo) {

    No_Animal *atual;

    MYSQL_STMT *stmt;
    MYSQL_BIND parametros[2];

    my_bool abrigo_nulo;

    if (conexao == NULL) {
        printf("Erro: banco de dados nao conectado.\n");
        return;
    }

    if (lista == NULL || registro <= 0) {
        printf("Erro: lista ou registro invalido.\n");
        return;
    }

    atual = lista->cabeca;

    while (atual != NULL && atual->animal.registro != registro) {
        atual = atual->proximo;
    }

    if (atual == NULL) {
        printf("Animal com registro %d nao encontrado na lista.\n", registro);
        return;
    }

    stmt = mysql_stmt_init(conexao);

    if (stmt == NULL) {
        printf("Erro ao inicializar o comando SQL.\n");
        return;
    }

    const char *sql =
        "UPDATE Animal SET ID_Abrigo = ? WHERE registro = ?";

    if (mysql_stmt_prepare(stmt, sql, (unsigned long)strlen(sql)) != 0) {
        printf("Erro ao preparar UPDATE: %s\n", mysql_stmt_error(stmt));
        mysql_stmt_close(stmt);
        return;
    }

    memset(parametros, 0, sizeof(parametros));

    abrigo_nulo = (ID_Abrigo <= 0);

    parametros[0].buffer_type = MYSQL_TYPE_LONG;
    parametros[0].buffer = &ID_Abrigo;
    parametros[0].buffer_length = sizeof(ID_Abrigo);
    parametros[0].is_null = &abrigo_nulo;

    parametros[1].buffer_type = MYSQL_TYPE_LONG;
    parametros[1].buffer = &registro;
    parametros[1].buffer_length = sizeof(registro);

    if (mysql_stmt_bind_param(stmt, parametros) != 0) {
        printf("Erro ao vincular parametros: %s\n", mysql_stmt_error(stmt));
        mysql_stmt_close(stmt);
        return;
    }

    if (mysql_stmt_execute(stmt) != 0) {
        printf("Erro ao alterar abrigo: %s\n", mysql_stmt_error(stmt));
        mysql_stmt_close(stmt);
        return;
    }

    mysql_stmt_close(stmt);

    // Zero representa NULL na lista
    atual->animal.ID_Abrigo = (ID_Abrigo > 0) ? ID_Abrigo : 0;

    printf("Abrigo do animal alterado com sucesso!\n");
}


/* Remove um animal do banco e da lista */
void remover_Animal(lista_Animais *lista, int registro) {

    No_Animal *atual;
    No_Animal *anterior = NULL;

    MYSQL_STMT *stmt;
    MYSQL_BIND parametro;

    if (conexao == NULL) {
        printf("Erro: banco de dados nao conectado.\n");
        return;
    }

    if (lista == NULL || registro <= 0) {
        printf("Erro: lista ou registro invalido.\n");
        return;
    }

    atual = lista->cabeca;

    while (atual != NULL && atual->animal.registro != registro) {
        anterior = atual;
        atual = atual->proximo;
    }

    if (atual == NULL) {
        printf("Animal com registro %d nao encontrado na lista.\n", registro);
        return;
    }

    stmt = mysql_stmt_init(conexao);

    if (stmt == NULL) {
        printf("Erro ao inicializar o comando SQL.\n");
        return;
    }

    const char *sql = "DELETE FROM Animal WHERE registro = ?";

    if (mysql_stmt_prepare(stmt, sql, (unsigned long)strlen(sql)) != 0) {
        printf("Erro ao preparar DELETE: %s\n", mysql_stmt_error(stmt));
        mysql_stmt_close(stmt);
        return;
    }

    memset(&parametro, 0, sizeof(MYSQL_BIND));

    parametro.buffer_type = MYSQL_TYPE_LONG;
    parametro.buffer = &registro;
    parametro.buffer_length = sizeof(registro);

    if (mysql_stmt_bind_param(stmt, &parametro) != 0) {
        printf("Erro ao vincular parametro: %s\n", mysql_stmt_error(stmt));
        mysql_stmt_close(stmt);
        return;
    }

    if (mysql_stmt_execute(stmt) != 0) {
        printf("Erro ao remover animal: %s\n", mysql_stmt_error(stmt));
        mysql_stmt_close(stmt);
        return;
    }

    if (mysql_stmt_affected_rows(stmt) == 0) {
        printf("Nenhum animal encontrado no banco com registro %d.\n",
            registro);
        mysql_stmt_close(stmt);
        return;
    }

    mysql_stmt_close(stmt);

    // Remove o nó da lista
    if (anterior == NULL) {
        lista->cabeca = atual->proximo;
    } else {
        anterior->proximo = atual->proximo;
    }

    free(atual);
    lista->tamanho--;

    printf("Animal com registro %d removido com sucesso!\n", registro);
}


/* Libera a memoria ocupada pela lista */
void liberar_Animal(lista_Animais *lista) {

    No_Animal *atual;
    No_Animal *aux;

    if (lista == NULL) {
        printf("Erro: lista invalida.\n");
        return;
    }

    atual = lista->cabeca;

    while (atual != NULL) {

        aux = atual;
        atual = atual->proximo;

        free(aux);
    }

    lista->cabeca = NULL;
    lista->tamanho = 0;

    printf("Memoria da lista de animais liberada.\n");
}
