/*
 * Operaciones aritméticas, trigonométricas, lógicas y de cadenas del motor FreeDFD.
 * Todas las operaciones numéricas usan IEEE 754 binary64 (dfd::Real).
 */

#include "funcion.h"

#include "dfd.h"
#include "entorno-ejecucion.h"
#include "errores.h"
#include "execution_context.h"
#include "numeric.h"
#include "token.h"

#include <cmath>
#include <cstddef>
#include <cstdlib>
#include <cstring>
#include <string>

namespace {

bool ReportarEstadoMatematico(dfd::numeric::MathStatus status, dfd::ExecutionContext& ctx) {
    switch (status) {
    case dfd::numeric::MathStatus::Ok:
        return false;
    case dfd::numeric::MathStatus::Overflow:
        ctx.buzon().Error(DESBORDAMIENTO);
        return true;
    case dfd::numeric::MathStatus::Underflow:
        ctx.buzon().Error(DESBORDAMIENTO_NEGATIVO);
        return true;
    case dfd::numeric::MathStatus::DivisionByZero:
        ctx.buzon().Error(DIVISION_POR_CERO);
        return true;
    case dfd::numeric::MathStatus::DomainError:
    default:
        ctx.buzon().Error(LLAMADO_DE_FUNCION_NO_VALIDO);
        return true;
    }
}

bool NoEsReal(const Token& UnToken, dfd::ExecutionContext& ctx) {
    if (UnToken.GetTipoDato() != REAL) {
        ctx.buzon().Error(OPERADOR_ILEGAL);
        return true;
    }
    return false;
}

bool NoEsLogico(const Token& UnToken, dfd::ExecutionContext& ctx) {
    if (UnToken.GetTipoDato() != LOGICO) {
        ctx.buzon().Error(OPERADOR_LOGICO_ILEGAL);
        return true;
    }
    return false;
}

bool NoEsString(const Token& UnToken, dfd::ExecutionContext& ctx) {
    if (UnToken.GetTipoDato() != STRING) {
        ctx.buzon().Error(OPERADOR_ILEGAL);
        return true;
    }
    return false;
}

template <typename Fn>
void AplicarUnariaReal(dfd::TokenList& Pila, dfd::ExecutionContext& ctx, Fn fn) {
    auto operando = EntornoEjecucion_BuscaSimbolo(Pila.back(), ctx);
    if (!operando || ctx.buzon().GetHuboError()) {
        return;
    }
    if (NoEsReal(*operando, ctx)) {
        return;
    }

    const dfd::Real entrada = operando->GetDatoReal();
    dfd::Real resultado = 0.0;
    if (ReportarEstadoMatematico(fn(entrada, resultado), ctx)) {
        return;
    }

    Pila.pop_back();
    Pila.emplace_back(resultado, OPERANDO, CONSTANTE);
}

} // namespace

// ============================================================================
// Funciones unarias
// ============================================================================

void MenosUnitario(dfd::TokenList& Pila, dfd::ExecutionContext& ctx) {
    AplicarUnariaReal(Pila, ctx, [](dfd::Real x, dfd::Real& out) {
        out = dfd::numeric::normalize_zero(-x);
        return dfd::numeric::MathStatus::Ok;
    });
}

void Seno(dfd::TokenList& Pila, dfd::ExecutionContext& ctx) {
    const bool grados = ctx.estado().AngulosEnGrados;
    AplicarUnariaReal(Pila, ctx, [grados](dfd::Real x, dfd::Real& out) {
        return dfd::numeric::sin_val(x, grados, out);
    });
}

void Coseno(dfd::TokenList& Pila, dfd::ExecutionContext& ctx) {
    const bool grados = ctx.estado().AngulosEnGrados;
    AplicarUnariaReal(Pila, ctx, [grados](dfd::Real x, dfd::Real& out) {
        return dfd::numeric::cos_val(x, grados, out);
    });
}

void Tangente(dfd::TokenList& Pila, dfd::ExecutionContext& ctx) {
    const bool grados = ctx.estado().AngulosEnGrados;
    AplicarUnariaReal(Pila, ctx, [grados](dfd::Real x, dfd::Real& out) {
        return dfd::numeric::tan_val(x, grados, out);
    });
}

void SenoHiperbolico(dfd::TokenList& Pila, dfd::ExecutionContext& ctx) {
    AplicarUnariaReal(Pila, ctx, dfd::numeric::sinh_val);
}

