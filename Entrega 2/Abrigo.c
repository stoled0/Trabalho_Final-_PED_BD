#include <stdio.h>
#include <stdlib.h>
#include <mysql.h>
#include <string.h>

#include "Abrigo.h"
#include "conexao.h"


Abrigo cadastrar_Abrigo() {

    Abrigo abrigo; /*cria uma variável local para armazenar os dados.*/

    printf("\n--- Cadastro de Abrigo ---\n"); 

    printf("Nome: ");
    scanf(" %40[^\n]", abrigo.nome);/*ler nomes com espaços limitando caracteres*/

    printf("Endereco: ");
    scanf(" %200[^\n]", abrigo.endereco);/*ler endereços com espaços limitando caracteres*/

    printf("Telefone: ");
    scanf(" %11s", abrigo.telefone);/*ler telefone sem espaços*/

    printf("Email: ");
    scanf(" %40s", abrigo.email);/*ler email sem espaços*/

    abrigo.ID = 0; /*id ainda não foi gerado pelo bd, vai ser gerado ao ser inserido na lista*/

    return abrigo;/*retorna uma estrutura do tipo Abrigo*/
}



void insert_Abrigo(lista_Abrigos *lista, Abrigo *abrigo) {

    No_Abrigo *novo;
    No_Abrigo *atual;
    MYSQL_STMT *stmt; /*cria um ponteiro para uma estrutura do tipo MYSQL_STMT que é uma consulta preparada*/
    MYSQL_BIND parametros[4]; /*cria um vetor com 4 posições que vai receber os parametros do comando SQL*/

    if (conexao == NULL) { /*verifica se ta conectado ao banco de dados*/
        printf("Erro: banco de dados nao conectado.\n");
        return;
    }

    if (lista == NULL || abrigo == NULL) { /*verifica se a lista e o objeto Abrigo são validos*/
        printf("Erro: lista ou abrigo invalido.\n");
        return;
    }

    novo = malloc(sizeof(No_Abrigo));

    if (novo == NULL) { /*valida se a alocação de memoria funcionou*/
        printf("Erro ao alocar memoria para o abrigo.\n");
        return;
    }

    stmt = mysql_stmt_init(conexao); /*cria e inicializa a estrutura utilizando a variavel conexao que representa a conexao com o BD*/

    if (stmt == NULL) { /*valida se a inicialização do comando funcionou*/
        printf("Erro ao inicializar o comando SQL.\n");
        free(novo);
        return;
    }

    const char *sql =
        "INSERT INTO Abrigo (nome, endereco, telefone, email) "/*comando SQL*/
        "VALUES (?, ?, ?, ?)";

    if (mysql_stmt_prepare(stmt, sql, (unsigned long)strlen(sql)) != 0) { /*executa e verifica se a execução do comando SQL funcionou*/
        printf("Erro ao preparar INSERT: %s\n", mysql_stmt_error(stmt));
        mysql_stmt_close(stmt);
        free(novo);
        return;
    }

    for (int i = 0; i < 4; i++) { /*preenche o vetor de parametros com 0 para não pegar lixo da memoria*/
        memset(&parametros[i], 0, sizeof(MYSQL_BIND)); /*e informa que os 4 parametros são texto*/
        parametros[i].buffer_type = MYSQL_TYPE_STRING;
    }

    /*vincula os parametros em suas respectivas posições e informa o tamanho necessario para armazenar cada um*/
    parametros[0].buffer = abrigo->nome;
    parametros[0].buffer_length = sizeof(abrigo->nome);

    parametros[1].buffer = abrigo->endereco;
    parametros[1].buffer_length = sizeof(abrigo->endereco);

    parametros[2].buffer = abrigo->telefone;
    parametros[2].buffer_length = sizeof(abrigo->telefone);

    parametros[3].buffer = abrigo->email;
    parametros[3].buffer_length = sizeof(abrigo->email);

    if (mysql_stmt_bind_param(stmt, parametros) != 0) { /*executa e verifica se os parametros foram devidamente vinculados*/
        printf("Erro ao vincular parametros: %s\n", mysql_stmt_error(stmt));
        mysql_stmt_close(stmt);
        free(novo);
        return;
    }

    if (mysql_stmt_execute(stmt) != 0) { /*executa e verifica se o comando foi executado sem problemas*/
        printf("Erro ao cadastrar abrigo: %s\n", mysql_stmt_error(stmt));
        mysql_stmt_close(stmt);
        free(novo);
        return;
    }

    abrigo->ID = (int)mysql_stmt_insert_id(stmt);

    if (abrigo->ID <= 0) {
        printf("Erro: ID do abrigo invalido.\n");
        mysql_stmt_close(stmt);
        free(novo);
        return;
    }

    mysql_stmt_close(stmt);

    novo->abrigo = *abrigo;
    novo->proximo = NULL; /*o novo nó será o último da lista*/

    if (lista->cabeca == NULL) {
        lista->cabeca = novo; /*se a lista estiver vazia, o novo nó será a cabeça*/
    } else {
        atual = lista->cabeca;

        while (atual->proximo != NULL) { /*percorre a lista até encontrar o último nó*/
            atual = atual->proximo;
        }

        atual->proximo = novo; /*vincula o último nó ao novo*/
    }

    lista->tamanho++;

    printf("Abrigo cadastrado com sucesso! ID: %d\n", abrigo->ID);
}



