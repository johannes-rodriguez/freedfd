#ifndef FREEDFD_CORE_RUNTIME_ENTORNO_EJECUCION_H
#define FREEDFD_CORE_RUNTIME_ENTORNO_EJECUCION_H

#include "tabla-simbolos.h"
#include "token.h"

#include <memory>
#include <optional>
#include <vector>

namespace dfd {
class ExecutionContext;
} // namespace dfd

class PilaDeTablas {
    std::vector<std::unique_ptr<Tabla>> Tablas;

  public:
    PilaDeTablas() = default;
    ~PilaDeTablas() = default;

    PilaDeTablas(const PilaDeTablas&) = delete;
    PilaDeTablas& operator=(const PilaDeTablas&) = delete;

    void Apilar(std::unique_ptr<Tabla> UnaTabla) {
        if (UnaTabla) {
            Tablas.push_back(std::move(UnaTabla));
        }
    }

    void Desapilar() {
        if (!Tablas.empty()) {
            Tablas.pop_back();
        }
    }

    Variable* Crear(const char* Id, const Token& UnToken, Variable* Vengo,
                    const unsigned int* Indices, int Dim, dfd::ExecutionContext& ctx) {
        return Tablas.empty() ? nullptr
                              : Tablas.back()->Crear(Id, UnToken, Vengo, Indices, Dim, ctx);
    }

    Variable* Crear(const char* Id, Variable* Vengo, bool FP, dfd::ExecutionContext& ctx) {
        return Tablas.empty() ? nullptr : Tablas.back()->Crear(Id, Vengo, FP, ctx);
    }

    Variable* Buscar(const char* Id, dfd::ExecutionContext& ctx) const;

    void AsignarValor(const char* Id, const Token& UnToken, const unsigned int* Indices, int Dim,
                      dfd::ExecutionContext& ctx) {
        if (!Tablas.empty()) {
            Tablas.back()->AsignarValor(Id, UnToken, Indices, Dim, ctx);
        }
    }

    Tabla* GetTope() const { return Tablas.empty() ? nullptr : Tablas.back().get(); }
    bool EstaVacia() const { return Tablas.empty(); }

    std::optional<Token> Leer(const char* Id, const unsigned int* Indices, int Dim,
                              dfd::ExecutionContext& ctx) const;
    void ActualizarVariables(Variable* Muestra);
    void Vacear();
};

/* Busca el valor de una variable en el entorno de ejecución actual. */
std::optional<Token> EntornoEjecucion_BuscaSimbolo(const char* symbol, dfd::ExecutionContext& ctx);

/* Busca el valor de una variable en el entorno de ejecución actual.
 * Si el token que llega es una constante, retorna una copia del mismo token. */
std::optional<Token> EntornoEjecucion_BuscaSimbolo(const Token& symbol, dfd::ExecutionContext& ctx);

#endif // FREEDFD_CORE_RUNTIME_ENTORNO_EJECUCION_H