void CosenoHiperbolico(dfd::TokenList& Pila, dfd::ExecutionContext& ctx) {
    AplicarUnariaReal(Pila, ctx, dfd::numeric::cosh_val);
}

void TangenteHiperbolica(dfd::TokenList& Pila, dfd::ExecutionContext& ctx) {
    AplicarUnariaReal(Pila, ctx, dfd::numeric::tanh_val);
}

void ArcoSeno(dfd::TokenList& Pila, dfd::ExecutionContext& ctx) {
    const bool grados = ctx.estado().AngulosEnGrados;
    AplicarUnariaReal(Pila, ctx, [grados](dfd::Real x, dfd::Real& out) {
        return dfd::numeric::asin_val(x, grados, out);
    });
}

void ArcoCoseno(dfd::TokenList& Pila, dfd::ExecutionContext& ctx) {
    const bool grados = ctx.estado().AngulosEnGrados;
    AplicarUnariaReal(Pila, ctx, [grados](dfd::Real x, dfd::Real& out) {
        return dfd::numeric::acos_val(x, grados, out);
    });
}

void ArcoTangente(dfd::TokenList& Pila, dfd::ExecutionContext& ctx) {
    const bool grados = ctx.estado().AngulosEnGrados;
    AplicarUnariaReal(Pila, ctx, [grados](dfd::Real x, dfd::Real& out) {
        return dfd::numeric::atan_val(x, grados, out);
    });
}

void Exp(dfd::TokenList& Pila, dfd::ExecutionContext& ctx) {
    AplicarUnariaReal(Pila, ctx, dfd::numeric::exp_val);
}

void Log(dfd::TokenList& Pila, dfd::ExecutionContext& ctx) {
    AplicarUnariaReal(Pila, ctx, dfd::numeric::log10_val);
}

void Ln(dfd::TokenList& Pila, dfd::ExecutionContext& ctx) {
    AplicarUnariaReal(Pila, ctx, dfd::numeric::ln_val);
}

void Trunc(dfd::TokenList& Pila, dfd::ExecutionContext& ctx) {
    AplicarUnariaReal(Pila, ctx, [](dfd::Real x, dfd::Real& out) {
        out = dfd::numeric::normalize_zero(std::trunc(x));
        return dfd::numeric::MathStatus::Ok;
    });
}

void Round(dfd::TokenList& Pila, dfd::ExecutionContext& ctx) {
    AplicarUnariaReal(Pila, ctx, [](dfd::Real x, dfd::Real& out) {
        out = dfd::numeric::normalize_zero(std::round(x));
        return dfd::numeric::MathStatus::Ok;
    });
}

void Abs(dfd::TokenList& Pila, dfd::ExecutionContext& ctx) {
    AplicarUnariaReal(Pila, ctx, [](dfd::Real x, dfd::Real& out) {
        out = dfd::numeric::normalize_zero(std::fabs(x));
        return dfd::numeric::MathStatus::Ok;
    });
}

void Sqrt(dfd::TokenList& Pila, dfd::ExecutionContext& ctx) {
    AplicarUnariaReal(Pila, ctx, dfd::numeric::sqrt_val);
}

void Random(dfd::TokenList& Pila, dfd::ExecutionContext& ctx) {
    AplicarUnariaReal(Pila, ctx, [](dfd::Real dominio, dfd::Real& out) {
        if (!std::isfinite(dominio) || dominio <= 0.0) {
            return dfd::numeric::MathStatus::DomainError;
        }
        dfd::Real aleatorio = static_cast<dfd::Real>(std::rand());
        if (dominio > static_cast<dfd::Real>(RAND_MAX)) {
            aleatorio *= dominio / static_cast<dfd::Real>(RAND_MAX);
        }
        out = dfd::numeric::normalize_zero(std::ceil(std::fmod(aleatorio, dominio)));
        return dfd::numeric::MathStatus::Ok;
    });
}

void Not(dfd::TokenList& Pila, dfd::ExecutionContext& ctx) {
    auto operando = EntornoEjecucion_BuscaSimbolo(Pila.back(), ctx);
    if (!operando || ctx.buzon().GetHuboError()) {
        return;
    }
    if (NoEsLogico(*operando, ctx)) {
        return;
    }
    const bool valor_retorno = !operando->GetDatoLogico();
    Pila.pop_back();
    Pila.emplace_back(valor_retorno, OPERANDO, CONSTANTE);
}

