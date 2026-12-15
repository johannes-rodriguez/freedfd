#ifndef FREEDFD_CORE_RUNTIME_ARREGLOS_H
#define FREEDFD_CORE_RUNTIME_ARREGLOS_H

#include "token.h"

namespace dfd {
class ExecutionContext;
} // namespace dfd

void AccesoArreglo(dfd::TokenList& Pila, int Dim, dfd::ExecutionContext& ctx);

#endif // FREEDFD_CORE_RUNTIME_ARREGLOS_H
