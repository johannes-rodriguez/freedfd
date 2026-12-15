#include "tokeniza.h"

#include "dfd-wrappers.h"
#include "dfd.h"
#include "errores.h"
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

static bool EstaEn(char Ch, const char* Str) {
    if (Ch == '\0') {
        return false;
    }
    return std::strchr(Str, Ch) != nullptr;
}

static inline bool EsLetra(char Caracter) {
    const char upper = static_cast<char>(std::toupper(static_cast<unsigned char>(Caracter)));
    return (upper >= 'A' && upper <= 'Z') || EstaEn(upper, "çÇãâêõôÃÂÊÕÔñÑüáéíóúÁÉÍÓÚàÀ");
}

static inline bool EsDigito(char Caracter) {
    return (Caracter >= '0') && (Caracter <= '9');
}

static inline bool EsEspacio(char Caracter) {
    return Caracter == ' ';
}

static void Insertar(Token** Inicio, Token** Ultimo, bool ValorLogico, TipoToken UnTipoToken,
                     TipoAlmacenamiento UnTipoA) {
    Token* Nuevo = new Token(ValorLogico, UnTipoToken, UnTipoA);
    Nuevo->SetSig(nullptr);

    if (*Inicio == nullptr) {
        *Inicio = Nuevo;
    } else {
        (*Ultimo)->SetSig(Nuevo);
    }
    *Ultimo = Nuevo;
}

static void Insertar(Token** Inicio, Token** Ultimo, dfd::Real ValorReal, TipoToken UnTipoToken,
                     TipoAlmacenamiento UnTipoA) {
    Token* Nuevo = new Token(ValorReal, UnTipoToken, UnTipoA);
    Nuevo->SetSig(nullptr);

    if (*Inicio == nullptr) {
        *Inicio = Nuevo;
    } else {
        (*Ultimo)->SetSig(Nuevo);
    }
    *Ultimo = Nuevo;
}

static void Insertar(Token** Inicio, Token** Ultimo, const char* ValorStr, TipoToken UnTipoToken,
                     TipoAlmacenamiento UnTipoA, int Pdp = 0, int Pfp = 0,
                     AlcanceOperador UnAlcance = BINARIO) {
    Token* Nuevo = new Token(ValorStr, UnTipoToken, UnTipoA, Pdp, Pfp, UnAlcance);
    Nuevo->SetSig(nullptr);

    if (*Inicio == nullptr) {
        *Inicio = Nuevo;
    } else {
        (*Ultimo)->SetSig(Nuevo);
    }
    *Ultimo = Nuevo;
}

static char* Copiar(const char* Fuente, int n) {
    const std::size_t count = (n > 0) ? static_cast<std::size_t>(n) : 0;
    char* NuevaCadena = new char[count + 1];
    if (count > 0) {
        std::memcpy(NuevaCadena, Fuente, count);
    }
    NuevaCadena[count] = '\0';
    return NuevaCadena;
}

static char* ConcatenarCaracter(const char* base, char ch) {
    const std::size_t len = std::strlen(base);
    char* aux = new char[len + 2];
    std::memcpy(aux, base, len);
    aux[len] = ch;
    aux[len + 1] = '\0';
    return aux;
}

static void SetIdentificadorDesdeOperando(const Token* tok) {
    if (tok->GetTipoAlmacenamiento() == VARIABLE) {
        Buzon.SetIdentificadorAsociado(tok->GetDatoStr());
        return;
    }

    switch (tok->GetTipoDato()) {
    case REAL: {
        const std::string formatted = dfd::numeric::format_real(tok->GetDatoReal());
        Buzon.SetIdentificadorAsociado(formatted.c_str());
        break;
    }
    case LOGICO:
        Buzon.SetIdentificadorAsociado(tok->GetDatoLogico() ? ".V." : ".F.");
        break;
    case STRING:
        Buzon.SetIdentificadorAsociado(tok->GetDatoStr());
        break;
    default:
        Buzon.SetIdentificadorAsociado("?");
        break;
    }
}

