#ifndef FREEDFD_CORE_EVAL_LISTA_EXPRESIONES_H
#define FREEDFD_CORE_EVAL_LISTA_EXPRESIONES_H

#include "token.h"

#include <cstddef>
#include <utility>
#include <vector>

namespace dfd {
class ExecutionContext;
} // namespace dfd

class ListaExpresiones {
    struct Nodo {
        dfd::TokenList Expresion;

        explicit Nodo(dfd::TokenList expr) : Expresion(std::move(expr)) {
            ContadorNodoListaExpresiones++;
        }
        Nodo(const Nodo& other) : Expresion(other.Expresion) { ContadorNodoListaExpresiones++; }
        Nodo(Nodo&& other) noexcept : Expresion(std::move(other.Expresion)) {
            ContadorNodoListaExpresiones++;
        }
        Nodo& operator=(const Nodo&) = default;
        Nodo& operator=(Nodo&&) noexcept = default;
        ~Nodo() { ContadorNodoListaExpresiones--; }
    };

    std::vector<Nodo> Nodos;
    std::size_t IndiceIteracion = 0;

  public:
    ListaExpresiones() = default;
    ~ListaExpresiones() = default;

    void GetListaExpresiones(const char* Str, dfd::ExecutionContext& ctx);
    int GetNItems() const { return static_cast<int>(Nodos.size()); }
    void Reset() { IndiceIteracion = 0; }
    const dfd::TokenList& Itera() { return Nodos[IndiceIteracion++].Expresion; }
    const dfd::TokenList& GetItem(std::size_t idx) const { return Nodos[idx].Expresion; }
    void Insertar(dfd::TokenList expr);
    void Vacear();
    void OE_SubPrograma_RevisarParametros(dfd::ExecutionContext& ctx) const;
};

#endif // FREEDFD_CORE_EVAL_LISTA_EXPRESIONES_H
