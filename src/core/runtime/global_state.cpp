#include "dfd.h"

const char* program_name = "FreeDFD";

/* Contadores atómicos de depuración para detectar fugas de memoria */
std::atomic<int> ContadorCajita{0};
std::atomic<int> ContadorCampoVariable{0};
std::atomic<int> ContadorVariable{0};
std::atomic<int> ContadorToken{0};
std::atomic<int> ContadorTabla{0};
std::atomic<int> ContadorNodoListaExpresiones{0};
std::atomic<int> ContadorVariableVector{0};