Token* GetListaToken(const char* Expresion) {
    if (!Expresion) {
        return nullptr;
    }

    int p = 0;
    int q = 0;
    int Caso = 0;
    Token* Inicio = nullptr;
    Token* Ultimo = nullptr;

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

            char* Nuevo = Copiar(&Expresion[q], p - q);
            if (Buzon.GetHuboError()) {
                delete[] Nuevo;
                LiberarListaToken(Inicio);
                return nullptr;
            }

            if (EsLetra(Expresion[p]) || EstaEn(Expresion[p], "._'(")) {
                char* Aux = ConcatenarCaracter(Nuevo, Expresion[p]);
                Buzon.SetIdentificadorAsociado(Aux);
                Buzon.Error(CONSTANTE_NUMERICA_ILEGAL);
                delete[] Nuevo;
                delete[] Aux;
                LiberarListaToken(Inicio);
                return nullptr;
            }

            errno = 0;
            char* endptr = nullptr;
            const dfd::Real valor = std::strtod(Nuevo, &endptr);

            if (endptr == Nuevo || *endptr != '\0' || std::isnan(valor)) {
                Buzon.SetIdentificadorAsociado(Nuevo);
                Buzon.Error(CONSTANTE_NUMERICA_ILEGAL);
                delete[] Nuevo;
                LiberarListaToken(Inicio);
                return nullptr;
            }
            if (std::isinf(valor) || (errno == ERANGE && std::fabs(valor) >= 1.0)) {
                Buzon.SetIdentificadorAsociado(Nuevo);
                Buzon.Error(DESBORDAMIENTO);
                delete[] Nuevo;
                LiberarListaToken(Inicio);
                return nullptr;
            }
            if (errno == ERANGE) {
                Buzon.SetIdentificadorAsociado(Nuevo);
                Buzon.Error(DESBORDAMIENTO_NEGATIVO);
                delete[] Nuevo;
                LiberarListaToken(Inicio);
                return nullptr;
            }

            Insertar(&Inicio, &Ultimo, valor, OPERANDO, CONSTANTE);
            if (Buzon.GetHuboError()) {
                LiberarListaToken(Inicio);
                delete[] Nuevo;
                return nullptr;
            }

            for (; Expresion[p] != '\0' && EsEspacio(Expresion[p]); ++p) {
            }

            if (EstaEn(Expresion[p], "._'(")) {
                char* Aux = ConcatenarCaracter(Nuevo, Expresion[p]);
                Buzon.SetIdentificadorAsociado(Aux);
                Buzon.Error(CONSTANTE_NUMERICA_ILEGAL);
                delete[] Nuevo;
                delete[] Aux;
                LiberarListaToken(Inicio);
                return nullptr;
            }
            if (EsDigito(Expresion[p])) {
                Buzon.SetIdentificadorAsociado(Nuevo);
                Buzon.Error(FALTA_OPERADOR);
                delete[] Nuevo;
                LiberarListaToken(Inicio);
                return nullptr;
            }
            delete[] Nuevo;
            break;
        }

        case 2: { // Letra / Identificador / Operador textual
            for (; Expresion[p] != '\0' &&
                   (EsDigito(Expresion[p]) || EsLetra(Expresion[p]) || Expresion[p] == '_');
                 ++p) {
            }
            char* Nuevo = Copiar(&Expresion[q], p - q);
            NodoOperador* Op = operador_buscar(Nuevo);

            for (; Expresion[p] != '\0' && EsEspacio(Expresion[p]); ++p) {
            }

            char CaracterEnP[2] = {Expresion[p], '\0'};
            NodoOperador* Op2 = operador_buscar(CaracterEnP);
            const bool EsFuncion = operador_funcion_buscar(Nuevo);

            if (EsFuncion && CaracterEnP[0] != '(') {
                Buzon.SetIdentificadorAsociado(Nuevo);
                Buzon.Error(FUNCION_REQUIERE_PARAMETRO);
                delete[] Nuevo;
                LiberarListaToken(Inicio);
                return nullptr;
            }

            if (Op && (Expresion[p] == '\0' || Expresion[p] == '_' ||
                       (Op2 && !EstaEn(Expresion[p], "(-+")))) {
                Buzon.SetIdentificadorAsociado(Nuevo);
                Buzon.Error(FUNCION_REQUIERE_PARAMETRO);
                delete[] Nuevo;
                LiberarListaToken(Inicio);
                return nullptr;
            }
            if (!Op && (EsDigito(Expresion[p]) || Expresion[p] == '_')) {
                Buzon.SetIdentificadorAsociado(Nuevo);
                Buzon.Error(FALTA_OPERADOR);
                delete[] Nuevo;
                LiberarListaToken(Inicio);
                return nullptr;
            }

            if (Op) {
                Insertar(&Inicio, &Ultimo, Nuevo, OPERADOR, CONSTANTE, Op->GetPdp(), Op->GetPfp(),
                         Op->GetAlcance());
            } else {
                Insertar(&Inicio, &Ultimo, Nuevo, OPERANDO, VARIABLE);
            }

            delete[] Nuevo;
            if (Buzon.GetHuboError()) {
                LiberarListaToken(Inicio);
                return nullptr;
            }
            break;
        }

        case 3: { // Comilla simple (cadena)
            for (; Expresion[p] != '\0' && Expresion[p] != '\''; ++p) {
            }
            if (Expresion[p] == '\0') {
                Buzon.SetIdentificadorAsociado(&Expresion[q + 1]);
                Buzon.Error(CADENA_INDETERMINADA);
                LiberarListaToken(Inicio);
                return nullptr;
            }
            char* Nuevo = Copiar(&Expresion[q + 1], p - q - 1);
            if (Buzon.GetHuboError()) {
                delete[] Nuevo;
                LiberarListaToken(Inicio);
                return nullptr;
            }
            for (p = p + 1; Expresion[p] != '\0' && EsEspacio(Expresion[p]); ++p) {
            }
            char CaracterEnP[2] = {Expresion[p], '\0'};
            if (EstaEn(Expresion[p], "^/*")) {
                Buzon.SetIdentificadorAsociado(CaracterEnP);
                Buzon.Error(OPERADOR_ILEGAL);
                LiberarListaToken(Inicio);
                delete[] Nuevo;
                return nullptr;
            }
            if (EsDigito(Expresion[p]) || EstaEn(Expresion[p], "'.(_")) {
                char* CadenaParaError =
                    Copiar(&Expresion[q], static_cast<int>(std::strlen(Nuevo)) + 2);
                Buzon.SetIdentificadorAsociado(CadenaParaError);
                Buzon.Error(FALTA_OPERADOR);
                delete[] CadenaParaError;
                delete[] Nuevo;
                LiberarListaToken(Inicio);
                return nullptr;
            }
            Insertar(&Inicio, &Ultimo, Nuevo, OPERANDO, CONSTANTE);
            delete[] Nuevo;
            if (Buzon.GetHuboError()) {
                LiberarListaToken(Inicio);
                return nullptr;
            }
            break;
        }

        case 4: { // Punto (.V. / .F.)
            const char letra =
                (Expresion[p] != '\0')
                    ? static_cast<char>(std::toupper(static_cast<unsigned char>(Expresion[p])))
                    : '\0';
            if (!EstaEn(letra, "VF") || Expresion[p + 1] != '.') {
                Buzon.SetIdentificadorAsociado(".");
                Buzon.Error(CONSTANTE_LOGICA_ILEGAL);
                LiberarListaToken(Inicio);
                return nullptr;
            }
            const bool ValorLogico = (letra == 'V');
            for (p = p + 2; Expresion[p] != '\0' && EsEspacio(Expresion[p]); ++p) {
            }
            if (EsDigito(Expresion[p]) || EstaEn(Expresion[p], "_.'(")) {
                Buzon.SetIdentificadorAsociado(ValorLogico ? ".V." : ".F.");
                Buzon.Error(FALTA_OPERADOR);
                LiberarListaToken(Inicio);
                return nullptr;
            }
            char CaracterEnP[2] = {Expresion[p], '\0'};
            NodoOperador* Op = operador_buscar(CaracterEnP);
            if (Op && !EstaEn(Expresion[p], "=!,)")) {
                Buzon.SetIdentificadorAsociado(CaracterEnP);
                Buzon.Error(OPERADOR_LOGICO_ILEGAL);
                LiberarListaToken(Inicio);
                return nullptr;
            }
            Insertar(&Inicio, &Ultimo, ValorLogico, OPERANDO, CONSTANTE);
            if (Buzon.GetHuboError()) {
                LiberarListaToken(Inicio);
                return nullptr;
            }
            break;
        }

        case 5: { // Paréntesis (
            for (; Expresion[p] != '\0' && EsEspacio(Expresion[p]); ++p) {
            }
            Buzon.SetIdentificadorAsociado("(");
            char CaracterEnP[2] = {Expresion[p], '\0'};
            NodoOperador* Op = operador_buscar(CaracterEnP);
            if (!Expresion[p] || Expresion[p] == '_' || (Op && !EstaEn(Expresion[p], "+-("))) {
                Buzon.Error(FALTA_OPERANDO);
                LiberarListaToken(Inicio);
                return nullptr;
            }
            NodoOperador* Op2 = operador_buscar("(");
            Insertar(&Inicio, &Ultimo, "(", OPERADOR, CONSTANTE, Op2->GetPdp(), Op2->GetPfp(),
                     Op2->GetAlcance());
            if (Buzon.GetHuboError()) {
                LiberarListaToken(Inicio);
                return nullptr;
            }
            break;
        }

        case 6: { // Paréntesis )
            for (; Expresion[p] != '\0' && EsEspacio(Expresion[p]); ++p) {
            }
            Buzon.SetIdentificadorAsociado(")");
            if (EsDigito(Expresion[p]) || EstaEn(Expresion[p], "'.(_")) {
                Buzon.Error(FALTA_OPERADOR);
                LiberarListaToken(Inicio);
                return nullptr;
            }
            NodoOperador* Op = operador_buscar(")");
            Insertar(&Inicio, &Ultimo, ")", OPERADOR, CONSTANTE, Op->GetPdp(), Op->GetPfp(),
                     Op->GetAlcance());
            if (Buzon.GetHuboError()) {
                LiberarListaToken(Inicio);
                return nullptr;
            }
            break;
        }

        case 7: { // Operadores +-
            char OpUnitario[2] = {Expresion[p - 1], '\0'};
            for (; Expresion[p] != '\0' && EsEspacio(Expresion[p]); ++p) {
            }
            char CaracterEnP[2] = {Expresion[p], '\0'};
            NodoOperador* Op = operador_buscar(CaracterEnP);
            NodoOperador* Op2 = operador_buscar(OpUnitario);
            if (EstaEn(Expresion[p], "._)") || !Expresion[p] ||
                (Op && !EstaEn(Expresion[p], "(+-"))) {
                Buzon.SetIdentificadorAsociado(OpUnitario);
                Buzon.Error(FALTA_OPERANDO);
                LiberarListaToken(Inicio);
                return nullptr;
            }
            Insertar(&Inicio, &Ultimo, OpUnitario, OPERADOR, CONSTANTE, Op2->GetPdp(),
                     Op2->GetPfp(), Op2->GetAlcance());
            if (Buzon.GetHuboError()) {
                LiberarListaToken(Inicio);
                return nullptr;
            }
            break;
        }

        case 8: { // Operadores */^
            char OpBinario[2] = {Expresion[p - 1], '\0'};
            for (; Expresion[p] != '\0' && EsEspacio(Expresion[p]); ++p) {
            }
            char CaracterEnP[2] = {Expresion[p], '\0'};
            NodoOperador* Op = operador_buscar(CaracterEnP);
            NodoOperador* Op2 = operador_buscar(OpBinario);
            if (EstaEn(Expresion[p], ".'_")) {
                Buzon.SetIdentificadorAsociado(OpBinario);
                Buzon.Error(OPERADOR_ILEGAL);
                LiberarListaToken(Inicio);
                return nullptr;
            }
            if (!Expresion[p] || (Op && !EstaEn(Expresion[p], "(+-"))) {
                Buzon.SetIdentificadorAsociado(OpBinario);
                Buzon.Error(FALTA_OPERANDO);
                LiberarListaToken(Inicio);
                return nullptr;
            }
            Insertar(&Inicio, &Ultimo, OpBinario, OPERADOR, CONSTANTE, Op2->GetPdp(), Op2->GetPfp(),
                     Op2->GetAlcance());
            if (Buzon.GetHuboError()) {
                LiberarListaToken(Inicio);
                return nullptr;
            }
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
            NodoOperador* Op = operador_buscar(CaracterEnP);
            NodoOperador* Op2 = operador_buscar(OpBinario);
            if ((Op && !EstaEn(Expresion[p], "+-(")) || Expresion[p] == '_' || !Expresion[p]) {
                Buzon.SetIdentificadorAsociado(OpBinario);
                Buzon.Error(FALTA_OPERANDO);
                LiberarListaToken(Inicio);
                return nullptr;
            }
            Insertar(&Inicio, &Ultimo, OpBinario, OPERADOR, CONSTANTE, Op2->GetPdp(), Op2->GetPfp(),
                     Op2->GetAlcance());
            if (Buzon.GetHuboError()) {
                LiberarListaToken(Inicio);
                return nullptr;
            }
            break;
        }

        case 10: { // Operador =
            char OpBinario[2] = {Expresion[p - 1], '\0'};
            for (; Expresion[p] != '\0' && EsEspacio(Expresion[p]); ++p) {
            }
            char CaracterEnP[2] = {Expresion[p], '\0'};
            NodoOperador* Op = operador_buscar(CaracterEnP);
            NodoOperador* Op2 = operador_buscar(OpBinario);
            if ((Op && !EstaEn(Expresion[p], "+-(")) || Expresion[p] == '_' || !Expresion[p]) {
                Buzon.SetIdentificadorAsociado(OpBinario);
                Buzon.Error(FALTA_OPERANDO);
                LiberarListaToken(Inicio);
                return nullptr;
            }
            Insertar(&Inicio, &Ultimo, OpBinario, OPERADOR, CONSTANTE, Op2->GetPdp(), Op2->GetPfp(),
                     Op2->GetAlcance());
            if (Buzon.GetHuboError()) {
                LiberarListaToken(Inicio);
                return nullptr;
            }
            break;
        }

        case 11: { // Operador !=
            char OpBinario[3] = {Expresion[p - 1], Expresion[p], '\0'};
            if (Expresion[p] != '=') {
                Buzon.SetIdentificadorAsociado(OpBinario);
                Buzon.Error(OPERADOR_ILEGAL);
                LiberarListaToken(Inicio);
                return nullptr;
            }
            for (p = p + 1; Expresion[p] != '\0' && EsEspacio(Expresion[p]); ++p) {
            }
            char CaracterEnP[2] = {Expresion[p], '\0'};
            NodoOperador* Op = operador_buscar(CaracterEnP);
            NodoOperador* Op2 = operador_buscar(OpBinario);
            if (!Expresion[p] || (Expresion[p] == '_') || (Op && !EstaEn(Expresion[p], "(+-"))) {
                Buzon.SetIdentificadorAsociado(OpBinario);
                Buzon.Error(FALTA_OPERANDO);
                LiberarListaToken(Inicio);
                return nullptr;
            }
            Insertar(&Inicio, &Ultimo, OpBinario, OPERADOR, CONSTANTE, Op2->GetPdp(), Op2->GetPfp(),
                     Op2->GetAlcance());
            if (Buzon.GetHuboError()) {
                LiberarListaToken(Inicio);
                return nullptr;
            }
            break;
        }

        case 12: { // Operador ,
            char OpComa[2] = {Expresion[p - 1], '\0'};
            for (; Expresion[p] != '\0' && EsEspacio(Expresion[p]); ++p) {
            }
            char CaracterEnP[2] = {Expresion[p], '\0'};
            NodoOperador* Op = operador_buscar(CaracterEnP);
            if (!Expresion[p] || (Expresion[p] == '_') || (Op && !EstaEn(Expresion[p], "(+-"))) {
                Buzon.SetIdentificadorAsociado(OpComa);
                Buzon.Error(FALTA_OPERANDO);
                LiberarListaToken(Inicio);
                return nullptr;
            }
            Insertar(&Inicio, &Ultimo, OpComa, OPERADOR, CONSTANTE);
            if (Buzon.GetHuboError()) {
                LiberarListaToken(Inicio);
                return nullptr;
            }
            break;
        }

        default: {
            char Extranyo[2] = {Expresion[p - 1], '\0'};
            Buzon.SetIdentificadorAsociado(Extranyo);
            Buzon.Error(CARACTER_ILEGAL);
            LiberarListaToken(Inicio);
            return nullptr;
        }
        }
    }

    return Inicio;
}

