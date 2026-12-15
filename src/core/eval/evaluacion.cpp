#include "evaluacion.h"

#include "arreglos.h"
#include "compat.h"
#include "dfd.h"
#include "entorno-ejecucion.h"
#include "errores.h"
#include "funcion.h"
#include "token.h"

#include <cassert>
#include <cstdlib>
#include <cstring>

Token* EvaluaPostfijo(Token* Expresion) {
    Token* Pila = nullptr;
    Token* Actual = Expresion;

    while (Actual) {
        switch (Actual->GetTipoToken()) {
        case OPERANDO: {
            Token* Nuevo = new Token(*Actual);
            Apila(&Pila, Nuevo);
            break;
        }

        case OPERADOR: {
            const char* Cadena = Actual->GetOperador();
            Buzon.SetIdentificadorAsociado(Cadena);

            switch (Actual->GetAlcanceOperador()) {
            case ARRAY:
            case UNITARIOBINARIO:
                assert(false);
                break;

            case UNITARIO:
                if (!Pila) {
                    Buzon.SetIdentificadorAsociado("2X");
                    Buzon.Error(ERROR_INDEFINIDO);
                    LiberarListaToken(Pila);
                    return nullptr;
                }

                if (*Cadena == '$') {
                    AccesoArreglo(&Pila, std::atoi(Cadena + 1));
                } else if (std::strcmp(Cadena, "+") == 0) {
                    // Más unitario: no altera el valor
                } else if (std::strcmp(Cadena, "-") == 0) {
                    MenosUnitario(&Pila);
                } else if (dfd::compat::str_icmp(Cadena, "SIN") == 0) {
                    Seno(&Pila);
                } else if (dfd::compat::str_icmp(Cadena, "COS") == 0) {
                    Coseno(&Pila);
                } else if (dfd::compat::str_icmp(Cadena, "TAN") == 0) {
                    Tangente(&Pila);
                } else if (dfd::compat::str_icmp(Cadena, "SINH") == 0) {
                    SenoHiperbolico(&Pila);
                } else if (dfd::compat::str_icmp(Cadena, "COSH") == 0) {
                    CosenoHiperbolico(&Pila);
                } else if (dfd::compat::str_icmp(Cadena, "TANH") == 0) {
                    TangenteHiperbolica(&Pila);
                } else if (dfd::compat::str_icmp(Cadena, "ASIN") == 0) {
                    ArcoSeno(&Pila);
                } else if (dfd::compat::str_icmp(Cadena, "ACOS") == 0) {
                    ArcoCoseno(&Pila);
                } else if (dfd::compat::str_icmp(Cadena, "ATAN") == 0) {
                    ArcoTangente(&Pila);
                } else if (dfd::compat::str_icmp(Cadena, "EXP") == 0) {
                    Exp(&Pila);
                } else if (dfd::compat::str_icmp(Cadena, "LOG") == 0) {
                    Log(&Pila);
                } else if (dfd::compat::str_icmp(Cadena, "LN") == 0) {
                    Ln(&Pila);
                } else if (dfd::compat::str_icmp(Cadena, "TRUNC") == 0) {
                    Trunc(&Pila);
                } else if (dfd::compat::str_icmp(Cadena, "ROUND") == 0) {
                    Round(&Pila);
                } else if (dfd::compat::str_icmp(Cadena, "ABS") == 0) {
                    Abs(&Pila);
                } else if (dfd::compat::str_icmp(Cadena, "SQRT") == 0) {
                    Sqrt(&Pila);
                } else if (dfd::compat::str_icmp(Cadena, "NOT") == 0) {
                    Not(&Pila);
                } else if (dfd::compat::str_icmp(Cadena, "RANDOM") == 0) {
                    Random(&Pila);
                } else if (dfd::compat::str_icmp(Cadena, "LEN") == 0) {
                    Len(&Pila);
                } else if (*Cadena == '@') {
                    Substring(&Pila, std::atoi(Cadena + 1));
                } else {
                    Buzon.SetIdentificadorAsociado("3X");
                    Buzon.Error(ERROR_INDEFINIDO);
                    LiberarListaToken(Pila);
                    return nullptr;
                }
                break;

            case BINARIO:
                if (!Pila || !Pila->GetSig()) {
                    Buzon.SetIdentificadorAsociado("1X");
                    Buzon.Error(ERROR_INDEFINIDO);
                    LiberarListaToken(Pila);
                    return nullptr;
                }

                if (std::strcmp(Cadena, "+") == 0) {
                    Sumar(&Pila);
                } else if (std::strcmp(Cadena, "-") == 0) {
                    Restar(&Pila);
                } else if (std::strcmp(Cadena, "*") == 0) {
                    Multiplicar(&Pila);
                } else if (std::strcmp(Cadena, "/") == 0) {
                    Dividir(&Pila);
                } else if (std::strcmp(Cadena, "^") == 0) {
                    Elevar(&Pila);
                } else if (dfd::compat::str_icmp(Cadena, "AND") == 0) {
                    And(&Pila);
                } else if (dfd::compat::str_icmp(Cadena, "OR") == 0) {
                    Or(&Pila);
                } else if (dfd::compat::str_icmp(Cadena, "XOR") == 0) {
                    Xor(&Pila);
                } else if (dfd::compat::str_icmp(Cadena, "NAND") == 0) {
                    Nand(&Pila);
                } else if (dfd::compat::str_icmp(Cadena, "NOR") == 0) {
                    Nor(&Pila);
                } else if (dfd::compat::str_icmp(Cadena, "XNOR") == 0) {
                    Xnor(&Pila);
                } else if (dfd::compat::str_icmp(Cadena, "MOD") == 0) {
                    Modulo(&Pila);
                } else if (std::strcmp(Cadena, "<") == 0) {
                    Menor(&Pila);
                } else if (std::strcmp(Cadena, ">") == 0) {
                    Mayor(&Pila);
                } else if (std::strcmp(Cadena, "=") == 0) {
                    Igual(&Pila);
                } else if (std::strcmp(Cadena, "!=") == 0) {
                    NoIgual(&Pila);
                } else if (std::strcmp(Cadena, "<=") == 0) {
                    MenorIgual(&Pila);
                } else if (std::strcmp(Cadena, ">=") == 0) {
                    MayorIgual(&Pila);
                } else {
                    Buzon.SetIdentificadorAsociado("4X");
                    Buzon.Error(ERROR_INDEFINIDO);
                    LiberarListaToken(Pila);
                    return nullptr;
                }
                break;
            }
            break;
        }
        }

        if (Buzon.GetHuboError()) {
            LiberarListaToken(Pila);
            return nullptr;
        }
        Actual = Actual->GetSig();
    }

    if (!Pila || Pila->GetSig()) {
        Buzon.SetIdentificadorAsociado("5X");
        Buzon.Error(ERROR_INDEFINIDO);
        LiberarListaToken(Pila);
        return nullptr;
    }

    if (Pila->GetTipoAlmacenamiento() == CONSTANTE) {
        return Pila;
    }

    Token* TokenRetorno = EntornoEjecucion_BuscaSimbolo(Pila->GetDatoStr());
    delete Pila;
    return TokenRetorno;
}
