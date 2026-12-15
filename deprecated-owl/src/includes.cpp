#ifndef __INCLUDES_CPP
#define __INCLUDES_CPP

enum Accion { EDICION = 0, EJECUCION, DEPURACION };

enum TipoDato { REAL, STRING, LOGICO };

enum TipoToken { OPERADOR, OPERANDO };
enum AlcanceOperador { UNITARIO, BINARIO, UNITARIOBINARIO, ARRAY };
enum TipoAlmacenamiento { CONSTANTE, VARIABLE };

enum TipoError {
    LOS_TIPOS_NO_COINCIDEN,
    ID_NO_ES_ARREGLO,
    DIMENSION_NO_VALIDA,
    CONSTANTE_NUMERICA_ILEGAL,
    NOMBRE_VARIABLE_INCORRECTO,
    FUNCION_REQUIERE_PARAMETRO,
    FALTA_OPERADOR,
    CERRADO_PARENTESIS_NO_ABIERTO,
    CADENA_INDETERMINADA,
    CONSTANTE_LOGICA_ILEGAL,
    OPERADOR_LOGICO_ILEGAL,
    FALTA_OPERANDO,
    OPERADOR_ILEGAL,
    CARACTER_ILEGAL,
    ABIERTO_PARENTESIS_NO_CERRADO,
    LLAMADO_DE_FUNCION_NO_VALIDO,
    ERROR_INDEFINIDO,
    DESBORDAMIENTO,
    DESBORDAMIENTO_NEGATIVO,
    VARIABLE_NO_EXISTE,
    VARIABLE_NO_INICIALIZADA,
    DIVISION_POR_CERO,
    INDICES,
    ILEGAL_COMA_O_CADENA_VACIA,
    SOLO_VARIABLES,
    NO_INDICES,
    TIPO_DEBE_SER_LOGICO,
    VINICIAL_CONTADOR,
    VFINAL_CONTADOR,
    INCREMENTO_CONSTANTE,
    CONTADOR_REAL,
    LIMITE_REAL,
    PARAMETRO_ILEGAL,
    PARAMETRO_REPETIDO,
    ILEGAL_NOMBRE_SUBPROGRAMA,
    SUBPROGRAMA_NO_EXISTE,
    SUBPROGRAMA_REPETIDO,
    MUCHOS_ARGUMENTOS,
    POCOS_ARGUMENTOS,
    PARAMETRO_NO_VARIABLE
};

#include "analiza.cpp"
#include "arreglos.cpp"
#include "campos.cpp"
#include "dialogos.cpp"
#include "editor.cpp"
#include "errores.cpp"
#include "errormat.cpp"
#include "funcion.cpp"
#include "imprimir.cpp"
#include "messages.h"
#include "oe.cpp"
#include "operador.cpp"
#include "tokeniza.cpp"

#include <ctype.h>
#include <dir.h>
#include <float.h>
#include <math.h>
#include <new.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#endif
