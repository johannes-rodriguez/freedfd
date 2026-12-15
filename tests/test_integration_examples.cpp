#include "dfd.h"
#include "engine.h"
#include "mock_io_handler.h"

#include <cassert>
#include <cmath>
#include <cstdlib>
#include <filesystem>
#include <iostream>
#include <regex>
#include <set>
#include <string>
#include <thread>
#include <vector>

namespace {

namespace fs = std::filesystem;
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

MockIOHandler run_example(const std::string& relative_path,
                          const std::vector<std::string>& inputs = {}) {
    const fs::path full_path = fs::path(FREEDFD_EXAMPLES_DIR) / relative_path;
    dfd::Engine engine;
    const auto load_res = engine.load_file(full_path.string());
    if (!load_res.ok) {
        std::cerr << "Error cargando " << full_path.string() << ": " << load_res.error_message
                  << '\n';
    }
    assert(load_res.ok);

    MockIOHandler io;
    for (const auto& in : inputs) {
        io.inputs.push_back(in);
    }

    const bool ok = engine.run(io);
    if (!ok) {
        std::cerr << "Error ejecutando " << full_path.string();
        if (!io.errors.empty()) {
            std::cerr << ": " << io.errors.back();
        }
        std::cerr << '\n';
    }
    assert(ok);
    assert(io.errors.empty());
    assert(!engine.context().buzon().GetHuboError());
    return io;
}

void test_substring() {
    auto io = run_example("Funciones/substring.dfd");
    assert(io.outputs.size() == 1);
    assert(io.outputs[0] == "Algo");
}

void test_decimal_binario() {
    {
        auto io = run_example("Basicos/Decimal-Binario.dfd", {"13"});
        assert(io.outputs.size() == 1);
        assert(io.outputs[0] == "1101");
    }
    {
        auto io = run_example("Basicos/Decimal-Binario.dfd", {"0"});
        assert(io.outputs.size() == 1);
        assert(io.outputs[0] == "0");
    }
    {
        auto io = run_example("Basicos/Decimal-Binario.dfd", {"-5"});
        assert(io.outputs.size() == 1);
        assert(io.outputs[0] == "No se convierten numeros negativos");
    }
    {
        auto io = run_example("Basicos/Decimal-Binario.dfd", {"255"});
        assert(io.outputs.size() == 1);
        assert(io.outputs[0] == "11111111");
    }
}

void test_factorial() {
    {
        auto io = run_example("Recursion/Factorial.dfd", {"0"});
        assert(io.outputs.size() == 1);
        assert(io.outputs[0] == "1");
    }
    {
        auto io = run_example("Recursion/Factorial.dfd", {"5"});
        assert(io.outputs.size() == 1);
        assert(io.outputs[0] == "120");
    }
    {
        auto io = run_example("Recursion/Factorial.dfd", {"10"});
        assert(io.outputs.size() == 1);
        assert(io.outputs[0] == "3628800");
    }
}

void test_fibonacci1() {
    auto io = run_example("Recursion/Fibonacci1.dfd", {"6"});
    assert(io.outputs.size() == 2);
    assert(io.outputs[1] ==
           "La sumatoria de la serie Fibonacci en sus primeros 6  valores es igual a  :  12.");
}

void test_burbuja() {
    auto io = run_example("Vectores/Burbuja.dfd", {"5", "42", "-7", "15", "0", "3"});
    assert(io.outputs.size() == 8);
    assert(io.outputs[2] == "Elementos ordenados...");
    assert(io.outputs[3] == "-7");
    assert(io.outputs[4] == "0");
    assert(io.outputs[5] == "3");
    assert(io.outputs[6] == "15");
    assert(io.outputs[7] == "42");
}

void test_determinante() {
    {
        auto io = run_example("Matrices/Determinante.dfd",
                              {"3", "1", "2", "3", "0", "4", "5", "1", "0", "6"});
        assert(!io.outputs.empty());
        assert(io.outputs.back() == "Determinante = 22");
    }
    {
        auto io = run_example("Matrices/Determinante.dfd", {"2", "2", "5", "7", "3"});
        assert(!io.outputs.empty());
        assert(io.outputs.back() == "Determinante = -29");
    }
}

void test_ocho_reinas() {
    auto io = run_example("Recursion/8_Reinas.dfd");
    assert(io.outputs.size() == 8);

    std::vector<int> cols(8, 0);
    std::set<int> unique_cols;
    const std::regex line_re(R"(Reina (\d+)\s+Fila: (\d+)\s+Columna: (\d+))");

    for (int i = 0; i < 8; ++i) {
        std::smatch match;
        assert(std::regex_match(io.outputs[static_cast<std::size_t>(i)], match, line_re));
        const int reina = std::stoi(match[1].str());
        const int fila = std::stoi(match[2].str());
        const int col = std::stoi(match[3].str());
        assert(reina == i + 1);
        assert(fila == i + 1);
        assert(col >= 1 && col <= 8);
        cols[static_cast<std::size_t>(i)] = col;
        unique_cols.insert(col);
    }

    assert(cols[0] == 5);
    assert(unique_cols.size() == 8);
    for (int r1 = 0; r1 < 8; ++r1) {
        for (int r2 = r1 + 1; r2 < 8; ++r2) {
            const int dr = r2 - r1;
            const int dc =
                std::abs(cols[static_cast<std::size_t>(r2)] - cols[static_cast<std::size_t>(r1)]);
            assert(dr != dc);
        }
    }
}

void test_torres_de_hanoi() {
    auto io = run_example("Juegos/Torres_de Hanoi.dfd", {"3"});
    assert(io.outputs.size() == 8);
    assert(io.outputs[1] == "Mover disco de 1 hasta 3");
    assert(io.outputs[2] == "Mover disco de 1 hasta 2");
    assert(io.outputs[3] == "Mover disco de 3 hasta 2");
    assert(io.outputs[4] == "Mover disco de 1 hasta 3");
    assert(io.outputs[5] == "Mover disco de 2 hasta 1");
    assert(io.outputs[6] == "Mover disco de 2 hasta 3");
    assert(io.outputs[7] == "Mover disco de 1 hasta 3");
}

void test_raiz_cuadrada() {
    auto io = run_example("Matematicas_Math/Raiz-Square-root.dfd", {"9"});
    assert(io.outputs.size() == 2);
    assert(io.outputs[1].find("==> 3 ,") != std::string::npos);

    auto io_neg = run_example("Matematicas_Math/Raiz-Square-root.dfd", {"-4"});
    assert(io_neg.outputs.size() == 2);
    assert(io_neg.outputs[1].find("negativo") != std::string::npos);
}

void test_concurrent_engines_isolation() {
    // Ejecuta dos diagramas recursivos en paralelo en hilos distintos para verificar
    // ausencia total de estado global mutable compartido.
    MockIOHandler io_fact;
    MockIOHandler io_reinas;

    std::thread t1([&]() { io_fact = run_example("Recursion/Factorial.dfd", {"9"}); });
    std::thread t2([&]() { io_reinas = run_example("Recursion/8_Reinas.dfd"); });
    t1.join();
    t2.join();

    assert(io_fact.outputs.size() == 1);
    assert(io_fact.outputs[0] == "362880");
    assert(io_reinas.outputs.size() == 8);
}

} // namespace

int main() {
    test_substring();
    assert_zero_leaks();

    test_decimal_binario();
    assert_zero_leaks();

    test_factorial();
    assert_zero_leaks();

    test_fibonacci1();
    assert_zero_leaks();

    test_burbuja();
    assert_zero_leaks();

    test_determinante();
    assert_zero_leaks();

    test_ocho_reinas();
    assert_zero_leaks();

    test_torres_de_hanoi();
    assert_zero_leaks();

    test_raiz_cuadrada();
    assert_zero_leaks();

    test_concurrent_engines_isolation();
    assert_zero_leaks();

    std::cout << "Todas las pruebas de integracion y concurrencia (Fase 4) pasaron sin fugas.\n";
    return 0;
}
