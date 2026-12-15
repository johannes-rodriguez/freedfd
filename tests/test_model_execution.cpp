#include "dfd.h"
#include "diagrama.h"
#include "engine.h"
#include "errores.h"
#include "execution_context.h"
#include "mock_io_handler.h"
#include "objetos-ejecucion.h"

#include <cassert>
#include <iostream>
#include <string>

namespace {

using dfd::test::MockIOHandler;

void assert_zero_leaks() {
    assert(ContadorToken == 0);
    assert(ContadorTabla == 0);
    assert(ContadorVariable == 0);
    assert(ContadorCampoVariable == 0);
    assert(ContadorCajita == 0);
    assert(ContadorNodoListaExpresiones == 0);
    assert(ContadorVariableVector == 0);
}

void test_lectura_asignacion_impresion() {
    dfd::Engine engine;
    dfd::Hoja* hoja = engine.diagram().NuevaHoja();

    auto* inicio = hoja->CrearObjeto<OE_Inicio>();
    auto* lectura = hoja->CrearObjeto<OE_Lectura>();
    auto* asig = hoja->CrearObjeto<OE_Asignacion>();
    auto* impr = hoja->CrearObjeto<OE_Impresion>();
    auto* fin = hoja->CrearObjeto<OE_Fin>();

    lectura->SetCadena("a, b");
    asig->AgregarAsignacion("v(1)", "a + b");
    asig->AgregarAsignacion("ok", "v(1) = 7");
    asig->AgregarAsignacion("msg", "'res='");
    impr->SetCadena("msg, v(1), ' ', ok");

    inicio->SetSiguiente(lectura);
    lectura->SetSiguiente(asig);
    asig->SetSiguiente(impr);
    impr->SetSiguiente(fin);

    MockIOHandler io;
    // Primera entrada inválida (expresión no constante), luego -3 y 10 -> suma = 7
    io.inputs = {"x + 1", "-3", "10"};

    assert(engine.run(io));
    assert(io.errors.size() == 1);
    assert(io.outputs.size() == 1);
    assert(io.outputs[0] == "res=7 .V.");
}

void test_decision_si_izquierda() {
    auto run_case = [](bool si_izquierda, const std::string& cond) -> std::string {
        dfd::Engine engine;
        dfd::Hoja* hoja = engine.diagram().NuevaHoja();

        auto* inicio = hoja->CrearObjeto<OE_Inicio>();
        auto* dec = hoja->CrearObjeto<OE_Decision>();
        auto* punto = hoja->CrearObjeto<OE_Punto>();
        auto* rama_izq = hoja->CrearObjeto<OE_Impresion>();
        auto* rama_der = hoja->CrearObjeto<OE_Impresion>();
        auto* fin = hoja->CrearObjeto<OE_Fin>();

        dec->SetCadena(cond);
        dec->SetSiIzquierda(si_izquierda);
        dec->SetPunto(punto);
        rama_izq->SetCadena("'IZQ'");
        rama_der->SetCadena("'DER'");

        inicio->SetSiguiente(dec);
        dec->SetSi(rama_izq);
        dec->SetNo(rama_der);
        rama_izq->SetSiguiente(punto);
        rama_der->SetSiguiente(punto);
        punto->SetSiguiente(fin);

        MockIOHandler io;
        assert(engine.run(io));
        assert(io.outputs.size() == 1);
        return io.outputs[0];
    };

    assert(run_case(true, "2 < 5") == "IZQ");
    assert(run_case(true, "5 < 2") == "DER");
    assert(run_case(false, "2 < 5") == "DER");
    assert(run_case(false, "5 < 2") == "IZQ");
}

void test_ciclo_mientras() {
    dfd::Engine engine;
    dfd::Hoja* hoja = engine.diagram().NuevaHoja();

    auto* inicio = hoja->CrearObjeto<OE_Inicio>();
    auto* init = hoja->CrearObjeto<OE_Asignacion>();
    auto* mq = hoja->CrearObjeto<OE_CicloMientras>();
    auto* cuerpo = hoja->CrearObjeto<OE_Asignacion>();
    auto* cierre = hoja->CrearObjeto<OE_CierreMientras>();
    auto* impr = hoja->CrearObjeto<OE_Impresion>();
    auto* fin = hoja->CrearObjeto<OE_Fin>();

    init->AgregarAsignacion("i", "1");
    init->AgregarAsignacion("suma", "0");
    mq->SetCadena("i <= 10");
    mq->SetCierre(cierre);
    cierre->SetCiclo(mq);
    cuerpo->AgregarAsignacion("suma", "suma + i");
    cuerpo->AgregarAsignacion("i", "i + 1");
    impr->SetCadena("suma");

    inicio->SetSiguiente(init);
    init->SetSiguiente(mq);
    mq->SetSiguiente(cuerpo);
    cuerpo->SetSiguiente(cierre);
    cierre->SetSiguiente(impr);
    impr->SetSiguiente(fin);

    MockIOHandler io;
    assert(engine.run(io));
    assert(io.outputs.size() == 1);
    assert(io.outputs[0] == "55");
}

void test_ciclo_para_positivo_y_negativo() {
    dfd::Engine engine;
    dfd::Hoja* hoja = engine.diagram().NuevaHoja();

    auto* inicio = hoja->CrearObjeto<OE_Inicio>();
    auto* init = hoja->CrearObjeto<OE_Asignacion>();
    auto* para_pos = hoja->CrearObjeto<OE_CicloPara>();
    auto* cuerpo_pos = hoja->CrearObjeto<OE_Asignacion>();
    auto* cierre_pos = hoja->CrearObjeto<OE_CierrePara>();
    auto* para_neg = hoja->CrearObjeto<OE_CicloPara>();
    auto* cuerpo_neg = hoja->CrearObjeto<OE_Asignacion>();
    auto* cierre_neg = hoja->CrearObjeto<OE_CierrePara>();
    auto* impr = hoja->CrearObjeto<OE_Impresion>();
    auto* fin = hoja->CrearObjeto<OE_Fin>();

    init->AgregarAsignacion("s1", "0");
    init->AgregarAsignacion("s2", "0");

    // s1 = 1 + 2 + 3 + 4 + 5 = 15 (incremento por defecto = 1)
    para_pos->SetCadenaId("i");
    para_pos->SetCadenaVInicial("1");
    para_pos->SetCadenaVFinal("5");
    para_pos->SetCierre(cierre_pos);
    cierre_pos->SetCiclo(para_pos);
    cuerpo_pos->AgregarAsignacion("s1", "s1 + i");

    // s2 = 10 + 8 + 6 + 4 + 2 + 0 = 30 (incremento = -2)
    para_neg->SetCadenaId("j");
    para_neg->SetCadenaVInicial("10");
    para_neg->SetCadenaVFinal("0");
    para_neg->SetCadenaIncremento("-2");
    para_neg->SetCierre(cierre_neg);
    cierre_neg->SetCiclo(para_neg);
    cuerpo_neg->AgregarAsignacion("s2", "s2 + j");

    impr->SetCadena("s1, ',', s2");

    inicio->SetSiguiente(init);
    init->SetSiguiente(para_pos);
    para_pos->SetSiguiente(cuerpo_pos);
    cuerpo_pos->SetSiguiente(cierre_pos);
    cierre_pos->SetSiguiente(para_neg);
    para_neg->SetSiguiente(cuerpo_neg);
    cuerpo_neg->SetSiguiente(cierre_neg);
    cierre_neg->SetSiguiente(impr);
    impr->SetSiguiente(fin);

    MockIOHandler io;
    assert(engine.run(io));
    assert(io.outputs.size() == 1);
    assert(io.outputs[0] == "15,30");
}

void test_recursion_factorial_referencia() {
    dfd::Engine engine;

    // Hoja 0: Principal
    dfd::Hoja* main_hoja = engine.diagram().NuevaHoja();
    auto* inicio = main_hoja->CrearObjeto<OE_Inicio>();
    auto* lectura = main_hoja->CrearObjeto<OE_Lectura>();
    auto* llamada = main_hoja->CrearObjeto<OE_Llamada>();
    auto* impr = main_hoja->CrearObjeto<OE_Impresion>();
    auto* fin = main_hoja->CrearObjeto<OE_Fin>();

    lectura->SetCadena("N");
    llamada->SetCadenaNombre("Fact");
    llamada->SetCadenaArgumentos("X, N");
    impr->SetCadena("X");

    inicio->SetSiguiente(lectura);
    lectura->SetSiguiente(llamada);
    llamada->SetSiguiente(impr);
    impr->SetSiguiente(fin);

    // Hoja 1: Subprograma Fact(X, Nivel)
    dfd::Hoja* sub_hoja = engine.diagram().NuevaHoja();
    auto* sub = sub_hoja->CrearObjeto<OE_Subprograma>();
    auto* dec = sub_hoja->CrearObjeto<OE_Decision>();
    auto* punto = sub_hoja->CrearObjeto<OE_Punto>();
    auto* base = sub_hoja->CrearObjeto<OE_Asignacion>();
    auto* rec_call = sub_hoja->CrearObjeto<OE_Llamada>();
    auto* rec_mul = sub_hoja->CrearObjeto<OE_Asignacion>();
    auto* regrese = sub_hoja->CrearObjeto<OE_Regrese>();

    sub->SetCadenaNombre("Fact");
    sub->SetCadenaParametros("X, Nivel");
    dec->SetCadena("Nivel > 0");
    dec->SetSiIzquierda(false); // Igual que Factorial.dfd
    dec->SetPunto(punto);
    base->AgregarAsignacion("X", "1");
    rec_call->SetCadenaNombre("Fact");
    rec_call->SetCadenaArgumentos("Temp, Nivel - 1");
    rec_mul->AgregarAsignacion("X", "Temp * Nivel");

    sub->SetSiguiente(dec);
    dec->SetSi(base);
    base->SetSiguiente(punto);
    dec->SetNo(rec_call);
    rec_call->SetSiguiente(rec_mul);
    rec_mul->SetSiguiente(punto);
    punto->SetSiguiente(regrese);

    MockIOHandler io;
    io.inputs = {"6"};
    assert(engine.run(io));
    assert(io.errors.empty());
    assert(io.outputs.size() == 1);
    assert(io.outputs[0] == "720");
}

void test_recursion_con_ciclo_para() {
    dfd::Engine engine;

    dfd::Hoja* main_hoja = engine.diagram().NuevaHoja();
    auto* inicio = main_hoja->CrearObjeto<OE_Inicio>();
    auto* init = main_hoja->CrearObjeto<OE_Asignacion>();
    auto* call = main_hoja->CrearObjeto<OE_Llamada>();
    auto* impr = main_hoja->CrearObjeto<OE_Impresion>();
    auto* fin = main_hoja->CrearObjeto<OE_Fin>();

    init->AgregarAsignacion("Total", "0");
    call->SetCadenaNombre("Acum");
    call->SetCadenaArgumentos("3, Total");
    impr->SetCadena("Total");

    inicio->SetSiguiente(init);
    init->SetSiguiente(call);
    call->SetSiguiente(impr);
    impr->SetSiguiente(fin);

    dfd::Hoja* sub_hoja = engine.diagram().NuevaHoja();
    auto* sub = sub_hoja->CrearObjeto<OE_Subprograma>();
    auto* dec = sub_hoja->CrearObjeto<OE_Decision>();
    auto* punto = sub_hoja->CrearObjeto<OE_Punto>();
    auto* para = sub_hoja->CrearObjeto<OE_CicloPara>();
    auto* inc = sub_hoja->CrearObjeto<OE_Asignacion>();
    auto* rec = sub_hoja->CrearObjeto<OE_Llamada>();
    auto* cierre = sub_hoja->CrearObjeto<OE_CierrePara>();
    auto* regrese = sub_hoja->CrearObjeto<OE_Regrese>();

    sub->SetCadenaNombre("Acum");
    sub->SetCadenaParametros("N, Total");
    dec->SetCadena("N > 0");
    dec->SetSiIzquierda(true);
    dec->SetPunto(punto);
    para->SetCadenaId("i");
    para->SetCadenaVInicial("1");
    para->SetCadenaVFinal("N");
    para->SetCierre(cierre);
    cierre->SetCiclo(para);
    inc->AgregarAsignacion("Total", "Total + 1");
    rec->SetCadenaNombre("Acum");
    rec->SetCadenaArgumentos("N - 1, Total");

    sub->SetSiguiente(dec);
    dec->SetSi(para);
    dec->SetNo(punto);
    para->SetSiguiente(inc);
    inc->SetSiguiente(rec);
    rec->SetSiguiente(cierre);
    cierre->SetSiguiente(punto);
    punto->SetSiguiente(regrese);

    MockIOHandler io;
    assert(engine.run(io));
    assert(io.outputs.size() == 1);
    assert(io.outputs[0] == "15");
}

void test_validaciones_semanticas_y_stop_usuario() {
    // 1. Subprograma inexistente
    {
        dfd::Engine engine;
        dfd::Hoja* h = engine.diagram().NuevaHoja();
        auto* inicio = h->CrearObjeto<OE_Inicio>();
        auto* call = h->CrearObjeto<OE_Llamada>();
        auto* fin = h->CrearObjeto<OE_Fin>();
        call->SetCadenaNombre("NoExiste");
        inicio->SetSiguiente(call);
        call->SetSiguiente(fin);

        MockIOHandler io;
        assert(!engine.run(io));
        assert(engine.context().buzon().GetHuboError());
        assert(engine.diagram().GetNodoConError() == call);
        assert(!io.errors.empty());
    }

    // 2. Aridad incorrecta (muchos argumentos)
    {
        dfd::Engine engine;
        dfd::Hoja* h0 = engine.diagram().NuevaHoja();
        auto* inicio = h0->CrearObjeto<OE_Inicio>();
        auto* call = h0->CrearObjeto<OE_Llamada>();
        auto* fin = h0->CrearObjeto<OE_Fin>();
        call->SetCadenaNombre("Foo");
        call->SetCadenaArgumentos("1, 2");
        inicio->SetSiguiente(call);
        call->SetSiguiente(fin);

        dfd::Hoja* h1 = engine.diagram().NuevaHoja();
        auto* sub = h1->CrearObjeto<OE_Subprograma>();
        auto* ret = h1->CrearObjeto<OE_Regrese>();
        sub->SetCadenaNombre("foo"); // Case-insensitive
        sub->SetCadenaParametros("a");
        sub->SetSiguiente(ret);

        MockIOHandler io;
        assert(!engine.run(io));
        assert(engine.context().buzon().GetHuboError());
        assert(engine.diagram().GetNodoConError() == call);
    }

    // 3. Subprograma repetido
    {
        dfd::Engine engine;
        dfd::Hoja* h0 = engine.diagram().NuevaHoja();
        auto* inicio = h0->CrearObjeto<OE_Inicio>();
        auto* fin = h0->CrearObjeto<OE_Fin>();
        inicio->SetSiguiente(fin);

        dfd::Hoja* h1 = engine.diagram().NuevaHoja();
        auto* sub1 = h1->CrearObjeto<OE_Subprograma>();
        auto* ret1 = h1->CrearObjeto<OE_Regrese>();
        sub1->SetCadenaNombre("Dup");
        sub1->SetSiguiente(ret1);

        dfd::Hoja* h2 = engine.diagram().NuevaHoja();
        auto* sub2 = h2->CrearObjeto<OE_Subprograma>();
        auto* ret2 = h2->CrearObjeto<OE_Regrese>();
        sub2->SetCadenaNombre("dup");
        sub2->SetSiguiente(ret2);

        MockIOHandler io;
        assert(!engine.run(io));
        assert(engine.context().buzon().GetHuboError());
        assert(engine.diagram().GetNodoConError() == sub1);
    }

    // 4. Detención por usuario desde IOHandler
    {
        dfd::Engine engine;
        dfd::Hoja* h = engine.diagram().NuevaHoja();
        auto* inicio = h->CrearObjeto<OE_Inicio>();
        auto* impr = h->CrearObjeto<OE_Impresion>();
        auto* fin = h->CrearObjeto<OE_Fin>();
        impr->SetCadena("'hola'");
        inicio->SetSiguiente(impr);
        impr->SetSiguiente(fin);

        MockIOHandler io;
        io.allow_output = false;
        assert(!engine.run(io));
        assert(!engine.context().buzon().GetHuboError());
        assert(io.outputs.size() == 1);
    }
}

} // namespace

int main() {
    test_lectura_asignacion_impresion();
    assert_zero_leaks();

    test_decision_si_izquierda();
    assert_zero_leaks();

    test_ciclo_mientras();
    assert_zero_leaks();

    test_ciclo_para_positivo_y_negativo();
    assert_zero_leaks();

    test_recursion_factorial_referencia();
    assert_zero_leaks();

    test_recursion_con_ciclo_para();
    assert_zero_leaks();

    test_validaciones_semanticas_y_stop_usuario();
    assert_zero_leaks();

    std::cout << "Todas las pruebas del modelo de ejecucion pasaron sin fugas.\n";
    return 0;
}
