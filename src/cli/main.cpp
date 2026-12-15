#include "dfd.h"
#include "engine.h"
#include "entorno-ejecucion.h"
#include "errores.h"
#include "evaluacion.h"
#include "execution_context.h"
#include "objetos-ejecucion.h"
#include "tokeniza.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <memory>

#define BUF_SIZE 256

#ifdef HAVE_READLINE
#include <readline/readline.h>
#else
#include <iostream>
char buffer[BUF_SIZE];
#endif

const char* program_version = "2.0.0";

static void print_counters_if_needed() {
    if (ContadorToken != 0) {
        std::fprintf(stderr, "Ops. ContadorToken == %d\n", ContadorToken.load());
    }
    if (ContadorTabla != 1) {
        std::fprintf(stderr, "Ops. ContadorTabla == %d\n", ContadorTabla.load());
    }
    if (ContadorNodoListaExpresiones != 0) {
        std::fprintf(stderr, "Ops. ContadorNodoListaExpresiones == %d\n",
                     ContadorNodoListaExpresiones.load());
    }
    if (ContadorVariableVector != 0) {
        std::fprintf(stderr, "Ops. ContadorVariableVector == %d\n", ContadorVariableVector.load());
    }
}

static void postfix_test(dfd::ExecutionContext& ctx, const char* theexp, const char* result) {
    ctx.buzon().Vacear();
    dfd::TokenList post = GetPostfijo(theexp, ctx);
    if (ctx.buzon().GetHuboError()) {
        std::fprintf(stderr, "Error de sintaxis: %s\n", ctx.buzon().GetErrorInfo());
        ctx.buzon().Vacear();
        return;
    }

    char tmp_buf[BUF_SIZE];
    auto res = EvaluaPostfijo(post, ctx);
    if (ctx.buzon().GetHuboError()) {
        std::fprintf(stderr, "Error en ejecución: %s\n", ctx.buzon().GetErrorInfo());
        ctx.buzon().Vacear();
    } else if (res) {
        const char* r = res->AsString(tmp_buf, BUF_SIZE);
        if (std::strncmp(r, result, BUF_SIZE) != 0) {
            std::fprintf(stderr, "Test FAILED:");
        } else {
            std::fprintf(stderr, "Test OK:");
        }
        std::fprintf(stderr, "EvaluaPostfijo(%s) returned '%s' and we expected '%s'\n", theexp, r,
                     result);
    } else {
        std::fprintf(stderr, __FILE__ ":%d EvaluaPostfijo returned empty\n", __LINE__);
    }
}

static void postfix_print(dfd::ExecutionContext& ctx, const char* line) {
    ctx.buzon().Vacear();
    dfd::TokenList post = GetPostfijo(line, ctx);

    if (ctx.buzon().GetHuboError()) {
        std::fprintf(stderr, "Error de sintaxis: %s\n", ctx.buzon().GetErrorInfo());
        ctx.buzon().Vacear();
    } else {
        char tmp_buf[BUF_SIZE];

        if (!post.empty()) {
            std::printf("Postfijo => ");
        }
        for (const auto& tok : post) {
            std::printf("%s ", tok.AsString(tmp_buf, BUF_SIZE));
        }
        if (!post.empty()) {
            std::putchar('\n');
        }
        std::fflush(stdout);

        auto res = EvaluaPostfijo(post, ctx);
        if (ctx.buzon().GetHuboError()) {
            std::fprintf(stderr, "Error en ejecución: %s\n", ctx.buzon().GetErrorInfo());
            ctx.buzon().Vacear();
        } else if (res) {
            std::printf("Resultado => %s\n", res->AsString(tmp_buf, BUF_SIZE));
        } else {
            std::fprintf(stderr, __FILE__ ":%d EvaluaPostfijo returned empty\n", __LINE__);
        }
    }

    print_counters_if_needed();
}

static void make_tests(dfd::ExecutionContext& ctx) {
    postfix_test(ctx, "1", "1");
    postfix_test(ctx, "2 + 2", "4");
    postfix_test(ctx, "2.3 + 2.2", "4.5");
    postfix_test(ctx, ".v.", ".V.");
    postfix_test(ctx, ".f.", ".F.");
    postfix_test(ctx, "'hola'", "hola");
    postfix_test(ctx, "'hola' + ' mundo'", "hola mundo");
    postfix_test(ctx, "y(1) + 2.2", "3.2");
    postfix_test(ctx, "(2 + 3) * 2", "10");
    postfix_test(ctx, "(7 - 2) * 2", "10");
    postfix_test(ctx, "7 / 2", "3.5");
    postfix_test(ctx, "3 = 3", ".V.");
    postfix_test(ctx, "3 != 2", ".V.");
}

int main() {
    std::fprintf(stderr, "%s %s " __DATE__ "\n\n", program_name, program_version);
    std::fflush(stderr);

    dfd::Engine engine;
    auto& ctx = engine.context();
    ctx.pila().Apilar(std::make_unique<Tabla>());

    {
        OE_Asignacion x;
        x.NuevaAsignacion("y(1)", "1");
        x.Preprocesar(ctx);
        x.Ejecutar(ctx);
        x.Despreprocesar();
    }

    make_tests(ctx);

#ifdef HAVE_READLINE
    while (true) {
        char* line = readline(">>> ");
        if (!line) {
            break;
        }
        postfix_print(ctx, line);
        std::free(line);
    }
#else
    std::printf(">>> ");
    while (std::cin.getline(buffer, BUF_SIZE)) {
        postfix_print(ctx, buffer);
        std::printf(">>> ");
    }
#endif

    return EXIT_SUCCESS;
}
