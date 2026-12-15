#ifndef FREEDFD_CORE_LEXER_TOKENIZA_H
#define FREEDFD_CORE_LEXER_TOKENIZA_H

#include "token.h"

namespace dfd {
class ExecutionContext;
} // namespace dfd

dfd::TokenList GetPostfijo(const char* Expresion, dfd::ExecutionContext& ctx);

#endif // FREEDFD_CORE_LEXER_TOKENIZA_H