void Len(dfd::TokenList& Pila, dfd::ExecutionContext& ctx) {
    auto operando = EntornoEjecucion_BuscaSimbolo(Pila.back(), ctx);
    if (!operando || ctx.buzon().GetHuboError()) {
        return;
    }
    if (NoEsString(*operando, ctx)) {
        return;
    }
    const dfd::Real valor_retorno = static_cast<dfd::Real>(operando->GetDatoString().size());
    Pila.pop_back();
    Pila.emplace_back(valor_retorno, OPERANDO, CONSTANTE);
}

// ============================================================================
// Operadores relacionales
// ============================================================================

void Relacion(dfd::TokenList& Pila, int Caso, dfd::ExecutionContext& ctx) {
    auto op2 = EntornoEjecucion_BuscaSimbolo(Pila.back(), ctx);
    if (!op2 || ctx.buzon().GetHuboError()) {
        return;
    }
    auto op1 = EntornoEjecucion_BuscaSimbolo(Pila[Pila.size() - 2], ctx);
    if (!op1 || ctx.buzon().GetHuboError()) {
        return;
    }
    if (op1->GetTipoDato() != op2->GetTipoDato()) {
        ctx.buzon().Error(LOS_TIPOS_NO_COINCIDEN);
        return;
    }

    const TipoDato tipo = op1->GetTipoDato();
    bool respuesta = false;

    switch (Caso) {
    case 1:
    case 4:
        switch (tipo) {
        case REAL:
            respuesta = (op1->GetDatoReal() < op2->GetDatoReal());
            break;
        case STRING:
            respuesta = (op1->GetDatoString() < op2->GetDatoString());
            break;
        default:
            ctx.buzon().Error(OPERADOR_LOGICO_ILEGAL);
            return;
        }
        break;

    case 2:
    case 3:
        switch (tipo) {
        case REAL:
            respuesta = (op1->GetDatoReal() > op2->GetDatoReal());
            break;
        case STRING:
            respuesta = (op1->GetDatoString() > op2->GetDatoString());
            break;
        default:
            ctx.buzon().Error(OPERADOR_LOGICO_ILEGAL);
            return;
        }
        break;

    case 5:
    case 6:
        switch (tipo) {
        case REAL:
            respuesta = (op1->GetDatoReal() == op2->GetDatoReal());
            break;
        case STRING:
            respuesta = (op1->GetDatoString() == op2->GetDatoString());
            break;
        case LOGICO:
            respuesta = (op1->GetDatoLogico() == op2->GetDatoLogico());
            break;
        }
        break;

    default:
        ctx.buzon().Error(ERROR_INDEFINIDO);
        return;
    }

    if (Caso == 3 || Caso == 4 || Caso == 6) {
        respuesta = !respuesta;
    }

    Pila.pop_back();
    Pila.pop_back();
    Pila.emplace_back(respuesta, OPERANDO, CONSTANTE);
}

void Menor(dfd::TokenList& Pila, dfd::ExecutionContext& ctx) {
    Relacion(Pila, 1, ctx);
}

void Mayor(dfd::TokenList& Pila, dfd::ExecutionContext& ctx) {
    Relacion(Pila, 2, ctx);
}

void MenorIgual(dfd::TokenList& Pila, dfd::ExecutionContext& ctx) {
    Relacion(Pila, 3, ctx);
}

void MayorIgual(dfd::TokenList& Pila, dfd::ExecutionContext& ctx) {
    Relacion(Pila, 4, ctx);
}

void Igual(dfd::TokenList& Pila, dfd::ExecutionContext& ctx) {
    Relacion(Pila, 5, ctx);
}

void NoIgual(dfd::TokenList& Pila, dfd::ExecutionContext& ctx) {
    Relacion(Pila, 6, ctx);
}

// ============================================================================
// Operadores lógicos binarios
// ============================================================================

