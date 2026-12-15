#ifndef FREEDFD_CORE_NUMERIC_H
#define FREEDFD_CORE_NUMERIC_H

#include <cmath>
#include <cstdint>
#include <limits>
#include <string>

namespace dfd {

// Estándar único del motor: IEEE 754 binary64 (64 bits)
using Real = double;

static_assert(std::numeric_limits<Real>::is_iec559 && sizeof(Real) == 8,
              "FreeDFD requiere soporte IEEE 754 binary64 (64-bit double).");

namespace numeric {

constexpr Real kPi = 3.14159265358979323846;
constexpr Real kDegToRad = kPi / 180.0;
constexpr Real kRadToDeg = 180.0 / kPi;
constexpr Real kMaxArrayIndex = 65535.0;

enum class MathStatus {
    Ok,
    Overflow,      // ±Inf -> DESBORDAMIENTO
    Underflow,     // Subnormal o pérdida a cero -> DESBORDAMIENTO_NEGATIVO
    DomainError,   // NaN o argumento fuera de dominio -> LLAMADO_DE_FUNCION_NO_VALIDO
    DivisionByZero // Divisor == 0 -> DIVISION_POR_CERO
};

// Clasifica un resultado IEEE 754 tras una operación matemática.
// Si allow_zero es false y el resultado es 0.0 habiendo recibido operandos no nulos,
// o si cae en subnormal, reporta Underflow.
MathStatus classify_result(Real value, bool detect_subnormal_underflow = true);

// Normaliza -0.0 de IEEE 754 a +0.0 para evitar mostrar "-0" en salidas de DFD.
inline Real normalize_zero(Real value) {
    return (value == 0.0) ? 0.0 : value;
}

// Validación estricta de índices de arreglo en FreeDFD: entero en [0, 65535].
inline bool is_valid_array_index(Real value, unsigned int& out_index) {
    if (!std::isfinite(value) || value < 0.0 || value > kMaxArrayIndex) {
        return false;
    }
    if (std::trunc(value) != value) {
        return false;
    }
    out_index = static_cast<unsigned int>(value);
    return true;
}

// Operaciones seguras IEEE 754 con detección de errores sin _matherrl
MathStatus add(Real a, Real b, Real& out);
MathStatus sub(Real a, Real b, Real& out);
MathStatus mul(Real a, Real b, Real& out);
MathStatus div(Real a, Real b, Real& out);
MathStatus mod(Real a, Real b, Real& out);
MathStatus pow(Real base, Real exp, Real& out);

MathStatus sin_val(Real x, bool degrees, Real& out);
MathStatus cos_val(Real x, bool degrees, Real& out);
MathStatus tan_val(Real x, bool degrees, Real& out);
MathStatus asin_val(Real x, bool degrees, Real& out);
MathStatus acos_val(Real x, bool degrees, Real& out);
MathStatus atan_val(Real x, bool degrees, Real& out);

MathStatus sinh_val(Real x, Real& out);
MathStatus cosh_val(Real x, Real& out);
MathStatus tanh_val(Real x, Real& out);
MathStatus exp_val(Real x, Real& out);
MathStatus ln_val(Real x, Real& out);
MathStatus log10_val(Real x, Real& out);
MathStatus sqrt_val(Real x, Real& out);

// Formatea un Real IEEE 754 evitando artefactos de -0 y manteniendo legibilidad DFD
std::string format_real(Real value);

} // namespace numeric
} // namespace dfd

#endif // FREEDFD_CORE_NUMERIC_H
