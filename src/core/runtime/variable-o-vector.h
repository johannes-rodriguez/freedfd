#ifndef FREEDFD_CORE_RUNTIME_VARIABLE_O_VECTOR_H
#define FREEDFD_CORE_RUNTIME_VARIABLE_O_VECTOR_H

#include "dfd.h"
#include "lista-expresiones.h"

#include <string>
#include <vector>

namespace dfd {
class ExecutionContext;
} // namespace dfd

class VariableVector {
    std::string Identificador;
    ListaExpresiones Lista;
    std::vector<unsigned int> VectorIndices;

    void AlmacenaVectorInternal(std::string& Cadena, dfd::ExecutionContext& ctx);

  public:
    VariableVector() { ContadorVariableVector++; }
    VariableVector(const VariableVector& other)
        : Identificador(other.Identificador), Lista(other.Lista),
          VectorIndices(other.VectorIndices) {
        ContadorVariableVector++;
    }
    VariableVector(VariableVector&& other) noexcept
        : Identificador(std::move(other.Identificador)), Lista(std::move(other.Lista)),
          VectorIndices(std::move(other.VectorIndices)) {
        ContadorVariableVector++;
    }
    VariableVector& operator=(const VariableVector&) = default;
    VariableVector& operator=(VariableVector&&) noexcept = default;
    ~VariableVector() {
        ContadorVariableVector--;
        Vacear();
    }

    const char* GetIdentificador() const {
        return Identificador.empty() ? nullptr : Identificador.c_str();
    }

    const unsigned int* GetVectorIndices() const {
        return VectorIndices.empty() ? nullptr : VectorIndices.data();
    }

    ListaExpresiones& GetLista() { return Lista; }
    const ListaExpresiones& GetLista() const { return Lista; }

    void EvaluaIndices(dfd::ExecutionContext& ctx);
    void Vacear();
    void AlmacenaVector(const char* orig, dfd::ExecutionContext& ctx);
};

#endif // FREEDFD_CORE_RUNTIME_VARIABLE_O_VECTOR_H
