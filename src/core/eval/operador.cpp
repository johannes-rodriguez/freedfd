#include "operador.h"

#include "compat.h"

#include <array>

namespace {

constexpr std::array<NodoOperador, 40> kOperadores = {{
    {"^", 80, 81, BINARIO},       {"SIN", 80, 81, UNITARIO},  {"COS", 80, 81, UNITARIO},
    {"TAN", 80, 81, UNITARIO},    {"NOT", 80, 81, UNITARIO},  {"SINH", 80, 81, UNITARIO},
    {"COSH", 80, 81, UNITARIO},   {"TANH", 80, 81, UNITARIO}, {"ASIN", 80, 81, UNITARIO},
    {"ACOS", 80, 81, UNITARIO},   {"ATAN", 80, 81, UNITARIO}, {"TRUNC", 80, 81, UNITARIO},
    {"ROUND", 80, 81, UNITARIO},  {"ABS", 80, 81, UNITARIO},  {"SQRT", 80, 81, UNITARIO},
    {"RANDOM", 80, 81, UNITARIO}, {"LEN", 80, 81, UNITARIO},  {"LN", 80, 81, UNITARIO},
    {"LOG", 80, 81, UNITARIO},    {"EXP", 80, 81, UNITARIO},  {"MOD", 70, 70, BINARIO},
    {"*", 70, 70, BINARIO},       {"/", 70, 70, BINARIO},     {"+", 60, 60, BINARIO},
    {"-", 60, 60, BINARIO},       {"<", 50, 50, BINARIO},     {">", 50, 50, BINARIO},
    {">=", 50, 50, BINARIO},      {"<=", 50, 50, BINARIO},    {"=", 40, 40, BINARIO},
    {"!=", 40, 40, BINARIO},      {"AND", 20, 20, BINARIO},   {"NAND", 20, 20, BINARIO},
    {"OR", 10, 10, BINARIO},      {"NOR", 20, 20, BINARIO},   {"XOR", 10, 10, BINARIO},
    {"XNOR", 10, 10, BINARIO},    {"(", 0, 100, BINARIO},     {")", -1, -1, BINARIO},
    {",", -1, -1, BINARIO},
}};

constexpr std::array<const char*, 1> kFunciones = {{"SUBSTRING"}};

} // namespace

const NodoOperador* operador_buscar(const char* Operador) {
    if (!Operador) {
        return nullptr;
    }
    for (const auto& op : kOperadores) {
        if (dfd::compat::str_icmp(op.GetDato(), Operador) == 0) {
            return &op;
        }
    }
    return nullptr;
}

bool operador_funcion_buscar(const char* NombreFuncion) {
    if (!NombreFuncion) {
        return false;
    }
    for (const char* fn : kFunciones) {
        if (dfd::compat::str_icmp(fn, NombreFuncion) == 0) {
            return true;
        }
    }
    return false;
}
