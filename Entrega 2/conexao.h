
#ifndef CONEXAO_H
#define CONEXAO_H

#include <mysql.h>

extern MYSQL *conexao;

MYSQL *conectar_BD();
void desconectar_BD(MYSQL *conexao);

#endif
