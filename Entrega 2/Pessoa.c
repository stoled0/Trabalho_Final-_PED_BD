
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <mysql.h>

#include "Pessoa.h"
#include "conexao.h"

/* Cadastra os dados de uma pessoa */
Pessoa cadastrar_Pessoa() {

    Pessoa pessoa;

    printf("\n--- Cadastro de Pessoa ---\n");

    printf("CPF: ");
    scanf(" %11s", pessoa.CPF);

    printf("Nome completo: ");
    scanf(" %40[^\n]", pessoa.nome_completo);

    printf("Email: ");
    scanf(" %40s", pessoa.email);

    printf("Endereco: ");
    scanf(" %200[^\n]", pessoa.endereco);

    printf("Telefone: ");
    scanf(" %11s", pessoa.telefone);

    return pessoa;
}


/* Insere uma pessoa no banco e na lista */
void insert_Pessoa(lista_Pessoas *lista, Pessoa pessoa) {

    No_Pessoa *novo;

    MYSQL_STMT *stmt;
    MYSQL_BIND parametros[5];

    unsigned long tamanhos[5];

    if (conexao == NULL) {
        printf("Erro: banco de dados nao conectado.\n");
        return;
    }

    if (lista == NULL) {
        printf("Erro: lista invalida.\n");
        return;
    }

    novo = (No_Pessoa *) malloc(sizeof(No_Pessoa));

    if (novo == NULL) {
        printf("Erro ao alocar memoria para a pessoa.\n");
        return;
    }

    stmt = mysql_stmt_init(conexao);

    if (stmt == NULL) {
        printf("Erro ao inicializar o comando SQL.\n");
        free(novo);
        return;
    }

    const char *sql =
        "INSERT INTO Pessoa (CPF, nome_completo, email, endereco, telefone) "
        "VALUES (?, ?, ?, ?, ?)";

    if (mysql_stmt_prepare(stmt, sql, (unsigned long)strlen(sql)) != 0) {
        printf("Erro ao preparar INSERT: %s\n", mysql_stmt_error(stmt));
        mysql_stmt_close(stmt);
        free(novo);
        return;
    }

    memset(parametros, 0, sizeof(parametros));

    tamanhos[0] = (unsigned long)strlen(pessoa.CPF);
    tamanhos[1] = (unsigned long)strlen(pessoa.nome_completo);
    tamanhos[2] = (unsigned long)strlen(pessoa.email);
    tamanhos[3] = (unsigned long)strlen(pessoa.endereco);
    tamanhos[4] = (unsigned long)strlen(pessoa.telefone);

    parametros[0].buffer_type = MYSQL_TYPE_STRING;
    parametros[0].buffer = pessoa.CPF;
    parametros[0].buffer_length = sizeof(pessoa.CPF);
    parametros[0].length = &tamanhos[0];

    parametros[1].buffer_type = MYSQL_TYPE_STRING;
    parametros[1].buffer = pessoa.nome_completo;
    parametros[1].buffer_length = sizeof(pessoa.nome_completo);
    parametros[1].length = &tamanhos[1];

    parametros[2].buffer_type = MYSQL_TYPE_STRING;
    parametros[2].buffer = pessoa.email;
    parametros[2].buffer_length = sizeof(pessoa.email);
    parametros[2].length = &tamanhos[2];

    parametros[3].buffer_type = MYSQL_TYPE_STRING;
    parametros[3].buffer = pessoa.endereco;
    parametros[3].buffer_length = sizeof(pessoa.endereco);
    parametros[3].length = &tamanhos[3];

    parametros[4].buffer_type = MYSQL_TYPE_STRING;
    parametros[4].buffer = pessoa.telefone;
    parametros[4].buffer_length = sizeof(pessoa.telefone);
    parametros[4].length = &tamanhos[4];

    if (mysql_stmt_bind_param(stmt, parametros) != 0) {
        printf("Erro ao vincular parametros: %s\n", mysql_stmt_error(stmt));
        mysql_stmt_close(stmt);
        free(novo);
        return;
    }

    if (mysql_stmt_execute(stmt) != 0) {
        printf("Erro ao cadastrar pessoa: %s\n", mysql_stmt_error(stmt));
        mysql_stmt_close(stmt);
        free(novo);
        return;
    }

    mysql_stmt_close(stmt);

    /* Copia os dados para o novo no */
    novo->pessoa = pessoa;
    novo->proximo = NULL;

    /* Insere no final da lista */
    if (lista->cabeca == NULL) {
        lista->cabeca = novo;
    }
    else {
        No_Pessoa *atual = lista->cabeca;

        while (atual->proximo != NULL) {
            atual = atual->proximo;
        }

        atual->proximo = novo;
    }

    lista->tamanho++;

    printf("Pessoa cadastrada com sucesso!\n");
}


