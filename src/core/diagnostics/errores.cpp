#include "errores.h"

#include "messages.h"

void BuzonDeErrores::Vacear() {
    Mensajes.clear();
    HuboError = false;
    IdentificadorAsociado.clear();
    TieneIdentificador = false;
}

void BuzonDeErrores::IntroducirError(const char* msg, TipoError UnError) {
    std::string info;
    if (TieneIdentificador && !IdentificadorAsociado.empty()) {
        info = IdentificadorAsociado;
        info += ": ";
    }
    if (msg) {
        info += msg;
    }
    Mensajes.push_back(Mensaje{std::move(info), UnError});
    HuboError = true;
}

void BuzonDeErrores::SetIdentificadorAsociado(const char* str) {
    if (str) {
        IdentificadorAsociado = str;
        TieneIdentificador = true;
    } else {
        IdentificadorAsociado.clear();
        TieneIdentificador = false;
    }
}

const char* BuzonDeErrores::GetErrorInfo() {
    if (Mensajes.empty()) {
        IntroducirError(TXT_ERROR_INDEFINIDO " en BuzonDeErrores::GetErrorInfo", ERROR_INDEFINIDO);
    }
    return Mensajes.back().Info.c_str();
}

void BuzonDeErrores::Error(TipoError UnError) {
    switch (UnError) {
    case DESBORDAMIENTO:
        IntroducirError(TXT_DESBORDAMIENTO, DESBORDAMIENTO);
        break;
    case DESBORDAMIENTO_NEGATIVO:
        IntroducirError(TXT_DESBORDAMIENTO_NEGATIVO, DESBORDAMIENTO_NEGATIVO);
        break;
    case LOS_TIPOS_NO_COINCIDEN:
        IntroducirError(TXT_LOS_TIPOS_NO_COINCIDEN, LOS_TIPOS_NO_COINCIDEN);
        break;
    case ID_NO_ES_ARREGLO:
        IntroducirError(TXT_ID_NO_ES_ARREGLO, ID_NO_ES_ARREGLO);
        break;
    case DIMENSION_NO_VALIDA:
        IntroducirError(TXT_DIMENSION_NO_VALIDA, DIMENSION_NO_VALIDA);
        break;
    case CONSTANTE_NUMERICA_ILEGAL:
        IntroducirError(TXT_CONSTANTE_NUMERICA_ILEGAL, CONSTANTE_NUMERICA_ILEGAL);
        break;
    case NOMBRE_VARIABLE_INCORRECTO:
        IntroducirError(TXT_NOMBRE_VARIABLE_INCORRECTO, NOMBRE_VARIABLE_INCORRECTO);
        break;
    case FUNCION_REQUIERE_PARAMETRO:
        IntroducirError(TXT_FUNCION_REQUIERE_PARAMETRO, FUNCION_REQUIERE_PARAMETRO);
        break;
    case FALTA_OPERADOR:
        IntroducirError(TXT_FALTA_OPERADOR, FALTA_OPERADOR);
        break;
    case CADENA_INDETERMINADA:
        IntroducirError(TXT_CADENA_INDETERMINADA, CADENA_INDETERMINADA);
        break;
    case CONSTANTE_LOGICA_ILEGAL:
        IntroducirError(TXT_CONSTANTE_LOGICA_ILEGAL, CONSTANTE_LOGICA_ILEGAL);
        break;
    case OPERADOR_LOGICO_ILEGAL:
        IntroducirError(TXT_OPERADOR_LOGICO_ILEGAL, OPERADOR_LOGICO_ILEGAL);
        break;
    case FALTA_OPERANDO:
        IntroducirError(TXT_FALTA_OPERANDO, FALTA_OPERANDO);
        break;
    case OPERADOR_ILEGAL:
        IntroducirError(TXT_OPERADOR_ILEGAL, OPERADOR_ILEGAL);
        break;
    case CARACTER_ILEGAL:
        IntroducirError(TXT_CARACTER_ILEGAL, CARACTER_ILEGAL);
        break;
    case CERRADO_PARENTESIS_NO_ABIERTO:
        IntroducirError(TXT_CERRADO_PARENTESIS_NO_ABIERTO, CERRADO_PARENTESIS_NO_ABIERTO);
        break;
    case ABIERTO_PARENTESIS_NO_CERRADO:
        IntroducirError(TXT_ABIERTO_PARENTESIS_NO_CERRADO, ABIERTO_PARENTESIS_NO_CERRADO);
        break;
    case LLAMADO_DE_FUNCION_NO_VALIDO:
        IntroducirError(TXT_LLAMADO_DE_FUNCION_NO_VALIDO, LLAMADO_DE_FUNCION_NO_VALIDO);
        break;
    case VARIABLE_NO_INICIALIZADA:
        IntroducirError(TXT_VARIABLE_NO_INICIALIZADA, VARIABLE_NO_INICIALIZADA);
        break;
    case VARIABLE_NO_EXISTE:
        IntroducirError(TXT_VARIABLE_NO_EXISTE, VARIABLE_NO_EXISTE);
        break;
    case DIVISION_POR_CERO:
        IntroducirError(TXT_DIVISION_POR_CERO, DIVISION_POR_CERO);
        break;
    case INDICES:
        IntroducirError(TXT_INDICES, INDICES);
        break;
    case ILEGAL_COMA_O_CADENA_VACIA:
        IntroducirError(TXT_ILEGAL_COMA_O_CADENA_VACIA, ILEGAL_COMA_O_CADENA_VACIA);
        break;
    case SOLO_VARIABLES:
        IntroducirError(TXT_SOLO_VARIABLES, SOLO_VARIABLES);
        break;
    case NO_INDICES:
        IntroducirError(TXT_NO_INDICES, NO_INDICES);
        break;
    case TIPO_DEBE_SER_LOGICO:
        IntroducirError(TXT_TIPO_DEBE_SER_LOGICO, TIPO_DEBE_SER_LOGICO);
        break;
    case VINICIAL_CONTADOR:
        IntroducirError(TXT_VINICIAL_CONTADOR, VINICIAL_CONTADOR);
        break;
    case VFINAL_CONTADOR:
        IntroducirError(TXT_VFINAL_CONTADOR, VFINAL_CONTADOR);
        break;
    case INCREMENTO_CONSTANTE:
        IntroducirError(TXT_INCREMENTO_CONSTANTE, INCREMENTO_CONSTANTE);
        break;
    case CONTADOR_REAL:
        IntroducirError(TXT_CONTADOR_REAL, CONTADOR_REAL);
        break;
    case LIMITE_REAL:
        IntroducirError(TXT_LIMITE_REAL, LIMITE_REAL);
        break;
    case PARAMETRO_ILEGAL:
    case PARAMETRO_NO_VARIABLE:
        IntroducirError(TXT_PARAMETRO_NO_VARIABLE, PARAMETRO_NO_VARIABLE);
        break;
    case ILEGAL_NOMBRE_SUBPROGRAMA:
        IntroducirError(TXT_ILEGAL_NOMBRE_SUBPROGRAMA, ILEGAL_NOMBRE_SUBPROGRAMA);
        break;
    case PARAMETRO_REPETIDO:
        IntroducirError(TXT_PARAMETRO_REPETIDO, PARAMETRO_REPETIDO);
        break;
    case SUBPROGRAMA_NO_EXISTE:
        IntroducirError(TXT_SUBPROGRAMA_NO_EXISTE, SUBPROGRAMA_NO_EXISTE);
        break;
    case SUBPROGRAMA_REPETIDO:
        IntroducirError(TXT_SUBPROGRAMA_REPETIDO, SUBPROGRAMA_REPETIDO);
        break;
    case MUCHOS_ARGUMENTOS:
        IntroducirError(TXT_MUCHOS_ARGUMENTOS, MUCHOS_ARGUMENTOS);
        break;
    case POCOS_ARGUMENTOS:
        IntroducirError(TXT_POCOS_ARGUMENTOS, POCOS_ARGUMENTOS);
        break;
    default:
        IntroducirError(TXT_ERROR_INDEFINIDO, ERROR_INDEFINIDO);
        break;
    }
}
