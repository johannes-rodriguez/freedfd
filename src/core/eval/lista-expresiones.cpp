#include "lista-expresiones.h"

#include "compat.h"
#include "dfd.h"
#include "errores.h"
#include "token.h"
#include "tokeniza.h"

#include <cstddef>
#include <cstring>

void ListaExpresiones::OE_SubPrograma_RevisarParametros() {
    for (Nodo* p1 = Inicio; p1; p1 = p1->Sig) {
        Token* Aux = p1->Expresion;
        if ((Aux->GetTipoAlmacenamiento() != VARIABLE) || (Aux->GetSig() != nullptr)) {
            Buzon.Error(PARAMETRO_ILEGAL);
            return;
        }
    }

    for (Nodo* p1 = Inicio; p1; p1 = p1->Sig) {
        Token* q1 = p1->Expresion;
        for (Nodo* p2 = p1->Sig; p2; p2 = p2->Sig) {
            Token* q2 = p2->Expresion;
            if (dfd::compat::str_icmp(q1->GetDatoStr(), q2->GetDatoStr()) == 0) {
                Buzon.SetIdentificadorAsociado(q2->GetDatoStr());
                Buzon.Error(PARAMETRO_REPETIDO);
                return;
            }
        }
    }
}

void ListaExpresiones::Insertar(Token* t) {
    Nodo* Nuevo = new Nodo;
    Nuevo->Expresion = t;
    Nuevo->Sig = nullptr;

    if (!Inicio) {
        Inicio = Nuevo;
    } else {
        Ultimo->Sig = Nuevo;
    }
    Ultimo = Nuevo;
    Iterador = Inicio;
    ++NItems;
}

void ListaExpresiones::Vacear() {
    while (Inicio) {
        Nodo* Temp = Inicio;
        Inicio = Inicio->Sig;
        LiberarListaToken(Temp->Expresion);
        delete Temp;
    }
    NItems = 0;
    Inicio = nullptr;
    Iterador = nullptr;
    Ultimo = nullptr;
}

void ListaExpresiones::GetListaExpresiones(char* Str) {
    if (!Str) {
        Buzon.Error(ILEGAL_COMA_O_CADENA_VACIA);
        return;
    }

    int Parent = 0;
    std::size_t IniChar = 0;
    const std::size_t Largo = std::strlen(Str);
    int EsCadena = 0;

    for (std::size_t ActualChar = 0; ActualChar <= Largo; ++ActualChar) {
        char& Casilla = Str[ActualChar];
        if (Casilla == '(' && !EsCadena) {
            ++Parent;
        } else if (Casilla == ')' && !EsCadena) {
            --Parent;
        } else if (Casilla == '\'') {
            EsCadena = 1 - EsCadena;
        } else if (Casilla == '\0' || (Casilla == ',' && !Parent && !EsCadena)) {
            const char Temp = Casilla;
            Casilla = '\0';
            Token* t = GetPostfijo(Str + IniChar);
            Casilla = Temp;
            IniChar = ActualChar + 1;

            if (Buzon.GetHuboError()) {
                return;
            }
            if (!t) {
                Buzon.Error(ILEGAL_COMA_O_CADENA_VACIA);
                return;
            }
            Insertar(t);
        }
    }
}
