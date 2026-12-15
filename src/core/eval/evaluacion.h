#ifndef FREEDFD_CORE_EVAL_EVALUACION_H
#define FREEDFD_CORE_EVAL_EVALUACION_H

#include "token.h"

#include <optional>

namespace dfd {
class ExecutionContext;
} // namespace dfd

std::optional<Token> EvaluaPostfijo(const dfd::TokenList& Expresion, dfd::ExecutionContext& ctx);

#endif // FREEDFD_CORE_EVAL_EVALUACION_H