void show_Abrigo(lista_Abrigos *lista) {

    
    if (lista == NULL) { /*Verifica se a lista é válida*/
        printf("Lista invalida.\n");
        return;
    }

    
    if (lista->cabeca == NULL) { /*Verifica se existem abrigos cadastrados*/
        printf("Nenhum abrigo cadastrado.\n");
        return;
    }

    No_Abrigo *atual = lista->cabeca;

    printf("\n--- Lista de Abrigos ---\n");

     
    while (atual != NULL) { /*Percorre todos os nós da lista*/

        printf("\nID: %d\n", atual->abrigo.ID);
        printf("Nome: %s\n", atual->abrigo.nome);
        printf("Endereco: %s\n", atual->abrigo.endereco);
        printf("Telefone: %s\n", atual->abrigo.telefone);
        printf("Email: %s\n", atual->abrigo.email);

        atual = atual->proximo;
    }
}



Abrigo acessar_Abrigo(lista_Abrigos *lista, int ID) {

    Abrigo vazio = {0}; /*estrutura retornada caso o abrigo não seja encontrado*/
    No_Abrigo *atual;

    if (lista == NULL || ID <= 0) {
        printf("Erro: lista ou ID invalido.\n");
        return vazio;
    }

    atual = lista->cabeca;

    // Percorre a lista procurando o ID informado
    while (atual != NULL) {

        if (atual->abrigo.ID == ID) {
            return atual->abrigo; /*retorna o abrigo encontrado*/
        }

        atual = atual->proximo;
    }

    printf("Abrigo com ID %d nao encontrado.\n", ID);

    return vazio;
}



void remover_Abrigo(lista_Abrigos *lista, int ID) {

    No_Abrigo *atual;
    No_Abrigo *anterior = NULL;

    MYSQL_STMT *stmt;
    MYSQL_BIND parametro;

    if (conexao == NULL) {
        printf("Erro: banco de dados nao conectado.\n");
        return;
    }

    if (lista == NULL || ID <= 0) {
        printf("Erro: lista ou ID invalido.\n");
        return;
    }

    atual = lista->cabeca;

    // Procura o abrigo na lista pelo ID
    while (atual != NULL && atual->abrigo.ID != ID) {
        anterior = atual;
        atual = atual->proximo;
    }

    if (atual == NULL) {
        printf("Abrigo com ID %d nao encontrado na lista.\n", ID);
        return;
    }

    // Inicializa o comando SQL
    stmt = mysql_stmt_init(conexao);

    if (stmt == NULL) {
        printf("Erro ao inicializar o comando SQL.\n");
        return;
    }

    const char *sql = "DELETE FROM Abrigo WHERE ID = ?";

    // Prepara o comando SQL
    if (mysql_stmt_prepare(stmt, sql, (unsigned long)strlen(sql)) != 0) {
        printf("Erro ao preparar DELETE: %s\n", mysql_stmt_error(stmt));
        mysql_stmt_close(stmt);
        return;
    }

    // Configura o parametro que representa o ID
    memset(&parametro, 0, sizeof(MYSQL_BIND));
    parametro.buffer_type = MYSQL_TYPE_LONG;
    parametro.buffer = &ID;
    parametro.buffer_length = sizeof(ID);

    // Vincula o ID ao ponto de interrogacao do comando SQL
    if (mysql_stmt_bind_param(stmt, &parametro) != 0) {
        printf("Erro ao vincular parametro: %s\n", mysql_stmt_error(stmt));
        mysql_stmt_close(stmt);
        return;
    }

    // Executa a exclusao no banco de dados
    if (mysql_stmt_execute(stmt) != 0) {
        printf("Erro ao remover abrigo: %s\n", mysql_stmt_error(stmt));
        mysql_stmt_close(stmt);
        return;
    }

    // Verifica se algum registro foi removido
    if (mysql_stmt_affected_rows(stmt) == 0) {
        printf("Nenhum abrigo encontrado no banco de dados com ID %d.\n", ID);
        mysql_stmt_close(stmt);
        return;
    }

    mysql_stmt_close(stmt);

    // Remove o nó da lista encadeada
    if (anterior == NULL) {
        lista->cabeca = atual->proximo;
    } else {
        anterior->proximo = atual->proximo;
    }

    free(atual);
    lista->tamanho--;

    printf("Abrigo com ID %d removido com sucesso!\n", ID);
}



