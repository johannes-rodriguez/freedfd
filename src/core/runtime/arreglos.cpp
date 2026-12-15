/*
 * Accede al valor de un arreglo cuyo nombre y subíndices se encuentran
 * en la pila recibida como parámetro.
 */

#include "arreglos.h"

#include "entorno-ejecucion.h"
#include "errores.h"
#include "execution_context.h"
#include "numeric.h"
#include "token.h"

#include <cstddef>
#include <vector>

void AccesoArreglo(dfd::TokenList& Pila, int Dim, dfd::ExecutionContext& ctx) {
    if (Dim <= 0) {
        ctx.buzon().Error(INDICES);
        return;
    }

    const std::size_t dim_sz = static_cast<std::size_t>(Dim);
    if (Pila.size() < dim_sz + 1) {
        ctx.buzon().Error(ERROR_INDEFINIDO);
        return;
    }

    std::vector<unsigned int> indices(dim_sz, 0);
    std::vector<Token> token_indices;
    token_indices.reserve(dim_sz);

    // El tope de la pila (back) contiene el último índice; hacia abajo están
    // los índices previos y finalmente el nombre del arreglo en [size - 1 - Dim].
    for (std::size_t i = 0; i < dim_sz; ++i) {
        const Token& item = Pila[Pila.size() - 1 - i];
        auto resuelto = EntornoEjecucion_BuscaSimbolo(item, ctx);
        if (!resuelto || ctx.buzon().GetHuboError()) {
            return;
        }
        token_indices.push_back(std::move(*resuelto));
    }

    const Token& nombre_arreglo = Pila[Pila.size() - 1 - dim_sz];

    for (std::size_t i = 0; i < dim_sz; ++i) {
        if (token_indices[i].GetTipoDato() != REAL) {
            ctx.buzon().SetIdentificadorAsociado(nombre_arreglo.GetDatoStr());
            ctx.buzon().Error(INDICES);
            return;
        }
        unsigned int indice = 0;
        if (!dfd::numeric::is_valid_array_index(token_indices[i].GetDatoReal(), indice)) {
            ctx.buzon().SetIdentificadorAsociado(nombre_arreglo.GetDatoStr());
            ctx.buzon().Error(INDICES);
            return;
        }
        indices[dim_sz - 1 - i] = indice;
    }

    auto token_retorno = ctx.pila().Leer(nombre_arreglo.GetDatoStr(), indices.data(), Dim, ctx);
    if (!token_retorno || ctx.buzon().GetHuboError()) {
        return;
    }

    for (std::size_t i = 0; i < dim_sz + 1; ++i) {
        Pila.pop_back();
    }
    Pila.push_back(std::move(*token_retorno));
}
