
#include <stdio.h>
#include <stdlib.h>
#include <mysql.h>
#include <string.h>
#include <ctype.h>

#include "Consultas.h"
#include "conexao.h"


/* Consulta os animais associados a cada abrigo */
void consulta_Animais_por_Abrigo() {

    MYSQL_RES *resultado;
    MYSQL_ROW linha;

    int id_anterior = -1;

    if (conexao == NULL) {
        printf("Erro: banco de dados nao conectado.\n");
        return;
    }

    const char *sql =
        "SELECT a.ID, a.nome, an.registro, an.nome, an.sit_animal "
        "FROM Abrigo a "
        "LEFT JOIN Animal an ON a.ID = an.ID_Abrigo "
        "ORDER BY a.ID";

    if (mysql_query(conexao, sql) != 0) {
        printf("Erro ao consultar animais por abrigo: %s\n",
            mysql_error(conexao));
        return;
    }

    resultado = mysql_store_result(conexao);

    if (resultado == NULL) {
        printf("Erro ao obter resultado: %s\n",
            mysql_error(conexao));
        return;
    }

    if (mysql_num_rows(resultado) == 0) {
        printf("Nenhum abrigo cadastrado.\n");
        mysql_free_result(resultado);
        return;
    }

    printf("\n--- Animais por Abrigo ---\n");

    while ((linha = mysql_fetch_row(resultado)) != NULL) {

        int id_atual = atoi(linha[0]);

        /* Verifica se estamos exibindo um novo abrigo */
        if (id_atual != id_anterior) {

            printf("\n----------------------------\n");
            printf("Abrigo: %s\n", linha[1]);
            printf("ID: %s\n", linha[0]);

            id_anterior = id_atual;
        }

        /* Verifica se o abrigo possui animais */
        if (linha[2] == NULL) {

            printf("Nenhum animal associado.\n");

        } else {

            printf("\nRegistro: %s\n", linha[2]);
            printf("Animal: %s\n", linha[3]);
            printf("Situacao: %s\n", linha[4]);
        }
    }

    mysql_free_result(resultado);
}



void consulta_Historico_Adocoes() {
    MYSQL_RES *resultado;
    MYSQL_ROW linha;

    if (conexao == NULL) {
        printf("Erro: banco de dados nao conectado.\n");
        return;
    }

    const char *sql =
        "SELECT an.registro, an.nome, p.nome_completo, p.CPF, "
        "ad.data_adocao, ad.sit_adocao "
        "FROM Adocao ad "
        "INNER JOIN Animal an ON ad.registro_Animal = an.registro "
        "INNER JOIN Pessoa p ON ad.CPF_Pessoa = p.CPF "
        "ORDER BY ad.data_adocao DESC";

    if (mysql_query(conexao, sql) != 0) {
        printf("Erro ao consultar historico de adocoes: %s\n",
               mysql_error(conexao));
        return;
    }

    resultado = mysql_store_result(conexao);

    if (resultado == NULL) {
        printf("Erro ao obter resultado: %s\n", mysql_error(conexao));
        return;
    }

    if (mysql_num_rows(resultado) == 0) {
        printf("Nenhuma adocao cadastrada.\n");
        mysql_free_result(resultado);
        return;
    }

    printf("\n--- Historico de Adocoes ---\n");

    while ((linha = mysql_fetch_row(resultado)) != NULL) {
        printf("\n----------------------------\n");
        printf("Registro do animal: %s\n", linha[0]);
        printf("Nome do animal: %s\n", linha[1]);
        printf("Adotante: %s\n", linha[2]);
        printf("CPF: %s\n", linha[3]);
        printf("Data da adocao: %s\n", linha[4]);
        printf("Situacao: %s\n", linha[5]);
    }

    mysql_free_result(resultado);
}



void consulta_Historico_Interesses() {
    MYSQL_RES *resultado;
    MYSQL_ROW linha;

    if (conexao == NULL) {
        printf("Erro: banco de dados nao conectado.\n");
        return;
    }

    const char *sql =
        "SELECT i.data_interesse, an.registro, an.nome, "
        "p.nome_completo, p.CPF, i.sit_interesse "
        "FROM Interesse i "
        "INNER JOIN Animal an ON i.registro_Animal = an.registro "
        "INNER JOIN Pessoa p ON i.CPF_Pessoa = p.CPF "
        "ORDER BY i.data_interesse DESC";

    if (mysql_query(conexao, sql) != 0) {
        printf("Erro ao consultar historico de interesses: %s\n",
               mysql_error(conexao));
        return;
    }

    resultado = mysql_store_result(conexao);

    if (resultado == NULL) {
        printf("Erro ao obter resultado: %s\n", mysql_error(conexao));
        return;
    }

    if (mysql_num_rows(resultado) == 0) {
        printf("Nenhum interesse cadastrado.\n");
        mysql_free_result(resultado);
        return;
    }

    printf("\n--- Historico de Interesses ---\n");

    while ((linha = mysql_fetch_row(resultado)) != NULL) {
        printf("\n----------------------------\n");
        printf("Data do interesse: %s\n", linha[0]);
        printf("Registro do animal: %s\n", linha[1]);
        printf("Nome do animal: %s\n", linha[2]);
        printf("Pessoa interessada: %s\n", linha[3]);
        printf("CPF: %s\n", linha[4]);
        printf("Situacao do interesse: %s\n", linha[5]);
    }

    mysql_free_result(resultado);
}