void PreprocesarExpresion(Token* Expresion) {
    Token Ficticio(",", OPERADOR, CONSTANTE);
    Token* Actual = Expresion;
    Token* Anterior = &Ficticio;
    int BalanzaParentesis = 0;
    int NumeroDeParentesisAbiertos = 0;
    bool PrimeraVez = true;

    while (Actual) {
        if (Actual->GetTipoToken() == OPERADOR) {
            char* Operador = Actual->GetOperador();
            if (!std::strcmp(Operador, "(")) {
                ++NumeroDeParentesisAbiertos;
                ++BalanzaParentesis;
            } else if (!std::strcmp(Operador, ")")) {
                --BalanzaParentesis;
            }

            if (BalanzaParentesis < 0) {
                Buzon.SetIdentificadorAsociado(")");
                Buzon.Error(CERRADO_PARENTESIS_NO_ABIERTO);
                return;
            }

            if (Anterior->GetTipoToken() == OPERADOR) {
                if ((!std::strcmp(Operador, "+") || !std::strcmp(Operador, "-")) &&
                    std::strcmp(Anterior->GetOperador(), ")")) {
                    Actual->SetAlcanceOperador(UNITARIO);
                    Actual->SetPdp(80);
                    Actual->SetPfp(81);
                }
                if (Actual->GetAlcanceOperador() == BINARIO &&
                    std::strcmp(Actual->GetOperador(), "(") &&
                    std::strcmp(Anterior->GetOperador(), ")")) {
                    Buzon.SetIdentificadorAsociado((PrimeraVez ? Actual : Anterior)->GetOperador());
                    Buzon.Error(FALTA_OPERANDO);
                    return;
                }
                if (Anterior->GetAlcanceOperador() == BINARIO &&
                    std::strcmp(Anterior->GetOperador(), ")")) {
                    if (Actual->GetAlcanceOperador() == BINARIO &&
                        std::strcmp(Actual->GetOperador(), "(")) {
                        Buzon.SetIdentificadorAsociado(PrimeraVez ? Actual->GetOperador()
                                                                  : Anterior->GetOperador());
                        Buzon.Error(FALTA_OPERANDO);
                        return;
                    }
                }
                if (!std::strcmp(Anterior->GetOperador(), ")") &&
                    Actual->GetAlcanceOperador() == UNITARIO) {
                    Buzon.SetIdentificadorAsociado(Actual->GetOperador());
                    Buzon.Error(FALTA_OPERADOR);
                    return;
                }
            } else {
                if (Actual->GetAlcanceOperador() == UNITARIO &&
                    Anterior->GetTipoToken() == OPERANDO) {
                    SetIdentificadorDesdeOperando(Anterior);
                    Buzon.Error(FALTA_OPERADOR);
                    return;
                }
            }
        } else { // Actual == OPERANDO
            if (Anterior->GetTipoToken() == OPERANDO) {
                SetIdentificadorDesdeOperando(Anterior);
                Buzon.Error(FALTA_OPERADOR);
                return;
            } else if (!std::strcmp(Anterior->GetOperador(), ")")) {
                Buzon.SetIdentificadorAsociado(")");
                Buzon.Error(FALTA_OPERADOR);
                return;
            }
        }

        Anterior = Actual;
        Actual = Actual->GetSig();
        PrimeraVez = true;
    }

    if (BalanzaParentesis) {
        Buzon.SetIdentificadorAsociado("(");
        Buzon.Error(ABIERTO_PARENTESIS_NO_CERRADO);
        return;
    }

    Actual = Expresion;
    while (Actual) {
        if (Actual->GetTipoToken() == OPERANDO && Actual->GetSig()) {
            Token* Siguiente = Actual->GetSig();

            if (!std::strcmp(Siguiente->GetOperador(), "(")) {
                Token* YoRecorro = Siguiente;
                BalanzaParentesis = 0;
                int Dimension = 1;
                do {
                    if (YoRecorro->GetTipoToken() == OPERADOR) {
                        if (!std::strcmp(YoRecorro->GetOperador(), "(")) {
                            ++BalanzaParentesis;
                            YoRecorro = YoRecorro->GetSig();
                            continue;
                        }
                        if (!std::strcmp(YoRecorro->GetOperador(), ")")) {
                            --BalanzaParentesis;
                            YoRecorro = YoRecorro->GetSig();
                            continue;
                        }
                        if (BalanzaParentesis == 1 && !std::strcmp(YoRecorro->GetOperador(), ",")) {
                            ++Dimension;
                        }
                    }
                    YoRecorro = YoRecorro->GetSig();
                } while (BalanzaParentesis);

                char Buffer[16] = {'$', '\0'};
                if (operador_funcion_buscar(Actual->GetOperador())) {
                    Buffer[0] = '@';
                }
                std::snprintf(Buffer + 1, sizeof(Buffer) - 1, "%d", Dimension);
                Token* Nuevo = new Token(Buffer, OPERADOR, CONSTANTE, 0, 0);
                Nuevo->SetSig(Siguiente);
                Actual->SetSig(Nuevo);
                Actual = Siguiente;
            }
        }
        Actual = Actual->GetSig();
    }

    // Verificación del uso correcto de la coma (,)
    int Tope = 0;
    bool* PilaParentesis = new bool[static_cast<std::size_t>(NumeroDeParentesisAbiertos) + 2];
    PilaParentesis[0] = false;
    Actual = Expresion;
    while (Actual) {
        if (Actual->GetTipoToken() == OPERADOR) {
            if (*Actual->GetOperador() == '(') {
                PilaParentesis[++Tope] = false;
            } else if (*Actual->GetOperador() == ')') {
                --Tope;
            } else if (*Actual->GetOperador() == '$' || *Actual->GetOperador() == '@') {
                PilaParentesis[++Tope] = true;
                Actual = Actual->GetSig();
            } else if (*Actual->GetOperador() == ',') {
                if (!PilaParentesis[Tope]) {
                    Buzon.SetIdentificadorAsociado(",");
                    Buzon.Error(ILEGAL_COMA_O_CADENA_VACIA);
                    delete[] PilaParentesis;
                    return;
                }
            }
        }
        Actual = Actual->GetSig();
    }
    delete[] PilaParentesis;
}

