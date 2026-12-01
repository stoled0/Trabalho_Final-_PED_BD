
#ifndef CONSULTAS_H
#define CONSULTAS_H

#include "Animal.h"

/* Consultas ao banco de dados */
void consulta_Animais_por_Abrigo();
void consulta_Historico_Adocoes();
void consulta_Historico_Interesses();

/* Registro de interacoes */
void registrar_Interesse(lista_Animais *lista);
void realizar_Adocao(lista_Animais *lista);

#endif
