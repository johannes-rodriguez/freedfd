#ifndef FREEDFD_CORE_RUNTIME_TABLA_SIMBOLOS_H
#define FREEDFD_CORE_RUNTIME_TABLA_SIMBOLOS_H

#include "variables.h"

#include <memory>
#include <optional>
#include <vector>

class ObjetoEjecucion;

namespace dfd {
class ExecutionContext;
} // namespace dfd

class Tabla {
    ObjetoEjecucion* Retorno = nullptr;
    std::vector<std::unique_ptr<Variable>> Variables;

  public:
    Tabla();
    ~Tabla();

    Tabla(const Tabla&) = delete;
    Tabla& operator=(const Tabla&) = delete;

    Variable* Crear(const char* Id, const Token& UnToken, Variable* Vengo,
                    const unsigned int* Indices, int Dim, dfd::ExecutionContext& ctx);
    Variable* Crear(const char* Id, Variable* Vengo, bool FP, dfd::ExecutionContext& ctx);
    Variable* Buscar(const char* Id) const;
    const std::vector<std::unique_ptr<Variable>>& GetVariables() const { return Variables; }
    std::optional<Token> Leer(const char* Id, const unsigned int* Indices, int Dim,
                              dfd::ExecutionContext& ctx) const;
    void AsignarValor(const char* Id, const Token& UnToken, const unsigned int* Indices, int Dim,
                      dfd::ExecutionContext& ctx);

    void SetRetorno(ObjetoEjecucion* R) { Retorno = R; }
    ObjetoEjecucion* GetRetorno() const { return Retorno; }
};

#endif // FREEDFD_CORE_RUNTIME_TABLA_SIMBOLOS_H
