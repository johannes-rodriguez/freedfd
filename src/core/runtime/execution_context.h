#ifndef FREEDFD_CORE_RUNTIME_EXECUTION_CONTEXT_H
#define FREEDFD_CORE_RUNTIME_EXECUTION_CONTEXT_H

#include "dfd.h"
#include "entorno-ejecucion.h"
#include "errores.h"

namespace dfd {

class ExecutionContext {
    EstadoPrograma Estado_;
    PilaDeTablas Pila_;
    BuzonDeErrores Buzon_;

  public:
    ExecutionContext() = default;
    ~ExecutionContext() = default;

    ExecutionContext(const ExecutionContext&) = delete;
    ExecutionContext& operator=(const ExecutionContext&) = delete;

    EstadoPrograma& estado() { return Estado_; }
    const EstadoPrograma& estado() const { return Estado_; }

    PilaDeTablas& pila() { return Pila_; }
    const PilaDeTablas& pila() const { return Pila_; }

    BuzonDeErrores& buzon() { return Buzon_; }
    const BuzonDeErrores& buzon() const { return Buzon_; }

    void reset() {
        Pila_.Vacear();
        Buzon_.Vacear();
        Estado_.Modo = EDICION;
    }
};

} // namespace dfd

#endif // FREEDFD_CORE_RUNTIME_EXECUTION_CONTEXT_H