void LogicosBinarios(dfd::TokenList& Pila, int Caso, dfd::ExecutionContext& ctx) {
    auto operando2 = EntornoEjecucion_BuscaSimbolo(Pila.back(), ctx);
    if (!operando2 || ctx.buzon().GetHuboError()) {
        return;
    }
    auto operando1 = EntornoEjecucion_BuscaSimbolo(Pila[Pila.size() - 2], ctx);
    if (!operando1 || ctx.buzon().GetHuboError()) {
        return;
    }
    if (NoEsLogico(*operando1, ctx) || NoEsLogico(*operando2, ctx)) {
        return;
    }

    const bool op1 = operando1->GetDatoLogico();
    const bool op2 = operando2->GetDatoLogico();

    bool respuesta = false;
    switch (Caso) {
    case 1:
    case 2:
        respuesta = (op1 && op2);
        break;
    case 3:
    case 4:
        respuesta = (op1 || op2);
        break;
    case 5:
    case 6:
        respuesta = ((op1 || op2) && !(op1 && op2));
        break;
    default:
        ctx.buzon().Error(ERROR_INDEFINIDO);
        return;
    }

    if (Caso % 2 == 0) {
        respuesta = !respuesta;
    }

    Pila.pop_back();
    Pila.pop_back();
    Pila.emplace_back(respuesta, OPERANDO, CONSTANTE);
}

void And(dfd::TokenList& Pila, dfd::ExecutionContext& ctx) {
    LogicosBinarios(Pila, 1, ctx);
}

void Nand(dfd::TokenList& Pila, dfd::ExecutionContext& ctx) {
    LogicosBinarios(Pila, 2, ctx);
}

void Or(dfd::TokenList& Pila, dfd::ExecutionContext& ctx) {
    LogicosBinarios(Pila, 3, ctx);
}

void Nor(dfd::TokenList& Pila, dfd::ExecutionContext& ctx) {
    LogicosBinarios(Pila, 4, ctx);
}

void Xor(dfd::TokenList& Pila, dfd::ExecutionContext& ctx) {
    LogicosBinarios(Pila, 5, ctx);
}

void Xnor(dfd::TokenList& Pila, dfd::ExecutionContext& ctx) {
    LogicosBinarios(Pila, 6, ctx);
}

// ============================================================================
// Operadores aritméticos y de cadena
// ============================================================================

void Sumar(dfd::TokenList& Pila, dfd::ExecutionContext& ctx) {
    auto op2 = EntornoEjecucion_BuscaSimbolo(Pila.back(), ctx);
    if (!op2 || ctx.buzon().GetHuboError()) {
        return;
    }
    auto op1 = EntornoEjecucion_BuscaSimbolo(Pila[Pila.size() - 2], ctx);
    if (!op1 || ctx.buzon().GetHuboError()) {
        return;
    }
    if (op1->GetTipoDato() != op2->GetTipoDato()) {
        ctx.buzon().Error(LOS_TIPOS_NO_COINCIDEN);
        return;
    }

    switch (op1->GetTipoDato()) {
    case REAL: {
        dfd::Real resultado = 0.0;
        if (ReportarEstadoMatematico(
                dfd::numeric::add(op1->GetDatoReal(), op2->GetDatoReal(), resultado), ctx)) {
            return;
        }
        Pila.pop_back();
        Pila.pop_back();
        Pila.emplace_back(resultado, OPERANDO, CONSTANTE);
        break;
    }
    case STRING: {
        std::string concat = op1->GetDatoString() + op2->GetDatoString();
        Pila.pop_back();
        Pila.pop_back();
        Pila.emplace_back(std::move(concat), OPERANDO, CONSTANTE);
        break;
    }
    default:
        ctx.buzon().Error(OPERADOR_LOGICO_ILEGAL);
        return;
    }
}

void NumericosBinarios(dfd::TokenList& Pila, int Caso, dfd::ExecutionContext& ctx) {
    auto operando2 = EntornoEjecucion_BuscaSimbolo(Pila.back(), ctx);
    if (!operando2 || ctx.buzon().GetHuboError()) {
        return;
    }
    auto operando1 = EntornoEjecucion_BuscaSimbolo(Pila[Pila.size() - 2], ctx);
    if (!operando1 || ctx.buzon().GetHuboError()) {
        return;
    }
    if (NoEsReal(*operando1, ctx) || NoEsReal(*operando2, ctx)) {
        return;
    }

    const dfd::Real op1 = operando1->GetDatoReal();
    const dfd::Real op2 = operando2->GetDatoReal();

    dfd::Real resultado = 0.0;
    dfd::numeric::MathStatus st = dfd::numeric::MathStatus::Ok;
    switch (Caso) {
    case 1:
        st = dfd::numeric::sub(op1, op2, resultado);
        break;
    case 2:
        st = dfd::numeric::mul(op1, op2, resultado);
        break;
    case 3:
        st = dfd::numeric::div(op1, op2, resultado);
        break;
    case 4:
        st = dfd::numeric::mod(op1, op2, resultado);
        break;
    case 5:
        st = dfd::numeric::pow(op1, op2, resultado);
        break;
    default:
        st = dfd::numeric::MathStatus::DomainError;
        break;
    }

    if (ReportarEstadoMatematico(st, ctx)) {
        return;
    }

    Pila.pop_back();
    Pila.pop_back();
    Pila.emplace_back(resultado, OPERANDO, CONSTANTE);
}

