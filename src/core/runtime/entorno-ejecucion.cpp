#include "entorno-ejecucion.h"

#include "dfd.h"
#include "errores.h"
#include "execution_context.h"

void PilaDeTablas::Vacear() {
    Tablas.clear();
}

std::optional<Token> PilaDeTablas::Leer(const char* Id, const unsigned int* Indices, int Dim,
                                        dfd::ExecutionContext& ctx) const {
    if (Tablas.empty()) {
        ctx.buzon().SetIdentificadorAsociado(Id);
        ctx.buzon().Error(VARIABLE_NO_EXISTE);
        return std::nullopt;
    }
    return Tablas.back()->Leer(Id, Indices, Dim, ctx);
}

Variable* PilaDeTablas::Buscar(const char* Id, dfd::ExecutionContext& ctx) const {
    if (Tablas.empty()) {
        ctx.buzon().SetIdentificadorAsociado(Id);
        ctx.buzon().Error(VARIABLE_NO_EXISTE);
        return nullptr;
    }
    return Tablas.back()->Buscar(Id);
}

void PilaDeTablas::ActualizarVariables(Variable* Muestra) {
    if (!Muestra) {
        return;
    }
    Variable* primera = Muestra->GetPrimerPadre();
    bool hasta_aqui = false;
    for (auto it = Tablas.rbegin(); it != Tablas.rend() && !hasta_aqui; ++it) {
        for (const auto& var : (*it)->GetVariables()) {
            Variable* v = var.get();
            if (v->GetPrimerPadre() == primera) {
                v->SetFU(true);
                v->SetCampo(Muestra->GetCampo());
                v->SetTipo(Muestra->GetCampo()->GetTipo());
            }
            if (v == primera) {
                hasta_aqui = true;
                break;
            }
        }
    }
}

std::optional<Token> EntornoEjecucion_BuscaSimbolo(const char* symbol, dfd::ExecutionContext& ctx) {
    auto retorno = ctx.pila().Leer(symbol, nullptr, 0, ctx);
    if (!retorno || ctx.buzon().GetHuboError()) {
        return std::nullopt;
    }
    retorno->SetTipoAlmacenamiento(VARIABLE);
    return retorno;
}

std::optional<Token> EntornoEjecucion_BuscaSimbolo(const Token& UnToken,
                                                   dfd::ExecutionContext& ctx) {
    if (UnToken.GetTipoAlmacenamiento() == CONSTANTE) {
        return UnToken;
    }
    return EntornoEjecucion_BuscaSimbolo(UnToken.GetDatoStr(), ctx);
}
