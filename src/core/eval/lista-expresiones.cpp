#include "lista-expresiones.h"

#include "compat.h"
#include "dfd.h"
#include "errores.h"
#include "execution_context.h"
#include "token.h"
#include "tokeniza.h"

#include <cstddef>
#include <string>

void ListaExpresiones::OE_SubPrograma_RevisarParametros(dfd::ExecutionContext& ctx) const {
    for (const auto& nodo : Nodos) {
        if (nodo.Expresion.size() != 1 ||
            nodo.Expresion.front().GetTipoAlmacenamiento() != VARIABLE) {
            ctx.buzon().Error(PARAMETRO_ILEGAL);
            return;
        }
    }

    for (std::size_t i = 0; i < Nodos.size(); ++i) {
        const Token& q1 = Nodos[i].Expresion.front();
        for (std::size_t j = i + 1; j < Nodos.size(); ++j) {
            const Token& q2 = Nodos[j].Expresion.front();
            if (dfd::compat::str_icmp(q1.GetDatoStr(), q2.GetDatoStr()) == 0) {
                ctx.buzon().SetIdentificadorAsociado(q2.GetDatoStr());
                ctx.buzon().Error(PARAMETRO_REPETIDO);
                return;
            }
        }
    }
}

void ListaExpresiones::Insertar(dfd::TokenList expr) {
    Nodos.emplace_back(std::move(expr));
    IndiceIteracion = 0;
}

void ListaExpresiones::Vacear() {
    Nodos.clear();
    IndiceIteracion = 0;
}

void ListaExpresiones::GetListaExpresiones(const char* Str, dfd::ExecutionContext& ctx) {
    if (!Str) {
        ctx.buzon().Error(ILEGAL_COMA_O_CADENA_VACIA);
        return;
    }

    std::string Buffer(Str);
    int Parent = 0;
    std::size_t IniChar = 0;
    const std::size_t Largo = Buffer.size();
    int EsCadena = 0;

    for (std::size_t ActualChar = 0; ActualChar <= Largo; ++ActualChar) {
        char& Casilla = Buffer[ActualChar];
        if (Casilla == '(' && !EsCadena) {
            ++Parent;
        } else if (Casilla == ')' && !EsCadena) {
            --Parent;
        } else if (Casilla == '\'') {
            EsCadena = 1 - EsCadena;
        } else if (Casilla == '\0' || (Casilla == ',' && !Parent && !EsCadena)) {
            const char Temp = Casilla;
            Casilla = '\0';
            dfd::TokenList t = GetPostfijo(Buffer.c_str() + IniChar, ctx);
            Casilla = Temp;
            IniChar = ActualChar + 1;

            if (ctx.buzon().GetHuboError()) {
                return;
            }
            if (t.empty()) {
                ctx.buzon().Error(ILEGAL_COMA_O_CADENA_VACIA);
                return;
            }
            Insertar(std::move(t));
        }
    }
}
