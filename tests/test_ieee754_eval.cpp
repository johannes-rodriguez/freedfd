#include "engine.h"
#include "errores.h"
#include "evaluacion.h"
#include "execution_context.h"
#include "numeric.h"
#include "token.h"
#include "tokeniza.h"

#include <cassert>
#include <cmath>
#include <iostream>

static void check_expr_real(dfd::ExecutionContext& ctx, const char* expr, dfd::Real expected,
                            dfd::Real eps = 1e-12) {
    ctx.buzon().Vacear();
    dfd::TokenList post = GetPostfijo(expr, ctx);
    assert(!post.empty() && !ctx.buzon().GetHuboError());
    auto res = EvaluaPostfijo(post, ctx);
    assert(res.has_value() && !ctx.buzon().GetHuboError());
    assert(res->GetTipoDato() == REAL);
    assert(std::fabs(res->GetDatoReal() - expected) <= eps);
}

static void check_expr_error(dfd::ExecutionContext& ctx, const char* expr) {
    ctx.buzon().Vacear();
    dfd::TokenList post = GetPostfijo(expr, ctx);
    if (!ctx.buzon().GetHuboError() && !post.empty()) {
        (void)EvaluaPostfijo(post, ctx);
    }
    assert(ctx.buzon().GetHuboError());
    ctx.buzon().Vacear();
}

int main() {
    // 1. Verificación de unidad IEEE 754
    dfd::Real out = 0.0;
    assert(dfd::numeric::sin_val(180.0, true, out) == dfd::numeric::MathStatus::Ok && out == 0.0);
    assert(dfd::numeric::cos_val(90.0, true, out) == dfd::numeric::MathStatus::Ok && out == 0.0);
    assert(dfd::numeric::tan_val(90.0, true, out) == dfd::numeric::MathStatus::DomainError);
    assert(dfd::numeric::div(1.0, 0.0, out) == dfd::numeric::MathStatus::DivisionByZero);
    assert(dfd::numeric::exp_val(1000.0, out) == dfd::numeric::MathStatus::Overflow);
    assert(dfd::numeric::exp_val(-1000.0, out) == dfd::numeric::MathStatus::Underflow);
    assert(dfd::numeric::sqrt_val(-4.0, out) == dfd::numeric::MathStatus::DomainError);

    // 2. Integración con el evaluador de expresiones FreeDFD usando ExecutionContext aislado
    dfd::ExecutionContext ctx;
    check_expr_real(ctx, "2 + 3 * 4", 14.0);
    check_expr_real(ctx, "2 ^ 10", 1024.0);
    check_expr_real(ctx, "SQRT(81)", 9.0);
    check_expr_error(ctx, "10 / 0");
    check_expr_error(ctx, "SQRT(-1)");
    check_expr_error(ctx, "EXP(1000)");

    // 3. Aislamiento entre dos instancias de dfd::Engine (grados vs radianes y buzón independiente)
    {
        dfd::Engine eng_deg;
        dfd::Engine eng_rad;
        eng_deg.context().estado().AngulosEnGrados = true;
        eng_rad.context().estado().AngulosEnGrados = false;

        auto sin_deg = eng_deg.evaluate_expression("SIN(90)");
        auto sin_rad = eng_rad.evaluate_expression("SIN(90)");
        assert(sin_deg.has_value() && std::fabs(sin_deg->GetDatoReal() - 1.0) < 1e-12);
        assert(sin_rad.has_value() && std::fabs(sin_rad->GetDatoReal() - std::sin(90.0)) < 1e-12);

        auto err_res = eng_deg.evaluate_expression("1 / 0");
        assert(!err_res.has_value() && eng_deg.context().buzon().GetHuboError());
        assert(!eng_rad.context().buzon().GetHuboError());
    }

    assert(ContadorToken == 0);
    std::cout << "Todas las pruebas IEEE 754 y de aislamiento pasaron correctamente.\n";
    return 0;
}
