#ifndef FREEDFD_CORE_EVAL_FUNCION_H
#define FREEDFD_CORE_EVAL_FUNCION_H

#include "token.h"

namespace dfd {
class ExecutionContext;
} // namespace dfd

void MenosUnitario(dfd::TokenList& Pila, dfd::ExecutionContext& ctx);
void Seno(dfd::TokenList& Pila, dfd::ExecutionContext& ctx);
void Coseno(dfd::TokenList& Pila, dfd::ExecutionContext& ctx);
void Tangente(dfd::TokenList& Pila, dfd::ExecutionContext& ctx);
void SenoHiperbolico(dfd::TokenList& Pila, dfd::ExecutionContext& ctx);
void CosenoHiperbolico(dfd::TokenList& Pila, dfd::ExecutionContext& ctx);
void TangenteHiperbolica(dfd::TokenList& Pila, dfd::ExecutionContext& ctx);
void ArcoSeno(dfd::TokenList& Pila, dfd::ExecutionContext& ctx);
void ArcoCoseno(dfd::TokenList& Pila, dfd::ExecutionContext& ctx);
void ArcoTangente(dfd::TokenList& Pila, dfd::ExecutionContext& ctx);
void Exp(dfd::TokenList& Pila, dfd::ExecutionContext& ctx);
void Log(dfd::TokenList& Pila, dfd::ExecutionContext& ctx);
void Ln(dfd::TokenList& Pila, dfd::ExecutionContext& ctx);
void Trunc(dfd::TokenList& Pila, dfd::ExecutionContext& ctx);
void Round(dfd::TokenList& Pila, dfd::ExecutionContext& ctx);
void Abs(dfd::TokenList& Pila, dfd::ExecutionContext& ctx);
void Sqrt(dfd::TokenList& Pila, dfd::ExecutionContext& ctx);
void Random(dfd::TokenList& Pila, dfd::ExecutionContext& ctx);
void Not(dfd::TokenList& Pila, dfd::ExecutionContext& ctx);
void Len(dfd::TokenList& Pila, dfd::ExecutionContext& ctx);

void Relacion(dfd::TokenList& Pila, int Caso, dfd::ExecutionContext& ctx);
void Menor(dfd::TokenList& Pila, dfd::ExecutionContext& ctx);
void Mayor(dfd::TokenList& Pila, dfd::ExecutionContext& ctx);
void MenorIgual(dfd::TokenList& Pila, dfd::ExecutionContext& ctx);
void MayorIgual(dfd::TokenList& Pila, dfd::ExecutionContext& ctx);
void Igual(dfd::TokenList& Pila, dfd::ExecutionContext& ctx);
void NoIgual(dfd::TokenList& Pila, dfd::ExecutionContext& ctx);

void LogicosBinarios(dfd::TokenList& Pila, int Caso, dfd::ExecutionContext& ctx);
void And(dfd::TokenList& Pila, dfd::ExecutionContext& ctx);
void Nand(dfd::TokenList& Pila, dfd::ExecutionContext& ctx);
void Or(dfd::TokenList& Pila, dfd::ExecutionContext& ctx);
void Nor(dfd::TokenList& Pila, dfd::ExecutionContext& ctx);
void Xor(dfd::TokenList& Pila, dfd::ExecutionContext& ctx);
void Xnor(dfd::TokenList& Pila, dfd::ExecutionContext& ctx);

void Sumar(dfd::TokenList& Pila, dfd::ExecutionContext& ctx);
void NumericosBinarios(dfd::TokenList& Pila, int Caso, dfd::ExecutionContext& ctx);
void Restar(dfd::TokenList& Pila, dfd::ExecutionContext& ctx);
void Multiplicar(dfd::TokenList& Pila, dfd::ExecutionContext& ctx);
void Dividir(dfd::TokenList& Pila, dfd::ExecutionContext& ctx);
void Modulo(dfd::TokenList& Pila, dfd::ExecutionContext& ctx);
void Elevar(dfd::TokenList& Pila, dfd::ExecutionContext& ctx);
void Substring(dfd::TokenList& Pila, int NArgumentos, dfd::ExecutionContext& ctx);

#endif // FREEDFD_CORE_EVAL_FUNCION_H
