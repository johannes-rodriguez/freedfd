#include "numeric.h"

#include <cfenv>
#include <cstdio>

namespace dfd::numeric {

MathStatus classify_result(Real value, bool detect_subnormal_underflow) {
    if (std::isnan(value)) {
        return MathStatus::DomainError;
    }
    if (std::isinf(value)) {
        return MathStatus::Overflow;
    }
    if (detect_subnormal_underflow && std::fpclassify(value) == FP_SUBNORMAL) {
        return MathStatus::Underflow;
    }
    return MathStatus::Ok;
}

static MathStatus finalize(Real value, bool nonzero_expected, Real& out) {
    if (std::isnan(value)) {
        return MathStatus::DomainError;
    }
    if (std::isinf(value)) {
        return MathStatus::Overflow;
    }
    if (nonzero_expected && (value == 0.0 || std::fpclassify(value) == FP_SUBNORMAL ||
                             std::fetestexcept(FE_UNDERFLOW))) {
        return MathStatus::Underflow;
    }
    out = normalize_zero(value);
    return MathStatus::Ok;
}

MathStatus add(Real a, Real b, Real& out) {
    std::feclearexcept(FE_ALL_EXCEPT);
    return finalize(a + b, false, out);
}

MathStatus sub(Real a, Real b, Real& out) {
    std::feclearexcept(FE_ALL_EXCEPT);
    return finalize(a - b, false, out);
}

MathStatus mul(Real a, Real b, Real& out) {
    std::feclearexcept(FE_ALL_EXCEPT);
    bool non_zero_inputs = (a != 0.0 && b != 0.0);
    return finalize(a * b, non_zero_inputs, out);
}

MathStatus div(Real a, Real b, Real& out) {
    if (b == 0.0) {
        return MathStatus::DivisionByZero;
    }
    std::feclearexcept(FE_ALL_EXCEPT);
    return finalize(a / b, a != 0.0, out);
}

MathStatus mod(Real a, Real b, Real& out) {
    if (b == 0.0) {
        return MathStatus::DivisionByZero;
    }
    std::feclearexcept(FE_ALL_EXCEPT);
    return finalize(std::fmod(a, b), false, out);
}

MathStatus pow(Real base, Real exp, Real& out) {
    if (base == 0.0 && exp < 0.0) {
        return MathStatus::DivisionByZero;
    }
    if (base < 0.0 && std::trunc(exp) != exp) {
        return MathStatus::DomainError;
    }
    std::feclearexcept(FE_ALL_EXCEPT);
    return finalize(std::pow(base, exp), base != 0.0, out);
}

MathStatus sin_val(Real x, bool degrees, Real& out) {
    if (degrees) {
        Real rem = std::fmod(x, 180.0);
        if (rem == 0.0) {
            out = 0.0;
            return MathStatus::Ok;
        }
        x *= kDegToRad;
    }
    std::feclearexcept(FE_ALL_EXCEPT);
    return finalize(std::sin(x), false, out);
}

MathStatus cos_val(Real x, bool degrees, Real& out) {
    if (degrees) {
        Real rem = std::fmod(std::fabs(x), 360.0);
        if (rem == 90.0 || rem == 270.0) {
            out = 0.0;
            return MathStatus::Ok;
        }
        x *= kDegToRad;
    }
    std::feclearexcept(FE_ALL_EXCEPT);
    return finalize(std::cos(x), false, out);
}

MathStatus tan_val(Real x, bool degrees, Real& out) {
    if (degrees) {
        Real rem = std::fmod(std::fabs(x), 180.0);
        if (rem == 90.0) {
            return MathStatus::DomainError;
        }
        if (rem == 0.0) {
            out = 0.0;
            return MathStatus::Ok;
        }
        x *= kDegToRad;
    } else if (std::fabs(std::cos(x)) < std::numeric_limits<Real>::epsilon()) {
        return MathStatus::DomainError;
    }
    std::feclearexcept(FE_ALL_EXCEPT);
    return finalize(std::tan(x), false, out);
}

MathStatus asin_val(Real x, bool degrees, Real& out) {
    if (x < -1.0 || x > 1.0) {
        return MathStatus::DomainError;
    }
    Real r = std::asin(x);
    if (degrees)
        r *= kRadToDeg;
    out = normalize_zero(r);
    return MathStatus::Ok;
}

MathStatus acos_val(Real x, bool degrees, Real& out) {
    if (x < -1.0 || x > 1.0) {
        return MathStatus::DomainError;
    }
    Real r = std::acos(x);
    if (degrees)
        r *= kRadToDeg;
    out = normalize_zero(r);
    return MathStatus::Ok;
}

MathStatus atan_val(Real x, bool degrees, Real& out) {
    Real r = std::atan(x);
    if (degrees)
        r *= kRadToDeg;
    out = normalize_zero(r);
    return MathStatus::Ok;
}

MathStatus sinh_val(Real x, Real& out) {
    std::feclearexcept(FE_ALL_EXCEPT);
    return finalize(std::sinh(x), x != 0.0, out);
}

MathStatus cosh_val(Real x, Real& out) {
    std::feclearexcept(FE_ALL_EXCEPT);
    return finalize(std::cosh(x), false, out);
}

MathStatus tanh_val(Real x, Real& out) {
    std::feclearexcept(FE_ALL_EXCEPT);
    return finalize(std::tanh(x), false, out);
}

MathStatus exp_val(Real x, Real& out) {
    std::feclearexcept(FE_ALL_EXCEPT);
    return finalize(std::exp(x), true, out);
}

MathStatus ln_val(Real x, Real& out) {
    if (x <= 0.0) {
        return MathStatus::DomainError;
    }
    std::feclearexcept(FE_ALL_EXCEPT);
    return finalize(std::log(x), false, out);
}

MathStatus log10_val(Real x, Real& out) {
    if (x <= 0.0) {
        return MathStatus::DomainError;
    }
    std::feclearexcept(FE_ALL_EXCEPT);
    return finalize(std::log10(x), false, out);
}

MathStatus sqrt_val(Real x, Real& out) {
    if (x < 0.0) {
        return MathStatus::DomainError;
    }
    std::feclearexcept(FE_ALL_EXCEPT);
    return finalize(std::sqrt(x), false, out);
}

std::string format_real(Real value) {
    char buf[64];
    std::snprintf(buf, sizeof(buf), "%.10g", normalize_zero(value));
    return std::string(buf);
}

} // namespace dfd::numeric
