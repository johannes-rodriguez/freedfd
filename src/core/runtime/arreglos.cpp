/*
 * Accede al valor de un arreglo cuyo nombre y subíndices se encuentran
 * en la pila recibida como parámetro.
 */

#include "arreglos.h"

#include "entorno-ejecucion.h"
#include "errores.h"
#include "numeric.h"
#include "token.h"

#include <cstddef>

void AccesoArreglo(Token** Pila, int Dim) {
    if (Dim <= 0) {
        Buzon.Error(INDICES);
        return;
    }

    const std::size_t dim_sz = static_cast<std::size_t>(Dim);
    unsigned int* Indices = new unsigned int[dim_sz];
    Token** TokenIndice = new Token*[dim_sz];
    Token* YoRecorro = *Pila;

    for (int i = 0; i < Dim; ++i) {
        TokenIndice[i] = EntornoEjecucion_BuscaSimbolo(YoRecorro);
        if (Buzon.GetHuboError()) {
            for (int j = 0; j < i; ++j) {
                BorrarTokenSiEsVariable(TokenIndice[j]);
            }
            delete[] TokenIndice;
            delete[] Indices;
            return;
        }
        YoRecorro = YoRecorro->GetSig();
    }

    bool Error = false;
    for (int i = 0; i < Dim; ++i) {
        if (TokenIndice[i]->GetTipoDato() != REAL) {
            Error = true;
            break;
        }
        unsigned int indice = 0;
        if (!dfd::numeric::is_valid_array_index(TokenIndice[i]->GetDatoReal(), indice)) {
            Error = true;
            break;
        }
        Indices[Dim - 1 - i] = indice;
    }

    if (Error) {
        Buzon.SetIdentificadorAsociado(YoRecorro->GetDatoStr());
        Buzon.Error(INDICES);
        for (int j = 0; j < Dim; ++j) {
            BorrarTokenSiEsVariable(TokenIndice[j]);
        }
        delete[] TokenIndice;
        delete[] Indices;
        return;
    }

    Token* TokenRetorno = PilaDeTablas.Leer(YoRecorro->GetDatoStr(), Indices, Dim);
    for (int i = 0; i < Dim; ++i) {
        BorrarTokenSiEsVariable(TokenIndice[i]);
    }

    delete[] Indices;
    delete[] TokenIndice;

    if (Buzon.GetHuboError()) {
        return;
    }

    for (int i = 0; i < Dim + 1; ++i) {
        delete Desapila(Pila);
    }

    Apila(Pila, TokenRetorno);
}