void carregar_Abrigo(lista_Abrigos *lista) {

    MYSQL_RES *resultado;
    MYSQL_ROW linha;
    MYSQL *conexao_local;

    No_Abrigo *novo;
    No_Abrigo *atual;

    if (conexao == NULL) {
        printf("Erro: banco de dados nao conectado.\n");
        return;
    }

    if (lista == NULL) {
        printf("Erro: lista invalida.\n");
        return;
    }

    // Evita carregar os mesmos registros novamente
    if (lista->cabeca != NULL) {
        printf("Erro: a lista ja possui elementos.\n");
        return;
    }

    conexao_local = conexao;

    // Consulta todos os abrigos cadastrados
    if (mysql_query(conexao_local,
        "SELECT ID, nome, endereco, telefone, email FROM Abrigo") != 0) {

        printf("Erro ao consultar abrigos: %s\n",
            mysql_error(conexao_local));
        return;
    }

    // Armazena o resultado da consulta
    resultado = mysql_store_result(conexao_local);

    if (resultado == NULL) {
        printf("Erro ao obter resultado: %s\n",
            mysql_error(conexao_local));
        return;
    }

    // Percorre cada registro retornado pelo banco
    while ((linha = mysql_fetch_row(resultado)) != NULL) {

        novo = malloc(sizeof(No_Abrigo));

        if (novo == NULL) {
            printf("Erro ao alocar memoria para um abrigo.\n");
            break;
        }

        // Copia os dados do banco para a estrutura
        novo->abrigo.ID = atoi(linha[0]);

        strncpy(novo->abrigo.nome, linha[1],
            sizeof(novo->abrigo.nome) - 1);
        novo->abrigo.nome[sizeof(novo->abrigo.nome) - 1] = '\0';

        strncpy(novo->abrigo.endereco, linha[2],
            sizeof(novo->abrigo.endereco) - 1);
        novo->abrigo.endereco[sizeof(novo->abrigo.endereco) - 1] = '\0';

        strncpy(novo->abrigo.telefone, linha[3],
            sizeof(novo->abrigo.telefone) - 1);
        novo->abrigo.telefone[sizeof(novo->abrigo.telefone) - 1] = '\0';

        strncpy(novo->abrigo.email, linha[4],
            sizeof(novo->abrigo.email) - 1);
        novo->abrigo.email[sizeof(novo->abrigo.email) - 1] = '\0';

        novo->proximo = NULL;

        // Insere o novo nó no final da lista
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

    printf("Abrigos carregados: %d\n", lista->tamanho);
}



void liberar_Abrigo(lista_Abrigos *lista) {

    No_Abrigo *atual;
    No_Abrigo *aux;

    if (lista == NULL) {
        printf("Erro: lista invalida.\n");
        return;
    }

    atual = lista->cabeca;

    // Percorre a lista liberando cada nó
    while (atual != NULL) {

        aux = atual;
        atual = atual->proximo;

        free(aux);
    }

    // Deixa a lista vazia
    lista->cabeca = NULL;
    lista->tamanho = 0;

    printf("Memoria da lista de abrigos liberada.\n");
}