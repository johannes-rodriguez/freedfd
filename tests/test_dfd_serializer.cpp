#include "dfd.h"
#include "dfd_serializer.h"
#include "diagrama.h"
#include "errores.h"
#include "execution_context.h"

#include <cassert>
#include <filesystem>
#include <iostream>
#include <sstream>
#include <string>

namespace {

namespace fs = std::filesystem;

void assert_zero_leaks() {
    assert(ContadorToken == 0);
    assert(ContadorTabla == 0);
    assert(ContadorVariable == 0);
    assert(ContadorCampoVariable == 0);
    assert(ContadorCajita == 0);
    assert(ContadorNodoListaExpresiones == 0);
    assert(ContadorVariableVector == 0);
}

std::string to_crlf(const std::string& lf_text) {
    std::string out;
    out.reserve(lf_text.size() + 64);
    for (std::size_t i = 0; i < lf_text.size(); ++i) {
        if (lf_text[i] == '\n' && (i == 0 || lf_text[i - 1] != '\r')) {
            out.push_back('\r');
        }
        out.push_back(lf_text[i]);
    }
    return out;
}

void test_load_and_preprocess_all_examples() {
    const fs::path examples_dir(FREEDFD_EXAMPLES_DIR);
    assert(fs::exists(examples_dir) && fs::is_directory(examples_dir));

    dfd::ExecutionContext ctx;
    int count = 0;
    for (const auto& entry : fs::recursive_directory_iterator(examples_dir)) {
        if (!entry.is_regular_file() || entry.path().extension() != ".dfd") {
            continue;
        }
        ++count;

        dfd::Diagrama diag;
        const auto res = dfd::DfdSerializer::load_from_file(entry.path().string(), diag);
        if (!res.ok) {
            std::cerr << "Fallo al cargar " << entry.path().string() << ": " << res.error_message
                      << '\n';
        }
        assert(res.ok);
        assert(diag.GetNHojas() >= 1);
        assert(diag.GetInicioAlgoritmo() != nullptr);

        // Validar preprocesamiento completo (sintaxis, subprogramas repetidos y llamadas).
        // Nota: prueba.dfd contiene intencionalmente una hoja de subprograma sin nombre.
        const bool es_prueba_invalida = (entry.path().filename() == "prueba.dfd");
        const bool pre_ok = diag.Preprocesar(ctx);
        if (es_prueba_invalida) {
            assert(!pre_ok);
            assert(ctx.buzon().GetHuboError());
            assert(diag.GetNodoConError() != nullptr);
            assert(diag.GetNodoConError()->GetTipo() == SUBPROGRAMA);
            ctx.buzon().Vacear();
        } else {
            if (!pre_ok) {
                std::cerr << "Fallo al preprocesar " << entry.path().string() << ": "
                          << ctx.buzon().GetErrorInfo() << '\n';
            }
            assert(pre_ok);
            diag.Despreprocesar();
            assert(!ctx.buzon().GetHuboError());
        }

        // Round-trip: guardar en LF, recargar desde LF y desde CRLF, y verificar equivalencia
        std::ostringstream saved_lf;
        const auto save_res = dfd::DfdSerializer::save_to_stream(saved_lf, diag);
        assert(save_res.ok);
        const std::string lf_bytes = saved_lf.str();

        dfd::Diagrama reloaded_lf;
        std::istringstream in_lf(lf_bytes);
        assert(dfd::DfdSerializer::load_from_stream(in_lf, reloaded_lf).ok);
        assert(reloaded_lf.GetNHojas() == diag.GetNHojas());
        if (!es_prueba_invalida) {
            assert(reloaded_lf.Preprocesar(ctx));
            reloaded_lf.Despreprocesar();
        }

        std::ostringstream resaved_lf;
        assert(dfd::DfdSerializer::save_to_stream(resaved_lf, reloaded_lf).ok);
        assert(resaved_lf.str() == lf_bytes);

        dfd::Diagrama reloaded_crlf;
        std::istringstream in_crlf(to_crlf(lf_bytes));
        assert(dfd::DfdSerializer::load_from_stream(in_crlf, reloaded_crlf).ok);
        assert(reloaded_crlf.GetNHojas() == diag.GetNHojas());

        std::ostringstream resaved_from_crlf;
        assert(dfd::DfdSerializer::save_to_stream(resaved_from_crlf, reloaded_crlf).ok);
        assert(resaved_from_crlf.str() == lf_bytes);
    }

    assert(count >= 20);
    std::cout << "Cargados, preprocesados y verificados (LF/CRLF round-trip) " << count
              << " diagramas reales .dfd.\n";
}

void test_invalid_and_corrupt_inputs() {
    // 1. Archivo inexistente
    {
        dfd::Diagrama diag;
        const auto res = dfd::DfdSerializer::load_from_file("ruta/inexistente/no_hay.dfd", diag);
        assert(!res.ok);
        assert(!res.error_message.empty());
    }

    // 2. Cabecera mágica inválida
    {
        dfd::Diagrama diag;
        std::istringstream in("NOT A DFD FILE\n1\n1\n1\n");
        const auto res = dfd::DfdSerializer::load_from_stream(in, diag);
        assert(!res.ok);
        assert(!res.error_message.empty());
    }

    // 3. Flujo truncado no destruye un diagrama ya cargado (carga atómica)
    {
        dfd::Diagrama diag;
        const fs::path factorial = fs::path(FREEDFD_EXAMPLES_DIR) / "Recursion" / "Factorial.dfd";
        assert(dfd::DfdSerializer::load_from_file(factorial.string(), diag).ok);
        const std::size_t hojas_previas = diag.GetNHojas();
        assert(hojas_previas == 2);

        std::string truncado = std::string(dfd::kDfdFileMagic) + "\n1\n1\n1\n0\n1\n50\nabc";
        std::istringstream in(truncado);
        const auto res = dfd::DfdSerializer::load_from_stream(in, diag);
        assert(!res.ok);
        assert(diag.GetNHojas() == hojas_previas);
    }

    // 4. Tipo de nodo inválido
    {
        dfd::Diagrama diag;
        std::string invalido = std::string(dfd::kDfdFileMagic) + "\n1\n1\n1\n99\n";
        std::istringstream in(invalido);
        const auto res = dfd::DfdSerializer::load_from_stream(in, diag);
        assert(!res.ok);
    }
}

} // namespace

int main() {
    test_load_and_preprocess_all_examples();
    assert_zero_leaks();

    test_invalid_and_corrupt_inputs();
    assert_zero_leaks();

    std::cout << "Todas las pruebas del serializador .dfd pasaron sin fugas.\n";
    return 0;
}
