#include "diagrama.h"

#include "compat.h"
#include "dfd.h"
#include "entorno-ejecucion.h"
#include "errores.h"
#include "execution_context.h"
#include "tabla-simbolos.h"

#include <memory>

namespace dfd {

// -----------------------------------------------------------------------------
// Hoja
// -----------------------------------------------------------------------------

void Hoja::ApilarCiclosPara() {
    for (const auto& nodo : Nodos) {
        if (nodo->GetTipo() == CICLOPARA) {
            static_cast<OE_CicloPara*>(nodo.get())->ApilaPrimeraVez();
        }
    }
}

void Hoja::DesapilarCiclosPara() {
    for (const auto& nodo : Nodos) {
        if (nodo->GetTipo() == CICLOPARA) {
            static_cast<OE_CicloPara*>(nodo.get())->DesapilaPrimeraVez();
        }
    }
}

bool Hoja::Contiene(const ObjetoEjecucion* nodo) const {
    if (!nodo) {
        return false;
    }
    for (const auto& actual : Nodos) {
        if (actual.get() == nodo) {
            return true;
        }
    }
    return false;
}

// -----------------------------------------------------------------------------
// Diagrama
// -----------------------------------------------------------------------------

Hoja* Diagrama::NuevaHoja() {
    Hojas.push_back(std::make_unique<Hoja>());
    return Hojas.back().get();
}

Hoja* Diagrama::GetHoja(std::size_t indice) const {
    if (indice >= Hojas.size()) {
        return nullptr;
    }
    return Hojas[indice].get();
}

ObjetoEjecucion* Diagrama::GetInicioAlgoritmo() const {
    if (Hojas.empty()) {
        return nullptr;
    }
    return Hojas.front()->GetInicio();
}

void Diagrama::Vacear() {
    Hojas.clear();
    NodoConError = nullptr;
}

OE_Subprograma* Diagrama::BuscarSubprograma(const std::string& nombre) const {
    for (std::size_t i = 1; i < Hojas.size(); ++i) {
        ObjetoEjecucion* inicio = Hojas[i]->GetInicio();
        if (inicio && inicio->GetTipo() == SUBPROGRAMA) {
            auto* sub = static_cast<OE_Subprograma*>(inicio);
            if (compat::str_icmp(nombre.c_str(), sub->GetCadenaNombre().c_str()) == 0) {
                return sub;
            }
        }
    }
    return nullptr;
}

bool Diagrama::BuscarSubprogramaRepetido(const std::string& nombre) const {
    int veces = 0;
    for (std::size_t i = 1; i < Hojas.size(); ++i) {
        ObjetoEjecucion* inicio = Hojas[i]->GetInicio();
        if (inicio && inicio->GetTipo() == SUBPROGRAMA) {
            auto* sub = static_cast<OE_Subprograma*>(inicio);
            if (compat::str_icmp(nombre.c_str(), sub->GetCadenaNombre().c_str()) == 0) {
                ++veces;
                if (veces == 2) {
                    return true;
                }
            }
        }
    }
    return false;
}

Hoja* Diagrama::BuscarHoja(const ObjetoEjecucion* nodo) const {
    if (!nodo) {
        return nullptr;
    }
    if (nodo->GetHoja()) {
        return nodo->GetHoja();
    }
    for (const auto& hoja : Hojas) {
        if (hoja->Contiene(nodo)) {
            return hoja.get();
        }
    }
    return nullptr;
}

bool Diagrama::Preprocesar(ExecutionContext& ctx) {
    NodoConError = nullptr;
    ctx.buzon().Vacear();

    // 1. Preprocesar todos los nodos de cada hoja
    for (const auto& hoja : Hojas) {
        for (const auto& nodo : hoja->GetNodos()) {
            nodo->Preprocesar(ctx);
            if (ctx.buzon().GetHuboError()) {
                NodoConError = nodo.get();
                Despreprocesar();
                return false;
            }
        }
    }

    // 2. Validar subprogramas repetidos
    for (const auto& hoja : Hojas) {
        for (const auto& nodo : hoja->GetNodos()) {
            if (nodo->GetTipo() == SUBPROGRAMA) {
                auto* sub = static_cast<OE_Subprograma*>(nodo.get());
                if (BuscarSubprogramaRepetido(sub->GetCadenaNombre())) {
                    ctx.buzon().SetIdentificadorAsociado(sub->GetCadenaNombre().c_str());
                    ctx.buzon().Error(SUBPROGRAMA_REPETIDO);
                    NodoConError = sub;
                    Despreprocesar();
                    return false;
                }
            }
        }
    }

    // 3. Resolver llamadas a subprogramas y validar aridad de argumentos
    for (const auto& hoja : Hojas) {
        for (const auto& nodo : hoja->GetNodos()) {
            if (nodo->GetTipo() == LLAMADA) {
                auto* llamada = static_cast<OE_Llamada*>(nodo.get());
                OE_Subprograma* sub = BuscarSubprograma(llamada->GetCadenaNombre());
                if (!sub) {
                    ctx.buzon().SetIdentificadorAsociado(llamada->GetCadenaNombre().c_str());
                    ctx.buzon().Error(SUBPROGRAMA_NO_EXISTE);
                    NodoConError = llamada;
                    Despreprocesar();
                    return false;
                }

                const int n_param = sub->GetNParametros();
                const int n_arg = llamada->GetNArgumentos();
                if (n_arg != n_param) {
                    ctx.buzon().SetIdentificadorAsociado(llamada->GetCadenaNombre().c_str());
                    ctx.buzon().Error((n_arg > n_param) ? MUCHOS_ARGUMENTOS : POCOS_ARGUMENTOS);
                    NodoConError = llamada;
                    Despreprocesar();
                    return false;
                }

                llamada->SetSubprograma(sub);
            }
        }
    }

    return true;
}

void Diagrama::Despreprocesar() {
    for (const auto& hoja : Hojas) {
        for (const auto& nodo : hoja->GetNodos()) {
            nodo->Despreprocesar();
        }
    }
}

bool Diagrama::Ejecutar(ExecutionContext& ctx, IOHandler& io) {
    ObjetoEjecucion* actual = GetInicioAlgoritmo();
    if (!actual) {
        return false;
    }

    ctx.estado().AngulosEnGrados = AngulosEnGrados;
    if (!Preprocesar(ctx)) {
        io.report_error(ctx.buzon().GetErrorInfo());
        return false;
    }

    ctx.pila().Vacear();
    ctx.pila().Apilar(std::make_unique<Tabla>());
    ctx.estado().Modo = EJECUCION;
    NodoConError = nullptr;

    while (actual && ctx.estado().Modo == EJECUCION && !ctx.buzon().GetHuboError()) {
        ObjetoEjecucion* ejecutado = actual;
        actual = actual->Ejecutar(ctx, &io);
        if (ctx.buzon().GetHuboError()) {
            NodoConError = ejecutado;
            break;
        }
    }

    const bool hubo_error = ctx.buzon().GetHuboError();
    const bool detenido_por_usuario =
        (ctx.estado().Modo != EJECUCION) && !hubo_error && (actual != nullptr);

    ctx.pila().Vacear();
    Despreprocesar();
    ctx.estado().Modo = EDICION;

    if (hubo_error) {
        io.report_error(ctx.buzon().GetErrorInfo());
        return false;
    }

    return !detenido_por_usuario;
}

} // namespace dfd
