#include "variable-o-vector.h"

#include "dfd.h"
#include "errores.h"
#include "evaluacion.h"
#include "execution_context.h"
#include "lista-expresiones.h"
#include "numeric.h"
#include "token.h"
#include "tokeniza.h"

#include <cstddef>

void VariableVector::Vacear() {
    Identificador.clear();
    VectorIndices.clear();
    Lista.Vacear();
}

void VariableVector::EvaluaIndices(dfd::ExecutionContext& ctx) {
    Lista.Reset();
    for (int j = 0; j < Lista.GetNItems(); ++j) {
        auto t = EvaluaPostfijo(Lista.Itera(), ctx);
        if (!t || ctx.buzon().GetHuboError()) {
            return;
        }
        if (t->GetTipoDato() != REAL) {
            ctx.buzon().Error(INDICES);
            return;
        }
        const dfd::Real v = t->GetDatoReal();

        unsigned int indice = 0;
        if (!dfd::numeric::is_valid_array_index(v, indice)) {
            ctx.buzon().Error(INDICES);
            return;
        }
        VectorIndices[static_cast<std::size_t>(j)] = indice;
    }
}

void VariableVector::AlmacenaVectorInternal(std::string& Cadena, dfd::ExecutionContext& ctx) {
    const std::size_t Largo = Cadena.size();

    std::size_t ActualChar = 0;
    for (; ActualChar < Largo && (Cadena[ActualChar] != '('); ++ActualChar) {
    }

    const char tmp = (ActualChar < Largo) ? Cadena[ActualChar] : '\0';
    if (ActualChar < Largo) {
        Cadena[ActualChar] = '\0';
    }
    dfd::TokenList t = GetPostfijo(Cadena.c_str(), ctx);
    if (ActualChar < Largo) {
        Cadena[ActualChar] = tmp;
    }

    if (ctx.buzon().GetHuboError()) {
        return;
    }

    if (t.empty()) {
        ctx.buzon().Error(ILEGAL_COMA_O_CADENA_VACIA);
        return;
    }
    if (t.front().GetTipoAlmacenamiento() != VARIABLE || t.size() != 1) {
        ctx.buzon().Error(SOLO_VARIABLES);
        return;
    }

    Identificador = t.front().GetDatoString();

    if (ActualChar >= Largo) {
        return;
    }

    int EsCadena = 0;
    std::size_t IniChar = ActualChar + 1;
    int Parent = 1;
    for (++ActualChar; (ActualChar < Largo) && (Parent > 0); ++ActualChar) {
        char& Casilla = Cadena[ActualChar];
        if (Casilla == '(' && !EsCadena) {
            ++Parent;
        }
        if (Casilla == ')' && !EsCadena) {
            --Parent;
        }
        if (Casilla == '\'') {
            EsCadena = 1 - EsCadena;
        }

        if (!EsCadena && (((Casilla == ',') && (Parent == 1)) || ((Casilla == ')') && (!Parent)))) {
            const char Temp = Casilla;
            Casilla = '\0';
            t = GetPostfijo(Cadena.c_str() + IniChar, ctx);
            Casilla = Temp;
            IniChar = ActualChar + 1;
            if (ctx.buzon().GetHuboError()) {
                return;
            }
            if (t.empty()) {
                ctx.buzon().Error(ILEGAL_COMA_O_CADENA_VACIA);
                return;
            }
            Lista.Insertar(std::move(t));
        }
    }

    if (Parent != 0) {
        ctx.buzon().Error(ABIERTO_PARENTESIS_NO_CERRADO);
        return;
    }

    const int n = Lista.GetNItems();
    if (n == 0) {
        ctx.buzon().Error(NO_INDICES);
        return;
    }

    VectorIndices.assign(static_cast<std::size_t>(n), 0);
    if (ActualChar >= Largo) {
        return;
    }

    t = GetPostfijo(Cadena.c_str() + ActualChar, ctx);
    if (!t.empty()) {
        ctx.buzon().Error(SOLO_VARIABLES);
    }
}

void VariableVector::AlmacenaVector(const char* orig, dfd::ExecutionContext& ctx) {
    Vacear();
    if (!orig) {
        ctx.buzon().Error(ILEGAL_COMA_O_CADENA_VACIA);
        return;
    }

    std::string cadena(orig);
    AlmacenaVectorInternal(cadena, ctx);
}
