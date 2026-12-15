#include "tokeniza.h"

#include "dfd.h"
#include "errores.h"
#include "execution_context.h"
#include "numeric.h"
#include "operador.h"
#include "token.h"

#include <cctype>
#include <cerrno>
#include <cmath>
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <utility>
#include <vector>

namespace {

bool EstaEn(char Ch, const char* Str) {
    if (Ch == '\0') {
        return false;
    }
    return std::strchr(Str, Ch) != nullptr;
}

inline bool EsLetra(char Caracter) {
    const unsigned char uc = static_cast<unsigned char>(Caracter);
    if ((uc >= 'A' && uc <= 'Z') || (uc >= 'a' && uc <= 'z')) {
        return true;
    }

    // Letras acentuadas / cedilla / eñe en Latin-1 (archivos .dfd originales)
    switch (uc) {
    case 0xC0: // À
    case 0xC1: // Á
    case 0xC2: // Â
    case 0xC3: // Ã (también byte líder UTF-8 para Latin-1 Supplement)
    case 0xC7: // Ç
    case 0xC9: // É
    case 0xCA: // Ê
    case 0xCD: // Í
    case 0xD1: // Ñ
    case 0xD3: // Ó
    case 0xD4: // Ô
    case 0xD5: // Õ
    case 0xDA: // Ú
    case 0xDC: // Ü
    case 0xE0: // à
    case 0xE1: // á
    case 0xE2: // â
    case 0xE3: // ã
    case 0xE7: // ç
    case 0xE9: // é
    case 0xEA: // ê
    case 0xED: // í
    case 0xF1: // ñ
    case 0xF3: // ó
    case 0xF4: // ô
    case 0xF5: // õ
    case 0xFA: // ú
    case 0xFC: // ü
        return true;
    default:
        break;
    }

    return EstaEn(Caracter, "çÇãâêõôÃÂÊÕÔñÑüÜáéíóúÁÉÍÓÚàÀ");
}

inline bool EsDigito(char Caracter) {
    return (Caracter >= '0') && (Caracter <= '9');
}

inline bool EsEspacio(char Caracter) {
    return Caracter == ' ';
}

void SetIdentificadorDesdeOperando(const Token& tok, dfd::ExecutionContext& ctx) {
    if (tok.GetTipoAlmacenamiento() == VARIABLE) {
        ctx.buzon().SetIdentificadorAsociado(tok.GetDatoStr());
        return;
    }

    switch (tok.GetTipoDato()) {
    case REAL: {
        const std::string formatted = dfd::numeric::format_real(tok.GetDatoReal());
        ctx.buzon().SetIdentificadorAsociado(formatted.c_str());
        break;
    }
    case LOGICO:
        ctx.buzon().SetIdentificadorAsociado(tok.GetDatoLogico() ? ".V." : ".F.");
        break;
    case STRING:
        ctx.buzon().SetIdentificadorAsociado(tok.GetDatoStr());
        break;
    default:
        ctx.buzon().SetIdentificadorAsociado("?");
        break;
    }
}

dfd::TokenList GetListaToken(const char* Expresion, dfd::ExecutionContext& ctx) {
    dfd::TokenList lista;
    if (!Expresion) {
        return lista;
    }

    std::size_t p = 0;
    std::size_t q = 0;
    int Caso = 0;

    for (p = 0; Expresion[p] != '\0' && EstaEn(Expresion[p], " "); ++p) {
    }

    while (Expresion[p] != '\0') {
        if (EsDigito(Expresion[p])) {
            Caso = 1;
        } else if (EsLetra(Expresion[p])) {
            Caso = 2;
        } else if (Expresion[p] == '\'') {
            Caso = 3;
        } else if (Expresion[p] == '.') {
            Caso = 4;
        } else if (Expresion[p] == '(') {
            Caso = 5;
        } else if (Expresion[p] == ')') {
            Caso = 6;
        } else if (EstaEn(Expresion[p], "+-")) {
            Caso = 7;
        } else if (EstaEn(Expresion[p], "*/^")) {
            Caso = 8;
        } else if (EstaEn(Expresion[p], "><")) {
            Caso = 9;
        } else if (Expresion[p] == '=') {
            Caso = 10;
        } else if (Expresion[p] == '!') {
            Caso = 11;
        } else if (Expresion[p] == ',') {
            Caso = 12;
        } else {
            Caso = 13;
        }

        q = p;
        ++p;

        switch (Caso) {
        case 1: { // Número
            bool HuboPunto = false;
            for (; Expresion[p] != '\0' && (EsDigito(Expresion[p]) || Expresion[p] == '.'); ++p) {
                if (Expresion[p] == '.') {
                    if (HuboPunto) {
                        break;
                    }
                    HuboPunto = true;
                }
            }

            std::string nuevo(&Expresion[q], p - q);
            if (ctx.buzon().GetHuboError()) {
                return {};
            }

            if (EsLetra(Expresion[p]) || EstaEn(Expresion[p], "._'(")) {
                std::string aux = nuevo + Expresion[p];
                ctx.buzon().SetIdentificadorAsociado(aux.c_str());
                ctx.buzon().Error(CONSTANTE_NUMERICA_ILEGAL);
                return {};
            }

            errno = 0;
            char* endptr = nullptr;
            const dfd::Real valor = std::strtod(nuevo.c_str(), &endptr);

            if (endptr == nuevo.c_str() || *endptr != '\0' || std::isnan(valor)) {
                ctx.buzon().SetIdentificadorAsociado(nuevo.c_str());
                ctx.buzon().Error(CONSTANTE_NUMERICA_ILEGAL);
                return {};
            }
            if (std::isinf(valor) || (errno == ERANGE && std::fabs(valor) >= 1.0)) {
                ctx.buzon().SetIdentificadorAsociado(nuevo.c_str());
                ctx.buzon().Error(DESBORDAMIENTO);
                return {};
            }
            if (errno == ERANGE) {
                ctx.buzon().SetIdentificadorAsociado(nuevo.c_str());
                ctx.buzon().Error(DESBORDAMIENTO_NEGATIVO);
                return {};
            }

            lista.emplace_back(valor, OPERANDO, CONSTANTE);
            if (ctx.buzon().GetHuboError()) {
                return {};
            }

            for (; Expresion[p] != '\0' && EsEspacio(Expresion[p]); ++p) {
            }

            if (EstaEn(Expresion[p], "._'(")) {
                std::string aux = nuevo + Expresion[p];
                ctx.buzon().SetIdentificadorAsociado(aux.c_str());
                ctx.buzon().Error(CONSTANTE_NUMERICA_ILEGAL);
                return {};
            }
            if (EsDigito(Expresion[p])) {
                ctx.buzon().SetIdentificadorAsociado(nuevo.c_str());
                ctx.buzon().Error(FALTA_OPERADOR);
                return {};
            }
            break;
        }

        case 2: { // Letra / Identificador / Operador textual
            for (; Expresion[p] != '\0' &&
                   (EsDigito(Expresion[p]) || EsLetra(Expresion[p]) || Expresion[p] == '_');
                 ++p) {
            }
            std::string nuevo(&Expresion[q], p - q);
            const NodoOperador* Op = operador_buscar(nuevo.c_str());

            for (; Expresion[p] != '\0' && EsEspacio(Expresion[p]); ++p) {
            }

            char CaracterEnP[2] = {Expresion[p], '\0'};
            const NodoOperador* Op2 = operador_buscar(CaracterEnP);
            const bool EsFuncion = operador_funcion_buscar(nuevo.c_str());

            if (EsFuncion && CaracterEnP[0] != '(') {
                ctx.buzon().SetIdentificadorAsociado(nuevo.c_str());
                ctx.buzon().Error(FUNCION_REQUIERE_PARAMETRO);
                return {};
            }

            if (Op && (Expresion[p] == '\0' || Expresion[p] == '_' ||
                       (Op2 && !EstaEn(Expresion[p], "(-+")))) {
                ctx.buzon().SetIdentificadorAsociado(nuevo.c_str());
                ctx.buzon().Error(FUNCION_REQUIERE_PARAMETRO);
                return {};
            }
            if (!Op && (EsDigito(Expresion[p]) || Expresion[p] == '_')) {
                ctx.buzon().SetIdentificadorAsociado(nuevo.c_str());
                ctx.buzon().Error(FALTA_OPERADOR);
                return {};
            }

            if (Op) {
                lista.emplace_back(std::move(nuevo), OPERADOR, CONSTANTE, Op->GetPdp(),
                                   Op->GetPfp(), Op->GetAlcance());
            } else {
                lista.emplace_back(std::move(nuevo), OPERANDO, VARIABLE);
            }

            if (ctx.buzon().GetHuboError()) {
                return {};
            }
            break;
        }

        case 3: { // Comilla simple (cadena)
            for (; Expresion[p] != '\0' && Expresion[p] != '\''; ++p) {
            }
            if (Expresion[p] == '\0') {
                ctx.buzon().SetIdentificadorAsociado(&Expresion[q + 1]);
                ctx.buzon().Error(CADENA_INDETERMINADA);
                return {};
            }
            std::string nuevo(&Expresion[q + 1], p - q - 1);
            if (ctx.buzon().GetHuboError()) {
                return {};
            }
            for (p = p + 1; Expresion[p] != '\0' && EsEspacio(Expresion[p]); ++p) {
            }
            char CaracterEnP[2] = {Expresion[p], '\0'};
            if (EstaEn(Expresion[p], "^/*")) {
                ctx.buzon().SetIdentificadorAsociado(CaracterEnP);
                ctx.buzon().Error(OPERADOR_ILEGAL);
                return {};
            }
            if (EsDigito(Expresion[p]) || EstaEn(Expresion[p], "'.(_")) {
                std::string cadena_error(&Expresion[q], nuevo.size() + 2);
                ctx.buzon().SetIdentificadorAsociado(cadena_error.c_str());
                ctx.buzon().Error(FALTA_OPERADOR);
                return {};
            }
            lista.emplace_back(std::move(nuevo), OPERANDO, CONSTANTE);
            if (ctx.buzon().GetHuboError()) {
                return {};
            }
            break;
        }

        case 4: { // Punto (.V. / .F.)
            const char letra =
                (Expresion[p] != '\0')
                    ? static_cast<char>(std::toupper(static_cast<unsigned char>(Expresion[p])))
                    : '\0';
            if (!EstaEn(letra, "VF") || Expresion[p + 1] != '.') {
                ctx.buzon().SetIdentificadorAsociado(".");
                ctx.buzon().Error(CONSTANTE_LOGICA_ILEGAL);
                return {};
            }
            const bool ValorLogico = (letra == 'V');
            for (p = p + 2; Expresion[p] != '\0' && EsEspacio(Expresion[p]); ++p) {
            }
            if (EsDigito(Expresion[p]) || EstaEn(Expresion[p], "_.'(")) {
                ctx.buzon().SetIdentificadorAsociado(ValorLogico ? ".V." : ".F.");
                ctx.buzon().Error(FALTA_OPERADOR);
                return {};
            }
            char CaracterEnP[2] = {Expresion[p], '\0'};
            const NodoOperador* Op = operador_buscar(CaracterEnP);
            if (Op && !EstaEn(Expresion[p], "=!,)")) {
                ctx.buzon().SetIdentificadorAsociado(CaracterEnP);
                ctx.buzon().Error(OPERADOR_LOGICO_ILEGAL);
                return {};
            }
            lista.emplace_back(ValorLogico, OPERANDO, CONSTANTE);
            if (ctx.buzon().GetHuboError()) {
                return {};
            }
            break;
        }

        case 5: { // Paréntesis (
            for (; Expresion[p] != '\0' && EsEspacio(Expresion[p]); ++p) {
            }
            ctx.buzon().SetIdentificadorAsociado("(");
            char CaracterEnP[2] = {Expresion[p], '\0'};
            const NodoOperador* Op = operador_buscar(CaracterEnP);
            if (!Expresion[p] || Expresion[p] == '_' || (Op && !EstaEn(Expresion[p], "+-("))) {
                ctx.buzon().Error(FALTA_OPERANDO);
                return {};
            }
            const NodoOperador* Op2 = operador_buscar("(");
            lista.emplace_back("(", OPERADOR, CONSTANTE, Op2->GetPdp(), Op2->GetPfp(),
                               Op2->GetAlcance());
            break;
        }

        case 6: { // Paréntesis )
            for (; Expresion[p] != '\0' && EsEspacio(Expresion[p]); ++p) {
            }
            ctx.buzon().SetIdentificadorAsociado(")");
            if (EsDigito(Expresion[p]) || EstaEn(Expresion[p], "'.(_")) {
                ctx.buzon().Error(FALTA_OPERADOR);
                return {};
            }
            const NodoOperador* Op = operador_buscar(")");
            lista.emplace_back(")", OPERADOR, CONSTANTE, Op->GetPdp(), Op->GetPfp(),
                               Op->GetAlcance());
            break;
        }

        case 7: { // Operadores +-
            char OpUnitario[2] = {Expresion[p - 1], '\0'};
            for (; Expresion[p] != '\0' && EsEspacio(Expresion[p]); ++p) {
            }
            char CaracterEnP[2] = {Expresion[p], '\0'};
            const NodoOperador* Op = operador_buscar(CaracterEnP);
            const NodoOperador* Op2 = operador_buscar(OpUnitario);
            if (EstaEn(Expresion[p], "._)") || !Expresion[p] ||
                (Op && !EstaEn(Expresion[p], "(+-"))) {
                ctx.buzon().SetIdentificadorAsociado(OpUnitario);
                ctx.buzon().Error(FALTA_OPERANDO);
                return {};
            }
            lista.emplace_back(OpUnitario, OPERADOR, CONSTANTE, Op2->GetPdp(), Op2->GetPfp(),
                               Op2->GetAlcance());
            break;
        }

        case 8: { // Operadores */^
            char OpBinario[2] = {Expresion[p - 1], '\0'};
            for (; Expresion[p] != '\0' && EsEspacio(Expresion[p]); ++p) {
            }
            char CaracterEnP[2] = {Expresion[p], '\0'};
            const NodoOperador* Op = operador_buscar(CaracterEnP);
            const NodoOperador* Op2 = operador_buscar(OpBinario);
            if (EstaEn(Expresion[p], ".'_")) {
                ctx.buzon().SetIdentificadorAsociado(OpBinario);
                ctx.buzon().Error(OPERADOR_ILEGAL);
                return {};
            }
            if (!Expresion[p] || (Op && !EstaEn(Expresion[p], "(+-"))) {
                ctx.buzon().SetIdentificadorAsociado(OpBinario);
                ctx.buzon().Error(FALTA_OPERANDO);
                return {};
            }
            lista.emplace_back(OpBinario, OPERADOR, CONSTANTE, Op2->GetPdp(), Op2->GetPfp(),
                               Op2->GetAlcance());
            break;
        }

        case 9: { // Operadores relacionales < > <= >=
            char OpBinario[3] = {Expresion[p - 1], '\0', '\0'};
            if (Expresion[p] == '=') {
                OpBinario[1] = Expresion[p];
                OpBinario[2] = '\0';
                ++p;
            }
            for (; Expresion[p] != '\0' && EsEspacio(Expresion[p]); ++p) {
            }
            char CaracterEnP[2] = {Expresion[p], '\0'};
            const NodoOperador* Op = operador_buscar(CaracterEnP);
            const NodoOperador* Op2 = operador_buscar(OpBinario);
            if ((Op && !EstaEn(Expresion[p], "+-(")) || Expresion[p] == '_' || !Expresion[p]) {
                ctx.buzon().SetIdentificadorAsociado(OpBinario);
                ctx.buzon().Error(FALTA_OPERANDO);
                return {};
            }
            lista.emplace_back(OpBinario, OPERADOR, CONSTANTE, Op2->GetPdp(), Op2->GetPfp(),
                               Op2->GetAlcance());
            break;
        }

        case 10: { // Operador =
            char OpBinario[2] = {Expresion[p - 1], '\0'};
            for (; Expresion[p] != '\0' && EsEspacio(Expresion[p]); ++p) {
            }
            char CaracterEnP[2] = {Expresion[p], '\0'};
            const NodoOperador* Op = operador_buscar(CaracterEnP);
            const NodoOperador* Op2 = operador_buscar(OpBinario);
            if ((Op && !EstaEn(Expresion[p], "+-(")) || Expresion[p] == '_' || !Expresion[p]) {
                ctx.buzon().SetIdentificadorAsociado(OpBinario);
                ctx.buzon().Error(FALTA_OPERANDO);
                return {};
            }
            lista.emplace_back(OpBinario, OPERADOR, CONSTANTE, Op2->GetPdp(), Op2->GetPfp(),
                               Op2->GetAlcance());
            break;
        }

        case 11: { // Operador !=
            char OpBinario[3] = {Expresion[p - 1], Expresion[p], '\0'};
            if (Expresion[p] != '=') {
                ctx.buzon().SetIdentificadorAsociado(OpBinario);
                ctx.buzon().Error(OPERADOR_ILEGAL);
                return {};
            }
            for (p = p + 1; Expresion[p] != '\0' && EsEspacio(Expresion[p]); ++p) {
            }
            char CaracterEnP[2] = {Expresion[p], '\0'};
            const NodoOperador* Op = operador_buscar(CaracterEnP);
            const NodoOperador* Op2 = operador_buscar(OpBinario);
            if (!Expresion[p] || (Expresion[p] == '_') || (Op && !EstaEn(Expresion[p], "(+-"))) {
                ctx.buzon().SetIdentificadorAsociado(OpBinario);
                ctx.buzon().Error(FALTA_OPERANDO);
                return {};
            }
            lista.emplace_back(OpBinario, OPERADOR, CONSTANTE, Op2->GetPdp(), Op2->GetPfp(),
                               Op2->GetAlcance());
            break;
        }

        case 12: { // Operador ,
            char OpComa[2] = {Expresion[p - 1], '\0'};
            for (; Expresion[p] != '\0' && EsEspacio(Expresion[p]); ++p) {
            }
            char CaracterEnP[2] = {Expresion[p], '\0'};
            const NodoOperador* Op = operador_buscar(CaracterEnP);
            if (!Expresion[p] || (Expresion[p] == '_') || (Op && !EstaEn(Expresion[p], "(+-"))) {
                ctx.buzon().SetIdentificadorAsociado(OpComa);
                ctx.buzon().Error(FALTA_OPERANDO);
                return {};
            }
            lista.emplace_back(OpComa, OPERADOR, CONSTANTE, 0, 0, BINARIO);
            break;
        }

        default: {
            char Extranyo[2] = {Expresion[p - 1], '\0'};
            ctx.buzon().SetIdentificadorAsociado(Extranyo);
            ctx.buzon().Error(CARACTER_ILEGAL);
            return {};
        }
        }
    }

    return lista;
}

void PreprocesarExpresion(dfd::TokenList& Expresion, dfd::ExecutionContext& ctx) {
    Token Ficticio(",", OPERADOR, CONSTANTE);
    const Token* Anterior = &Ficticio;
    int BalanzaParentesis = 0;
    bool PrimeraVez = true;

    for (auto& Actual : Expresion) {
        if (Actual.GetTipoToken() == OPERADOR) {
            const char* Operador = Actual.GetOperador();
            if (std::strcmp(Operador, "(") == 0) {
                ++BalanzaParentesis;
            } else if (std::strcmp(Operador, ")") == 0) {
                --BalanzaParentesis;
            }

            if (BalanzaParentesis < 0) {
                ctx.buzon().SetIdentificadorAsociado(")");
                ctx.buzon().Error(CERRADO_PARENTESIS_NO_ABIERTO);
                return;
            }

            if (Anterior->GetTipoToken() == OPERADOR) {
                if ((std::strcmp(Operador, "+") == 0 || std::strcmp(Operador, "-") == 0) &&
                    std::strcmp(Anterior->GetOperador(), ")") != 0) {
                    Actual.SetAlcanceOperador(UNITARIO);
                    Actual.SetPdp(80);
                    Actual.SetPfp(81);
                }
                if (Actual.GetAlcanceOperador() == BINARIO &&
                    std::strcmp(Actual.GetOperador(), "(") != 0 &&
                    std::strcmp(Anterior->GetOperador(), ")") != 0) {
                    ctx.buzon().SetIdentificadorAsociado(
                        (PrimeraVez ? &Actual : Anterior)->GetOperador());
                    ctx.buzon().Error(FALTA_OPERANDO);
                    return;
                }
                if (Anterior->GetAlcanceOperador() == BINARIO &&
                    std::strcmp(Anterior->GetOperador(), ")") != 0) {
                    if (Actual.GetAlcanceOperador() == BINARIO &&
                        std::strcmp(Actual.GetOperador(), "(") != 0) {
                        ctx.buzon().SetIdentificadorAsociado(PrimeraVez ? Actual.GetOperador()
                                                                        : Anterior->GetOperador());
                        ctx.buzon().Error(FALTA_OPERANDO);
                        return;
                    }
                }
                if (std::strcmp(Anterior->GetOperador(), ")") == 0 &&
                    Actual.GetAlcanceOperador() == UNITARIO) {
                    ctx.buzon().SetIdentificadorAsociado(Actual.GetOperador());
                    ctx.buzon().Error(FALTA_OPERADOR);
                    return;
                }
            } else {
                if (Actual.GetAlcanceOperador() == UNITARIO &&
                    Anterior->GetTipoToken() == OPERANDO) {
                    SetIdentificadorDesdeOperando(*Anterior, ctx);
                    ctx.buzon().Error(FALTA_OPERADOR);
                    return;
                }
            }
        } else { // Actual == OPERANDO
            if (Anterior->GetTipoToken() == OPERANDO) {
                SetIdentificadorDesdeOperando(*Anterior, ctx);
                ctx.buzon().Error(FALTA_OPERADOR);
                return;
            } else if (std::strcmp(Anterior->GetOperador(), ")") == 0) {
                ctx.buzon().SetIdentificadorAsociado(")");
                ctx.buzon().Error(FALTA_OPERADOR);
                return;
            }
        }

        Anterior = &Actual;
        PrimeraVez = true;
    }

    if (BalanzaParentesis != 0) {
        ctx.buzon().SetIdentificadorAsociado("(");
        ctx.buzon().Error(ABIERTO_PARENTESIS_NO_CERRADO);
        return;
    }

    // Insertar operadores implícitos de acceso a arreglo ($dim) y función (@nargs)
    dfd::TokenList enriquecida;
    enriquecida.reserve(Expresion.size() + 4);
    for (std::size_t i = 0; i < Expresion.size(); ++i) {
        enriquecida.push_back(Expresion[i]);
        if (Expresion[i].GetTipoToken() == OPERANDO && (i + 1) < Expresion.size() &&
            Expresion[i + 1].GetTipoToken() == OPERADOR &&
            std::strcmp(Expresion[i + 1].GetOperador(), "(") == 0) {
            std::size_t j = i + 1;
            int balanza = 0;
            int dimension = 1;
            do {
                if (Expresion[j].GetTipoToken() == OPERADOR) {
                    const char* op = Expresion[j].GetOperador();
                    if (std::strcmp(op, "(") == 0) {
                        ++balanza;
                    } else if (std::strcmp(op, ")") == 0) {
                        --balanza;
                    } else if (balanza == 1 && std::strcmp(op, ",") == 0) {
                        ++dimension;
                    }
                }
                ++j;
            } while (balanza != 0 && j < Expresion.size());

            char buffer[16] = {'$', '\0'};
            if (operador_funcion_buscar(Expresion[i].GetOperador())) {
                buffer[0] = '@';
            }
            std::snprintf(buffer + 1, sizeof(buffer) - 1, "%d", dimension);
            enriquecida.emplace_back(buffer, OPERADOR, CONSTANTE, 0, 0, UNITARIO);
        }
    }
    Expresion = std::move(enriquecida);

    // Verificación del uso correcto de la coma (,)
    std::vector<bool> pila_parentesis;
    pila_parentesis.push_back(false);
    for (std::size_t i = 0; i < Expresion.size(); ++i) {
        if (Expresion[i].GetTipoToken() == OPERADOR) {
            const char c = *Expresion[i].GetOperador();
            if (c == '(') {
                pila_parentesis.push_back(false);
            } else if (c == ')') {
                if (pila_parentesis.size() > 1) {
                    pila_parentesis.pop_back();
                }
            } else if (c == '$' || c == '@') {
                pila_parentesis.push_back(true);
                ++i; // Salta el '(' inmediatamente posterior
            } else if (c == ',') {
                if (!pila_parentesis.back()) {
                    ctx.buzon().SetIdentificadorAsociado(",");
                    ctx.buzon().Error(ILEGAL_COMA_O_CADENA_VACIA);
                    return;
                }
            }
        }
    }
}

dfd::TokenList InfijoAPostfijo(dfd::TokenList& Infijo) {
    dfd::TokenList pila;
    dfd::TokenList postfijo;
    postfijo.reserve(Infijo.size());

    for (auto& actual : Infijo) {
        switch (actual.GetTipoToken()) {
        case OPERADOR: {
            const char* op = actual.GetOperador();
            if (std::strcmp(op, ")") == 0) {
                while (!pila.empty() && !(pila.back().GetTipoToken() == OPERADOR &&
                                          std::strcmp(pila.back().GetOperador(), "(") == 0)) {
                    postfijo.push_back(std::move(pila.back()));
                    pila.pop_back();
                }
                if (!pila.empty()) {
                    pila.pop_back(); // Descarta '('
                }
                if (!pila.empty() && pila.back().GetTipoToken() == OPERADOR &&
                    (*pila.back().GetOperador() == '$' || *pila.back().GetOperador() == '@')) {
                    postfijo.push_back(std::move(pila.back()));
                    pila.pop_back();
                }
            } else if (std::strcmp(op, ",") == 0) {
                while (!pila.empty() && !(pila.back().GetTipoToken() == OPERADOR &&
                                          std::strcmp(pila.back().GetOperador(), "(") == 0)) {
                    postfijo.push_back(std::move(pila.back()));
                    pila.pop_back();
                }
            } else if (*op == '$' || *op == '@') {
                pila.push_back(std::move(actual));
            } else {
                while (!pila.empty() && pila.back().GetPdp() >= actual.GetPfp()) {
                    postfijo.push_back(std::move(pila.back()));
                    pila.pop_back();
                }
                pila.push_back(std::move(actual));
            }
            break;
        }

        case OPERANDO:
            postfijo.push_back(std::move(actual));
            break;
        }
    }

    while (!pila.empty()) {
        postfijo.push_back(std::move(pila.back()));
        pila.pop_back();
    }

    return postfijo;
}

} // namespace

dfd::TokenList GetPostfijo(const char* Expresion, dfd::ExecutionContext& ctx) {
    dfd::TokenList infijo = GetListaToken(Expresion, ctx);
    if (ctx.buzon().GetHuboError() || infijo.empty()) {
        return {};
    }

    PreprocesarExpresion(infijo, ctx);
    if (ctx.buzon().GetHuboError()) {
        return {};
    }

    return InfijoAPostfijo(infijo);
}
