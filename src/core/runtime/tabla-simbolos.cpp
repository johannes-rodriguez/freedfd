#include "tabla-simbolos.h"

#include "compat.h"
#include "dfd.h"
#include "errores.h"
#include "execution_context.h"

Tabla::Tabla() {
    ContadorTabla++;
}

Tabla::~Tabla() {
    ContadorTabla--;
}

Variable* Tabla::Buscar(const char* Id) const {
    if (!Id) {
        return nullptr;
    }
    for (const auto& var : Variables) {
        if (dfd::compat::str_icmp(Id, var->GetIdentificador()) == 0) {
            return var.get();
        }
    }
    return nullptr;
}

std::optional<Token> Tabla::Leer(const char* Id, const unsigned int* Indices, int Dim,
                                 dfd::ExecutionContext& ctx) const {
    Variable* aux = Buscar(Id);
    if (!aux) {
        ctx.buzon().SetIdentificadorAsociado(Id);
        ctx.buzon().Error(VARIABLE_NO_EXISTE);
        return std::nullopt;
    }
    return aux->Leer(Indices, Dim, ctx);
}

Variable* Tabla::Crear(const char* Id, const Token& UnToken, Variable* Vengo,
                       const unsigned int* Indices, int Dim, dfd::ExecutionContext& ctx) {
    auto nueva = std::make_unique<Variable>(Id, UnToken, Vengo, Indices, Dim, ctx);
    if (ctx.buzon().GetHuboError()) {
        return nullptr;
    }
    Variable* raw = nueva.get();
    Variables.push_back(std::move(nueva));
    return raw;
}

Variable* Tabla::Crear(const char* Id, Variable* Vengo, bool FP, dfd::ExecutionContext& ctx) {
    auto nueva = std::make_unique<Variable>(Id, Vengo);
    nueva->SetFP(FP);
    if (ctx.buzon().GetHuboError()) {
        return nullptr;
    }
    Variable* raw = nueva.get();
    Variables.push_back(std::move(nueva));
    return raw;
}

void Tabla::AsignarValor(const char* Id, const Token& UnToken, const unsigned int* Indices, int Dim,
                         dfd::ExecutionContext& ctx) {
    Variable* aux = Buscar(Id);
    if (!aux) {
        Crear(Id, UnToken, nullptr, Indices, Dim, ctx);
    } else {
        aux->AsignarValor(UnToken, Indices, Dim, ctx);
    }
}
