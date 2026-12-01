#include <stdio.h>
#include "conexao.h"

MYSQL *conexao = NULL;

MYSQL *conectar_BD() {
    my_bool ssl_enforce = 0;
    my_bool ssl_verify = 0;

    conexao = mysql_init(NULL);

    if (conexao == NULL) {
        printf("Erro ao inicializar a conexao.\n");
        return NULL;
    }

    mysql_options(conexao, MYSQL_OPT_SSL_ENFORCE, &ssl_enforce);
    mysql_options(conexao, MYSQL_OPT_SSL_VERIFY_SERVER_CERT, &ssl_verify);

    if (mysql_real_connect(
        conexao,
        "localhost",
        "root",
        "",
        "sistAdocao",
        3306,
        NULL,
        0
    ) == NULL) {
        printf("Erro na conexao: %s\n", mysql_error(conexao));
        mysql_close(conexao);
        conexao = NULL;
        return NULL;
    }

    printf("Conexao com o banco estabelecida!\n");

    return conexao;
}

void desconectar_BD(MYSQL *conexao_recebida) {
    if (conexao_recebida != NULL) {
        mysql_close(conexao_recebida);

        if (conexao_recebida == conexao) {
            conexao = NULL;
        }

        printf("Conexao encerrada.\n");
    }
}