#ifndef FREEDFD_UTILS_DFD_H
#define FREEDFD_UTILS_DFD_H

#include <atomic>

// Respeta las definiciones de idioma enviadas desde CMakeLists.txt
// y usa español como idioma por defecto si no se definió ninguno.
#if !defined(__DFD__SPANISH__) && !defined(__DFD__PORTUGUESE__)
#define __DFD__SPANISH__ 1
#endif

#ifndef __DFD__SPANISH__
#define __DFD__SPANISH__ 0
#endif

#ifndef __DFD__PORTUGUESE__
#define __DFD__PORTUGUESE__ 0
#endif

extern const char* program_name;

enum Accion { EDICION = 0, EJECUCION, DEPURACION };

enum TipoDato { REAL, STRING, LOGICO };

enum TipoToken { OPERADOR, OPERANDO };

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

/* Contadores atómicos de depuración para detectar fugas de memoria */
extern std::atomic<int> ContadorCajita;
extern std::atomic<int> ContadorCampoVariable;
extern std::atomic<int> ContadorVariable;
extern std::atomic<int> ContadorToken;
extern std::atomic<int> ContadorTabla;
extern std::atomic<int> ContadorNodoListaExpresiones;
extern std::atomic<int> ContadorVariableVector;

class EstadoPrograma {
  public:
    EstadoPrograma() = default;
    Accion Modo = EDICION;
    bool AngulosEnGrados = true;
};

#endif // FREEDFD_UTILS_DFD_H