void Restar(dfd::TokenList& Pila, dfd::ExecutionContext& ctx) {
    NumericosBinarios(Pila, 1, ctx);
}

void Multiplicar(dfd::TokenList& Pila, dfd::ExecutionContext& ctx) {
    NumericosBinarios(Pila, 2, ctx);
}

void Dividir(dfd::TokenList& Pila, dfd::ExecutionContext& ctx) {
    NumericosBinarios(Pila, 3, ctx);
}

void Modulo(dfd::TokenList& Pila, dfd::ExecutionContext& ctx) {
    NumericosBinarios(Pila, 4, ctx);
}

void Elevar(dfd::TokenList& Pila, dfd::ExecutionContext& ctx) {
    NumericosBinarios(Pila, 5, ctx);
}

void Substring(dfd::TokenList& Pila, int NArgumentos, dfd::ExecutionContext& ctx) {
    if (NArgumentos != 3) {
        ctx.buzon().SetIdentificadorAsociado("SUBSTRING");
        ctx.buzon().Error(NArgumentos > 3 ? MUCHOS_ARGUMENTOS : POCOS_ARGUMENTOS);
        return;
    }
    if (Pila.size() < 4) {
        ctx.buzon().SetIdentificadorAsociado("SUBSTRING");
        ctx.buzon().Error(ERROR_INDEFINIDO);
        return;
    }

    auto tok_hasta = EntornoEjecucion_BuscaSimbolo(Pila[Pila.size() - 1], ctx);
    if (!tok_hasta || ctx.buzon().GetHuboError()) {
        return;
    }
    auto tok_inicio = EntornoEjecucion_BuscaSimbolo(Pila[Pila.size() - 2], ctx);
    if (!tok_inicio || ctx.buzon().GetHuboError()) {
        return;
    }
    auto tok_cadena = EntornoEjecucion_BuscaSimbolo(Pila[Pila.size() - 3], ctx);
    if (!tok_cadena || ctx.buzon().GetHuboError()) {
        return;
    }

    int error = 0;
    if (tok_cadena->GetTipoDato() != STRING) {
        error = 2;
    }
    if (tok_inicio->GetTipoDato() != REAL && !error) {
        error = 2;
    } else if (!error) {
        const dfd::Real valor_real = tok_inicio->GetDatoReal();
        if (!std::isfinite(valor_real) || valor_real < 1.0 || valor_real > 32000.0 ||
            std::trunc(valor_real) != valor_real) {
            error = 1;
        }
    }
    if (tok_hasta->GetTipoDato() != REAL && !error) {
        error = 2;
    } else if (!error) {
        const dfd::Real valor_real = tok_hasta->GetDatoReal();
        if (!std::isfinite(valor_real) || valor_real < 0.0 || valor_real > 32000.0 ||
            std::trunc(valor_real) != valor_real) {
            error = 1;
        }
    }

    if (error != 0) {
        ctx.buzon().SetIdentificadorAsociado("SUBSTRING");
        ctx.buzon().Error(error == 2 ? OPERADOR_ILEGAL : LLAMADO_DE_FUNCION_NO_VALIDO);
        return;
    }

    const std::string& cadena = tok_cadena->GetDatoString();
    const std::size_t inicio = static_cast<std::size_t>(tok_inicio->GetDatoReal()) - 1;
    const std::size_t hasta = static_cast<std::size_t>(tok_hasta->GetDatoReal());

    std::string sub;
    if (inicio < cadena.size()) {
        sub = cadena.substr(inicio, hasta);
    }

    for (int i = 0; i < 4; ++i) {
        Pila.pop_back();
    }
    Pila.emplace_back(std::move(sub), OPERANDO, CONSTANTE);
}
