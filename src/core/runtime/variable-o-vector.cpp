#include "variable-o-vector.h"

#include "dfd-wrappers.h"
#include "dfd.h"
#include "errores.h"
#include "evaluacion.h"
#include "lista-expresiones.h"
#include "numeric.h"
#include "token.h"
#include "tokeniza.h"

#include <cstddef>
#include <cstring>

void VariableVector::Vacear() {
    if (Identificador) {
        delete[] Identificador;
        Identificador = nullptr;
    }
    if (VectorIndices) {
        delete[] VectorIndices;
        VectorIndices = nullptr;
    }
    Lista.Vacear();
}

void VariableVector::EvaluaIndices() {
    ListaExpresiones& L = Lista;
    L.Reset();
    unsigned int* Vec = VectorIndices;
    for (int j = 0; j < L.GetNItems(); ++j) {
        Token* t = EvaluaPostfijo(L.Itera());
        if (Buzon.GetHuboError()) {
            return;
        }
        if (t->GetTipoDato() != REAL) {
            delete t;
            Buzon.Error(INDICES);
            return;
        }
        const dfd::Real v = t->GetDatoReal();
        delete t;

        unsigned int indice = 0;
        if (!dfd::numeric::is_valid_array_index(v, indice)) {
            Buzon.Error(INDICES);
            return;
        }
        Vec[j] = indice;
    }
}

void VariableVector::AlmacenaVectorInternal(char* Cadena) {
    const int Largo = static_cast<int>(std::strlen(Cadena));

    int ActualChar = 0;
    for (; ActualChar < Largo && (Cadena[ActualChar] != '('); ++ActualChar) {
    }
    const char tmp = Cadena[ActualChar];
    Cadena[ActualChar] = '\0';
    Token* t = GetPostfijo(Cadena);
    Cadena[ActualChar] = tmp;

    if (Buzon.GetHuboError()) {
        return;
    }

    if (!t) {
        Buzon.Error(ILEGAL_COMA_O_CADENA_VACIA);
        return;
    }
    if ((t->GetTipoAlmacenamiento() != VARIABLE) || (t->GetSig())) {
        LiberarListaToken(t);
        Buzon.Error(SOLO_VARIABLES);
        return;
    }

    Identificador = dfd_strdup(t->GetDatoStr());
    delete t;

    if (Cadena[ActualChar] == '\0') {
        return;
    }

    int EsCadena = 0;
    int IniChar = ActualChar + 1;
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
            t = GetPostfijo(Cadena + IniChar);
            Casilla = Temp;
            IniChar = ActualChar + 1;
            if (Buzon.GetHuboError()) {
                return;
            }
            if (!t) {
                Buzon.Error(ILEGAL_COMA_O_CADENA_VACIA);
                return;
            }
            Lista.Insertar(t);
        }
    }

    if (Parent) {
        Buzon.Error(ABIERTO_PARENTESIS_NO_CERRADO);
        return;
    }

    const int n = Lista.GetNItems();
    if (!n) {
        Buzon.Error(NO_INDICES);
        return;
    }

    VectorIndices = new unsigned int[static_cast<std::size_t>(n)];
    if (ActualChar >= Largo) {
        return;
    }

    t = GetPostfijo(Cadena + ActualChar);
    if (t) {
        LiberarListaToken(t);
        Buzon.Error(SOLO_VARIABLES);
    }
}

void VariableVector::AlmacenaVector(const char* orig) {
    if (!orig) {
        Buzon.Error(ILEGAL_COMA_O_CADENA_VACIA);
        return;
    }

    char* Cadena = dfd_strdup(orig);
    AlmacenaVectorInternal(Cadena);
    delete[] Cadena;
}