void registrar_Interesse(lista_Animais *lista) {
    char cpf[12];
    char cpf_sql[25];
    char sql[200];

    int registro;

    MYSQL_RES *resultado;
    MYSQL_ROW linha;

    /* Verifica a conexao */
    if (conexao == NULL) {
        printf("Erro: banco de dados nao conectado.\n");
        return;
    }

    /* Esta funcao nao altera a lista de animais.
       O parametro e mantido para seguir a assinatura definida no projeto. */
    (void)lista;

    /* Solicita o CPF */
    printf("\n--- Registro de Interesse ---\n");
    printf("Informe o CPF da pessoa: ");

    if (scanf("%11s", cpf) != 1) {
        printf("Erro ao ler o CPF.\n");
        return;
    }

    /* Verifica se o CPF possui 11 digitos */
    if (strlen(cpf) != 11) {
        printf("CPF invalido. Informe os 11 digitos.\n");
        return;
    }

    for (int i = 0; i < 11; i++) {
        if (!isdigit((unsigned char)cpf[i])) {
            printf("CPF invalido. Utilize somente numeros.\n");
            return;
        }
    }

    /* Protege o CPF antes de utiliza-lo na consulta SQL */
    mysql_real_escape_string(conexao, cpf_sql, cpf, strlen(cpf));

    /* Verifica se a pessoa existe */
    snprintf(sql, sizeof(sql),
             "SELECT CPF FROM Pessoa WHERE CPF = '%s'",
             cpf_sql);

    if (mysql_query(conexao, sql) != 0) {
        printf("Erro ao consultar pessoa: %s\n", mysql_error(conexao));
        return;
    }

    resultado = mysql_store_result(conexao);

    if (resultado == NULL) {
        printf("Erro ao obter resultado: %s\n", mysql_error(conexao));
        return;
    }

    if (mysql_num_rows(resultado) == 0) {
        printf("Pessoa nao encontrada. Cadastre a pessoa primeiro.\n");
        mysql_free_result(resultado);
        return;
    }

    mysql_free_result(resultado);

    /* Consulta os animais disponiveis */
    const char *consulta_animais =
        "SELECT registro, nome, especie, porte "
        "FROM Animal "
        "WHERE sit_animal = 'Disponivel' "
        "ORDER BY nome";

    if (mysql_query(conexao, consulta_animais) != 0) {
        printf("Erro ao consultar animais: %s\n", mysql_error(conexao));
        return;
    }

    resultado = mysql_store_result(conexao);

    if (resultado == NULL) {
        printf("Erro ao obter resultado: %s\n", mysql_error(conexao));
        return;
    }

    if (mysql_num_rows(resultado) == 0) {
        printf("Nenhum animal disponivel no momento.\n");
        mysql_free_result(resultado);
        return;
    }

    /* Exibe os animais disponiveis */
    printf("\n--- Animais Disponiveis ---\n");

    while ((linha = mysql_fetch_row(resultado)) != NULL) {
        printf("\nRegistro: %s\n", linha[0]);
        printf("Nome: %s\n", linha[1]);
        printf("Especie: %s\n", linha[2]);
        printf("Porte: %s\n", linha[3]);
    }

    mysql_free_result(resultado);

    /* Solicita o animal escolhido */
    printf("\nInforme o registro do animal desejado: ");

    if (scanf("%d", &registro) != 1) {
        printf("Registro invalido.\n");
        return;
    }

    /* Verifica se o animal existe e continua disponivel */
    snprintf(sql, sizeof(sql),
             "SELECT registro FROM Animal "
             "WHERE registro = %d AND sit_animal = 'Disponivel'",
             registro);

    if (mysql_query(conexao, sql) != 0) {
        printf("Erro ao verificar animal: %s\n", mysql_error(conexao));
        return;
    }

    resultado = mysql_store_result(conexao);

    if (resultado == NULL) {
        printf("Erro ao obter resultado: %s\n", mysql_error(conexao));
        return;
    }

    if (mysql_num_rows(resultado) == 0) {
        printf("Animal inexistente ou indisponivel.\n");
        mysql_free_result(resultado);
        return;
    }

    mysql_free_result(resultado);

    /* Prepara a insercao do interesse */
    MYSQL_STMT *stmt = mysql_stmt_init(conexao);

    if (stmt == NULL) {
        printf("Erro ao inicializar comando: %s\n", mysql_error(conexao));
        return;
    }

    const char *insercao =
        "INSERT INTO Interesse "
        "(data_interesse, registro_Animal, CPF_Pessoa, sit_interesse) "
        "VALUES (CURDATE(), ?, ?, 'Pendente')";

    if (mysql_stmt_prepare(stmt, insercao, strlen(insercao)) != 0) {
        printf("Erro ao preparar insercao: %s\n", mysql_stmt_error(stmt));
        mysql_stmt_close(stmt);
        return;
    }

    /* Vincula os parametros */
    MYSQL_BIND parametros[2] = {0};

    unsigned long tamanho_cpf = strlen(cpf);

    parametros[0].buffer_type = MYSQL_TYPE_LONG;
    parametros[0].buffer = &registro;

    parametros[1].buffer_type = MYSQL_TYPE_STRING;
    parametros[1].buffer = cpf;
    parametros[1].buffer_length = sizeof(cpf);
    parametros[1].length = &tamanho_cpf;

    if (mysql_stmt_bind_param(stmt, parametros) != 0) {
        printf("Erro ao vincular parametros: %s\n", mysql_stmt_error(stmt));
        mysql_stmt_close(stmt);
        return;
    }

    /* Executa a insercao */
    if (mysql_stmt_execute(stmt) != 0) {
        printf("Erro ao registrar interesse: %s\n", mysql_stmt_error(stmt));
        mysql_stmt_close(stmt);
        return;
    }

    printf("\nInteresse registrado com sucesso!\n");
    printf("Registro do animal: %d\n", registro);
    printf("Situacao: Pendente\n");

    mysql_stmt_close(stmt);
}