/* Mostra todas as pessoas cadastradas */
void show_Pessoa(lista_Pessoas *lista) {

    No_Pessoa *atual;

    if (lista == NULL || lista->cabeca == NULL) {
        printf("Nenhuma pessoa cadastrada.\n");
        return;
    }

    atual = lista->cabeca;

    printf("\n--- Lista de Pessoas ---\n");

    while (atual != NULL) {

        printf("\nCPF: %s\n", atual->pessoa.CPF);
        printf("Nome: %s\n", atual->pessoa.nome_completo);
        printf("Email: %s\n", atual->pessoa.email);
        printf("Endereco: %s\n", atual->pessoa.endereco);
        printf("Telefone: %s\n", atual->pessoa.telefone);

        atual = atual->proximo;
    }

    printf("\nTotal de pessoas: %d\n", lista->tamanho);
}


/* Procura uma pessoa pelo CPF */
Pessoa acessar_Pessoa(lista_Pessoas *lista, char CPF[]) {

    No_Pessoa *atual;

    Pessoa pessoa_encontrada = {0};

    if (lista == NULL || CPF == NULL) {
        printf("Erro: parametros invalidos.\n");
        return pessoa_encontrada;
    }

    atual = lista->cabeca;

    while (atual != NULL) {

        if (strcmp(atual->pessoa.CPF, CPF) == 0) {
            return atual->pessoa;
        }

        atual = atual->proximo;
    }

    printf("Pessoa com CPF %s nao encontrada.\n", CPF);

    return pessoa_encontrada;
}


/* Carrega todas as pessoas do banco para a lista */
void carregar_Pessoa(lista_Pessoas *lista) {

    MYSQL_RES *resultado;
    MYSQL_ROW linha;

    No_Pessoa *novo;
    No_Pessoa *atual;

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

    const char *sql =
        "SELECT CPF, nome_completo, email, endereco, telefone FROM Pessoa ORDER BY CPF";

    if (mysql_query(conexao, sql) != 0) {
        printf("Erro ao carregar pessoas: %s\n", mysql_error(conexao));
        return;
    }

    resultado = mysql_store_result(conexao);

    if (resultado == NULL) {
        printf("Erro ao obter resultado: %s\n", mysql_error(conexao));
        return;
    }

    while ((linha = mysql_fetch_row(resultado)) != NULL) {

        novo = (No_Pessoa *) malloc(sizeof(No_Pessoa));

        if (novo == NULL) {
            printf("Erro ao alocar memoria para uma pessoa.\n");
            break;
        }

        strncpy(novo->pessoa.CPF, linha[0], sizeof(novo->pessoa.CPF) - 1);
        novo->pessoa.CPF[sizeof(novo->pessoa.CPF) - 1] = '\0';

        strncpy(novo->pessoa.nome_completo, linha[1], sizeof(novo->pessoa.nome_completo) - 1);
        novo->pessoa.nome_completo[sizeof(novo->pessoa.nome_completo) - 1] = '\0';

        if (linha[2] != NULL) {
            strncpy(novo->pessoa.email, linha[2], sizeof(novo->pessoa.email) - 1);
            novo->pessoa.email[sizeof(novo->pessoa.email) - 1] = '\0';
        }
        else {
            novo->pessoa.email[0] = '\0';
        }

        strncpy(novo->pessoa.endereco, linha[3], sizeof(novo->pessoa.endereco) - 1);
        novo->pessoa.endereco[sizeof(novo->pessoa.endereco) - 1] = '\0';

        if (linha[4] != NULL) {
            strncpy(novo->pessoa.telefone, linha[4], sizeof(novo->pessoa.telefone) - 1);
            novo->pessoa.telefone[sizeof(novo->pessoa.telefone) - 1] = '\0';
        }
        else {
            novo->pessoa.telefone[0] = '\0';
        }

        novo->proximo = NULL;

        if (lista->cabeca == NULL) {
            lista->cabeca = novo;
        }
        else {
            atual = lista->cabeca;

            while (atual->proximo != NULL) {
                atual = atual->proximo;
            }

            atual->proximo = novo;
        }

        lista->tamanho++;
    }

    mysql_free_result(resultado);

    printf("Pessoas carregadas: %d\n", lista->tamanho);
}


