#include "evaluacion.h"

#include "arreglos.h"
#include "compat.h"
#include "dfd.h"
#include "entorno-ejecucion.h"
#include "errores.h"
#include "execution_context.h"
#include "funcion.h"
#include "token.h"

#include <cassert>
#include <cstdlib>
#include <cstring>

std::optional<Token> EvaluaPostfijo(const dfd::TokenList& Expresion, dfd::ExecutionContext& ctx) {
    dfd::TokenList pila;
    pila.reserve(Expresion.size());

    for (const auto& actual : Expresion) {
        switch (actual.GetTipoToken()) {
        case OPERANDO:
            pila.push_back(actual);
            break;

        case OPERADOR: {
            const char* cadena = actual.GetOperador();
            ctx.buzon().SetIdentificadorAsociado(cadena);

            switch (actual.GetAlcanceOperador()) {
            case ARRAY:
            case UNITARIOBINARIO:
                assert(false);
                break;

            case UNITARIO:
                if (pila.empty()) {
                    ctx.buzon().SetIdentificadorAsociado("2X");
                    ctx.buzon().Error(ERROR_INDEFINIDO);
                    return std::nullopt;
                }

                if (*cadena == '$') {
                    AccesoArreglo(pila, std::atoi(cadena + 1), ctx);
                } else if (std::strcmp(cadena, "+") == 0) {
                    // Más unitario: no altera el valor
                } else if (std::strcmp(cadena, "-") == 0) {
                    MenosUnitario(pila, ctx);
                } else if (dfd::compat::str_icmp(cadena, "SIN") == 0) {
                    Seno(pila, ctx);
                } else if (dfd::compat::str_icmp(cadena, "COS") == 0) {
                    Coseno(pila, ctx);
                } else if (dfd::compat::str_icmp(cadena, "TAN") == 0) {
                    Tangente(pila, ctx);
                } else if (dfd::compat::str_icmp(cadena, "SINH") == 0) {
                    SenoHiperbolico(pila, ctx);
                } else if (dfd::compat::str_icmp(cadena, "COSH") == 0) {
                    CosenoHiperbolico(pila, ctx);
                } else if (dfd::compat::str_icmp(cadena, "TANH") == 0) {
                    TangenteHiperbolica(pila, ctx);
                } else if (dfd::compat::str_icmp(cadena, "ASIN") == 0) {
                    ArcoSeno(pila, ctx);
                } else if (dfd::compat::str_icmp(cadena, "ACOS") == 0) {
                    ArcoCoseno(pila, ctx);
                } else if (dfd::compat::str_icmp(cadena, "ATAN") == 0) {
                    ArcoTangente(pila, ctx);
                } else if (dfd::compat::str_icmp(cadena, "EXP") == 0) {
                    Exp(pila, ctx);
                } else if (dfd::compat::str_icmp(cadena, "LOG") == 0) {
                    Log(pila, ctx);
                } else if (dfd::compat::str_icmp(cadena, "LN") == 0) {
                    Ln(pila, ctx);
                } else if (dfd::compat::str_icmp(cadena, "TRUNC") == 0) {
                    Trunc(pila, ctx);
                } else if (dfd::compat::str_icmp(cadena, "ROUND") == 0) {
                    Round(pila, ctx);
                } else if (dfd::compat::str_icmp(cadena, "ABS") == 0) {
                    Abs(pila, ctx);
                } else if (dfd::compat::str_icmp(cadena, "SQRT") == 0) {
                    Sqrt(pila, ctx);
                } else if (dfd::compat::str_icmp(cadena, "NOT") == 0) {
                    Not(pila, ctx);
                } else if (dfd::compat::str_icmp(cadena, "RANDOM") == 0) {
                    Random(pila, ctx);
                } else if (dfd::compat::str_icmp(cadena, "LEN") == 0) {
                    Len(pila, ctx);
                } else if (*cadena == '@') {
                    Substring(pila, std::atoi(cadena + 1), ctx);
                } else {
                    ctx.buzon().SetIdentificadorAsociado("3X");
                    ctx.buzon().Error(ERROR_INDEFINIDO);
                    return std::nullopt;
                }
                break;

            case BINARIO:
                if (pila.size() < 2) {
                    ctx.buzon().SetIdentificadorAsociado("1X");
                    ctx.buzon().Error(ERROR_INDEFINIDO);
                    return std::nullopt;
                }

                if (std::strcmp(cadena, "+") == 0) {
                    Sumar(pila, ctx);
                } else if (std::strcmp(cadena, "-") == 0) {
                    Restar(pila, ctx);
                } else if (std::strcmp(cadena, "*") == 0) {
                    Multiplicar(pila, ctx);
                } else if (std::strcmp(cadena, "/") == 0) {
                    Dividir(pila, ctx);
                } else if (std::strcmp(cadena, "^") == 0) {
                    Elevar(pila, ctx);
                } else if (dfd::compat::str_icmp(cadena, "AND") == 0) {
                    And(pila, ctx);
                } else if (dfd::compat::str_icmp(cadena, "OR") == 0) {
                    Or(pila, ctx);
                } else if (dfd::compat::str_icmp(cadena, "XOR") == 0) {
                    Xor(pila, ctx);
                } else if (dfd::compat::str_icmp(cadena, "NAND") == 0) {
                    Nand(pila, ctx);
                } else if (dfd::compat::str_icmp(cadena, "NOR") == 0) {
                    Nor(pila, ctx);
                } else if (dfd::compat::str_icmp(cadena, "XNOR") == 0) {
                    Xnor(pila, ctx);
                } else if (dfd::compat::str_icmp(cadena, "MOD") == 0) {
                    Modulo(pila, ctx);
                } else if (std::strcmp(cadena, "<") == 0) {
                    Menor(pila, ctx);
                } else if (std::strcmp(cadena, ">") == 0) {
                    Mayor(pila, ctx);
                } else if (std::strcmp(cadena, "=") == 0) {
                    Igual(pila, ctx);
                } else if (std::strcmp(cadena, "!=") == 0) {
                    NoIgual(pila, ctx);
                } else if (std::strcmp(cadena, "<=") == 0) {
                    MenorIgual(pila, ctx);
                } else if (std::strcmp(cadena, ">=") == 0) {
                    MayorIgual(pila, ctx);
                } else {
                    ctx.buzon().SetIdentificadorAsociado("4X");
                    ctx.buzon().Error(ERROR_INDEFINIDO);
                    return std::nullopt;
                }
                break;
            }
            break;
        }
        }

        if (ctx.buzon().GetHuboError()) {
            return std::nullopt;
        }
    }

    if (pila.size() != 1) {
        ctx.buzon().SetIdentificadorAsociado("5X");
        ctx.buzon().Error(ERROR_INDEFINIDO);
        return std::nullopt;
    }

    if (pila.back().GetTipoAlmacenamiento() == CONSTANTE) {
        return std::move(pila.back());
    }

    return EntornoEjecucion_BuscaSimbolo(pila.back().GetDatoStr(), ctx);
}
