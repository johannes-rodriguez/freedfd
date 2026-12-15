#include "numeric.h"
#include "token.h"
#include "tokeniza.h"
#include "evaluacion.h"
#include "errores.h"

#include <cassert>
#include <cmath>
#include <iostream>

static void check_expr_real(const char *expr, dfd::Real expected, dfd::Real eps = 1e-12)
{
    Buzon.Vacear();
    Token *post = GetPostfijo(expr);
    assert(post != nullptr && !Buzon.GetHuboError());
    Token *res = EvaluaPostfijo(post);
    LiberarListaToken(post);
    assert(res != nullptr && !Buzon.GetHuboError());
    assert(res->GetTipoDato() == REAL);
    assert(std::fabs(res->GetDatoReal() - expected) <= eps);
    delete res;
}

static void check_expr_error(const char *expr)
{
    Buzon.Vacear();
    Token *post = GetPostfijo(expr);
    if (!Buzon.GetHuboError() && post)
    {
        Token *res = EvaluaPostfijo(post);
        LiberarListaToken(post);
        delete res;
    }
    assert(Buzon.GetHuboError());
    Buzon.Vacear();
}

int main()
{
    // 1. Verificación de unidad IEEE 754
    dfd::Real out = 0.0;
    assert(dfd::numeric::sin_val(180.0, true, out) == dfd::numeric::MathStatus::Ok && out == 0.0);
    assert(dfd::numeric::cos_val(90.0, true, out) == dfd::numeric::MathStatus::Ok && out == 0.0);
    assert(dfd::numeric::tan_val(90.0, true, out) == dfd::numeric::MathStatus::DomainError);
    assert(dfd::numeric::div(1.0, 0.0, out) == dfd::numeric::MathStatus::DivisionByZero);
    assert(dfd::numeric::exp_val(1000.0, out) == dfd::numeric::MathStatus::Overflow);
    assert(dfd::numeric::exp_val(-1000.0, out) == dfd::numeric::MathStatus::Underflow);
    assert(dfd::numeric::sqrt_val(-4.0, out) == dfd::numeric::MathStatus::DomainError);

    // 2. Integración con el evaluador de expresiones FreeDFD
    check_expr_real("2 + 3 * 4", 14.0);
    check_expr_real("2 ^ 10", 1024.0);
    check_expr_real("SQRT(81)", 9.0);
    check_expr_error("10 / 0");
    check_expr_error("SQRT(-1)");
    check_expr_error("EXP(1000)");

    std::cout << "Todas las pruebas IEEE 754 pasaron correctamente.\n";
    return 0;
}