/* Remove uma pessoa do banco e da lista */
void remover_Pessoa(lista_Pessoas *lista, char CPF[]) {

    No_Pessoa *atual;
    No_Pessoa *anterior = NULL;

    MYSQL_STMT *stmt;
    MYSQL_BIND parametro;

    unsigned long tamanho;

    if (conexao == NULL) {
        printf("Erro: banco de dados nao conectado.\n");
        return;
    }

    if (lista == NULL || CPF == NULL) {
        printf("Erro: parametros invalidos.\n");
        return;
    }

    atual = lista->cabeca;

    while (atual != NULL && strcmp(atual->pessoa.CPF, CPF) != 0) {
        anterior = atual;
        atual = atual->proximo;
    }

    if (atual == NULL) {
        printf("Pessoa com CPF %s nao encontrada na lista.\n", CPF);
        return;
    }

    stmt = mysql_stmt_init(conexao);

    if (stmt == NULL) {
        printf("Erro ao inicializar o comando SQL.\n");
        return;
    }

    const char *sql = "DELETE FROM Pessoa WHERE CPF = ?";

    if (mysql_stmt_prepare(stmt, sql, (unsigned long)strlen(sql)) != 0) {
        printf("Erro ao preparar DELETE: %s\n", mysql_stmt_error(stmt));
        mysql_stmt_close(stmt);
        return;
    }

    memset(&parametro, 0, sizeof(parametro));

    tamanho = (unsigned long)strlen(CPF);

    parametro.buffer_type = MYSQL_TYPE_STRING;
    parametro.buffer = CPF;
    parametro.buffer_length = 12;
    parametro.length = &tamanho;

    if (mysql_stmt_bind_param(stmt, &parametro) != 0) {
        printf("Erro ao vincular parametro: %s\n", mysql_stmt_error(stmt));
        mysql_stmt_close(stmt);
        return;
    }

    if (mysql_stmt_execute(stmt) != 0) {
        printf("Erro ao remover pessoa: %s\n", mysql_stmt_error(stmt));
        mysql_stmt_close(stmt);
        return;
    }

    if (mysql_stmt_affected_rows(stmt) == 0) {
        printf("Nenhuma pessoa foi removida do banco.\n");
        mysql_stmt_close(stmt);
        return;
    }

    mysql_stmt_close(stmt);

    /* Remove o no da lista */
    if (anterior == NULL) {
        lista->cabeca = atual->proximo;
    }
    else {
        anterior->proximo = atual->proximo;
    }

    free(atual);

    lista->tamanho--;

    printf("Pessoa com CPF %s removida com sucesso!\n", CPF);
}


/* Libera toda a memoria utilizada pela lista */
void liberar_Pessoa(lista_Pessoas *lista) {

    No_Pessoa *atual;
    No_Pessoa *proximo;

    if (lista == NULL) {
        return;
    }

    atual = lista->cabeca;

    while (atual != NULL) {

        proximo = atual->proximo;

        free(atual);

        atual = proximo;
    }

    lista->cabeca = NULL;
    lista->tamanho = 0;

    printf("Memoria da lista de pessoas liberada.\n");
}