void realizar_Adocao(lista_Animais *lista) {
    char cpf[12];
    char cpf_sql[25];
    char sql[600];

    int registro;

    MYSQL_RES *resultado;
    MYSQL_ROW linha;

    /* Verifica a conexao */
    if (conexao == NULL) {
        printf("Erro: banco de dados nao conectado.\n");
        return;
    }

    /* A lista nao sera utilizada nesta funcao */
    (void)lista;

    printf("\n--- Realizar Adocao ---\n");
    printf("Informe o CPF da pessoa: ");

    if (scanf("%11s", cpf) != 1) {
        printf("Erro ao ler o CPF.\n");
        return;
    }

    /* Valida o CPF */
    if (strlen(cpf) != 11) {
        printf("CPF invalido. Informe os 11 digitos.\n");
        return;
    }

    for (int i = 0; i < 11; i++) {
        if (!isdigit((unsigned char)cpf[i])) {
            printf("CPF invalido. Utilize somente numeros.\n");
            return;
        }
    }

    /* Prepara o CPF para a consulta SQL */
    mysql_real_escape_string(conexao, cpf_sql, cpf, strlen(cpf));

    /* Verifica se a pessoa existe */
    snprintf(sql, sizeof(sql),
             "SELECT CPF FROM Pessoa WHERE CPF = '%s'",
             cpf_sql);

    if (mysql_query(conexao, sql) != 0) {
        printf("Erro ao consultar pessoa: %s\n", mysql_error(conexao));
        return;
    }

    resultado = mysql_store_result(conexao);

    if (resultado == NULL) {
        printf("Erro ao obter resultado: %s\n", mysql_error(conexao));
        return;
    }

    if (mysql_num_rows(resultado) == 0) {
        printf("Pessoa nao encontrada.\n");
        mysql_free_result(resultado);
        return;
    }

    mysql_free_result(resultado);

    /* Consulta os animais com interesse pendente da pessoa */
    snprintf(sql, sizeof(sql),
        "SELECT DISTINCT an.registro, an.nome, an.especie, an.porte "
        "FROM Interesse i "
        "INNER JOIN Animal an ON i.registro_Animal = an.registro "
        "WHERE i.CPF_Pessoa = '%s' "
        "AND i.sit_interesse = 'Pendente' "
        "AND an.sit_animal = 'Disponivel' "
        "ORDER BY an.nome",
        cpf_sql);

    if (mysql_query(conexao, sql) != 0) {
        printf("Erro ao consultar interesses: %s\n", mysql_error(conexao));
        return;
    }

    resultado = mysql_store_result(conexao);

    if (resultado == NULL) {
        printf("Erro ao obter resultado: %s\n", mysql_error(conexao));
        return;
    }

    if (mysql_num_rows(resultado) == 0) {
        printf("A pessoa nao possui interesses pendentes em animais disponiveis.\n");
        mysql_free_result(resultado);
        return;
    }

    /* Exibe os animais */
    printf("\n--- Animais Disponiveis para Adocao ---\n");

    while ((linha = mysql_fetch_row(resultado)) != NULL) {
        printf("\nRegistro: %s\n", linha[0]);
        printf("Nome: %s\n", linha[1]);
        printf("Especie: %s\n", linha[2]);
        printf("Porte: %s\n", linha[3]);
    }

    mysql_free_result(resultado);

    /* Solicita o animal escolhido */
    printf("\nInforme o registro do animal que sera adotado: ");

    if (scanf("%d", &registro) != 1) {
        printf("Registro invalido.\n");
        return;
    }

    /* Inicia uma transacao */
    if (mysql_query(conexao, "START TRANSACTION") != 0) {
        printf("Erro ao iniciar transacao: %s\n", mysql_error(conexao));
        return;
    }

    /* Verifica novamente se o interesse continua pendente
       e se o animal continua disponivel */
    snprintf(sql, sizeof(sql),
        "SELECT i.registro_Animal "
        "FROM Interesse i "
        "INNER JOIN Animal an ON i.registro_Animal = an.registro "
        "WHERE i.CPF_Pessoa = '%s' "
        "AND i.registro_Animal = %d "
        "AND i.sit_interesse = 'Pendente' "
        "AND an.sit_animal = 'Disponivel'",
        cpf_sql, registro);

    if (mysql_query(conexao, sql) != 0) {
        printf("Erro ao verificar interesse: %s\n", mysql_error(conexao));
        mysql_query(conexao, "ROLLBACK");
        return;
    }

    resultado = mysql_store_result(conexao);

    if (resultado == NULL) {
        printf("Erro ao obter resultado: %s\n", mysql_error(conexao));
        mysql_query(conexao, "ROLLBACK");
        return;
    }

    if (mysql_num_rows(resultado) == 0) {
        printf("Interesse inexistente ou animal indisponivel.\n");
        mysql_free_result(resultado);
        mysql_query(conexao, "ROLLBACK");
        return;
    }

    mysql_free_result(resultado);

    /* Atualiza a situacao do animal */
    snprintf(sql, sizeof(sql),
        "UPDATE Animal SET sit_animal = 'Adotado' "
        "WHERE registro = %d AND sit_animal = 'Disponivel'",
        registro);

    if (mysql_query(conexao, sql) != 0 ||
        mysql_affected_rows(conexao) != 1) {
        printf("Erro ao atualizar animal: %s\n", mysql_error(conexao));
        mysql_query(conexao, "ROLLBACK");
        return;
    }

    /* Registra a adocao */
    snprintf(sql, sizeof(sql),
        "INSERT INTO Adocao "
        "(registro_Animal, CPF_Pessoa, data_adocao, sit_adocao) "
        "VALUES (%d, '%s', CURDATE(), 'Concluida')",
        registro, cpf_sql);

    if (mysql_query(conexao, sql) != 0) {
        printf("Erro ao registrar adocao: %s\n", mysql_error(conexao));
        mysql_query(conexao, "ROLLBACK");
        return;
    }

    /* Aprova os interesses pendentes da pessoa que adotou */
    snprintf(sql, sizeof(sql),
        "UPDATE Interesse SET sit_interesse = 'Aprovado' "
        "WHERE registro_Animal = %d "
        "AND CPF_Pessoa = '%s' "
        "AND sit_interesse = 'Pendente'",
        registro, cpf_sql);

    if (mysql_query(conexao, sql) != 0 ||
        mysql_affected_rows(conexao) == 0) {
        printf("Erro ao aprovar interesse: %s\n", mysql_error(conexao));
        mysql_query(conexao, "ROLLBACK");
        return;
    }

    /* Recusa os interesses pendentes das outras pessoas */
    snprintf(sql, sizeof(sql),
        "UPDATE Interesse SET sit_interesse = 'Recusado' "
        "WHERE registro_Animal = %d "
        "AND CPF_Pessoa <> '%s' "
        "AND sit_interesse = 'Pendente'",
        registro, cpf_sql);

    if (mysql_query(conexao, sql) != 0) {
        printf("Erro ao atualizar outros interesses: %s\n", mysql_error(conexao));
        mysql_query(conexao, "ROLLBACK");
        return;
    }

    /* Confirma todas as alteracoes */
    if (mysql_query(conexao, "COMMIT") != 0) {
        printf("Erro ao confirmar adocao: %s\n", mysql_error(conexao));
        mysql_query(conexao, "ROLLBACK");
        return;
    }

    printf("\nAdocao realizada com sucesso!\n");
    printf("Registro do animal: %d\n", registro);
    printf("Situacao do animal: Adotado\n");
    printf("Situacao da adocao: Concluida\n");
    printf("Interesse aprovado!\n");

}