static void InsertarDeUltimo(Token* Nuevo, Token** Inicio, Token** Ultimo) {
    if (!(*Ultimo)) {
        *Inicio = Nuevo;
    } else {
        (*Ultimo)->SetSig(Nuevo);
    }
    *Ultimo = Nuevo;
    Nuevo->SetSig(nullptr);
}

Token* InfijoAPostfijo(Token* InicioInfijo) {
    Token* Pila = nullptr;
    Token* InicioPostfijo = nullptr;
    Token* UltimoPostfijo = nullptr;

    while (InicioInfijo) {
        Token* Actual = InicioInfijo;
        InicioInfijo = InicioInfijo->GetSig();

        switch (Actual->GetTipoToken()) {
        case OPERADOR:
            if (!std::strcmp(Actual->GetOperador(), ")")) {
                delete Actual;
                Token* Auxiliar = Desapila(&Pila);
                while (!(!std::strcmp(Auxiliar->GetOperador(), "(") &&
                         (Auxiliar->GetTipoToken() == OPERADOR))) {
                    InsertarDeUltimo(Auxiliar, &InicioPostfijo, &UltimoPostfijo);
                    Auxiliar = Desapila(&Pila);
                }
                delete Auxiliar;
                if (Pila && (*Pila->GetOperador() == '$' || *Pila->GetOperador() == '@') &&
                    (Pila->GetTipoToken() == OPERADOR)) {
                    InsertarDeUltimo(Desapila(&Pila), &InicioPostfijo, &UltimoPostfijo);
                }
            } else if (!std::strcmp(Actual->GetOperador(), ",")) {
                delete Actual;
                while (!(!std::strcmp(Pila->GetOperador(), "(") &&
                         (Pila->GetTipoToken() == OPERADOR))) {
                    InsertarDeUltimo(Desapila(&Pila), &InicioPostfijo, &UltimoPostfijo);
                }
            } else if (*Actual->GetOperador() == '$' || *Actual->GetOperador() == '@') {
                Apila(&Pila, Actual);
            } else {
                bool ContinuarExtrayendo = true;
                while (Pila && ContinuarExtrayendo) {
                    if (Pila->GetPdp() >= Actual->GetPfp()) {
                        InsertarDeUltimo(Desapila(&Pila), &InicioPostfijo, &UltimoPostfijo);
                    } else {
                        ContinuarExtrayendo = false;
                    }
                }
                Apila(&Pila, Actual);
            }
            break;

        case OPERANDO:
            InsertarDeUltimo(Actual, &InicioPostfijo, &UltimoPostfijo);
            break;
        }
    }

    while (Pila) {
        InsertarDeUltimo(Desapila(&Pila), &InicioPostfijo, &UltimoPostfijo);
    }
    return InicioPostfijo;
}

Token* GetPostfijo(const char* Expresion) {
    Token* Retorno = GetListaToken(Expresion);
    if (!Retorno || Buzon.GetHuboError()) {
        return nullptr;
    }

    PreprocesarExpresion(Retorno);
    if (Buzon.GetHuboError()) {
        LiberarListaToken(Retorno);
        return nullptr;
    }

    Retorno = InfijoAPostfijo(Retorno);
    if (Buzon.GetHuboError()) {
        LiberarListaToken(Retorno);
        return nullptr;
    }
    return Retorno;
}
