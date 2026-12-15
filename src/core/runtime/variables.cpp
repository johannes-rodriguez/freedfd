#include "variables.h"

#include "dfd.h"
#include "errores.h"
#include "execution_context.h"
#include "numeric.h"
#include "token.h"

#include <cstddef>

void CampoVariable::AsignarValor(const Token& UnToken, const unsigned int* Indices, int Dim,
                                 const char* Id, dfd::ExecutionContext& ctx) {
    bool valido = true;

    if (UnToken.GetTipoDato() != Tipo) {
        ctx.buzon().SetIdentificadorAsociado(Id);
        ctx.buzon().Error(LOS_TIPOS_NO_COINCIDEN);
        valido = false;
    }
    if (Dim != Dimension) {
        ctx.buzon().SetIdentificadorAsociado(Id);
        if (!Dimension) {
            ctx.buzon().Error(ID_NO_ES_ARREGLO);
        } else {
            ctx.buzon().Error(DIMENSION_NO_VALIDA);
        }
        valido = false;
    }
    if (!valido) {
        return;
    }

    Cajita* asignar_en = nullptr;
    for (auto& cajita : Cajitas) {
        bool es_este = true;
        for (int i = 0; i < Dimension; ++i) {
            if (Indices[i] != cajita.Indices[static_cast<std::size_t>(i)]) {
                es_este = false;
                break;
            }
        }
        if (es_este) {
            asignar_en = &cajita;
            break;
        }
    }

    if (!asignar_en) {
        Cajitas.emplace_back();
        asignar_en = &Cajitas.back();
        if (Dimension > 0) {
            asignar_en->Indices.assign(Indices, Indices + Dimension);
        }
    }

    if (Tipo == STRING) {
        asignar_en->DatoStr = UnToken.GetDatoString();
    } else if (Tipo == REAL) {
        asignar_en->DatoReal = UnToken.GetDatoReal();
    } else {
        asignar_en->DatoLogico = UnToken.GetDatoLogico();
    }
}

CampoVariable::CampoVariable(const Token& UnToken, const unsigned int* Indices, int Dim,
                             const char* Id, dfd::ExecutionContext& ctx)
    : Tipo(UnToken.GetTipoDato()), Dimension(Dim) {
    ContadorCampoVariable++;
    AsignarValor(UnToken, Indices, Dim, Id, ctx);
}

std::optional<Token> CampoVariable::Leer(const unsigned int* Indices, int Dim, const char* Id,
                                         dfd::ExecutionContext& ctx) const {
    if (Dim != Dimension) {
        ctx.buzon().SetIdentificadorAsociado(Id);
        if (Dimension) {
            ctx.buzon().Error(DIMENSION_NO_VALIDA);
        } else {
            ctx.buzon().Error(ID_NO_ES_ARREGLO);
        }
        return std::nullopt;
    }

    const Cajita* leer_de = nullptr;
    if (Indices && Dimension > 0) {
        for (const auto& cajita : Cajitas) {
            bool es_este = true;
            for (int i = 0; i < Dimension; ++i) {
                if (Indices[i] != cajita.Indices[static_cast<std::size_t>(i)]) {
                    es_este = false;
                    break;
                }
            }
            if (es_este) {
                leer_de = &cajita;
                break;
            }
        }
    } else if (!Cajitas.empty()) {
        leer_de = &Cajitas.front();
    }

    if (Tipo == STRING) {
        const std::string valor = leer_de ? leer_de->DatoStr : std::string("\x01 BASURA \x01");
        return Token(valor, OPERANDO, CONSTANTE);
    }
    if (Tipo == REAL) {
        const dfd::Real valor = leer_de ? leer_de->DatoReal : 99999.99999;
        return Token(valor, OPERANDO, CONSTANTE);
    }
    const bool valor = leer_de ? leer_de->DatoLogico : false;
    return Token(valor, OPERANDO, CONSTANTE);
}

CampoVariable::~CampoVariable() {
    ContadorCampoVariable--;
}

Variable::Variable(const char* Id, const Token& UnToken, Variable* Vengo,
                   const unsigned int* Indices, int Dim, dfd::ExecutionContext& ctx)
    : Identificador(Id ? Id : ""), Tipo(UnToken.GetTipoDato()), FP(false), FU(false),
      VengoDe(Vengo), PrimerPadre(Vengo ? Vengo->PrimerPadre : this) {
    ContadorVariable++;
    Campo = std::make_shared<CampoVariable>(UnToken, Indices, Dim, Identificador.c_str(), ctx);
    if (ctx.buzon().GetHuboError()) {
        Campo.reset();
        return;
    }
    FU = true;
}

Variable::Variable(const char* Id, Variable* Vengo)
    : Identificador(Id ? Id : ""), Tipo(REAL), FP(false), FU(false), VengoDe(Vengo),
      PrimerPadre(Vengo ? Vengo->PrimerPadre : this) {
    ContadorVariable++;
}

Variable::~Variable() {
    ContadorVariable--;
}

void Variable::AsignarValor(const Token& UnToken, const unsigned int* Indices, int Dim,
                            dfd::ExecutionContext& ctx) {
    if (FU && Campo) {
        Campo->AsignarValor(UnToken, Indices, Dim, Identificador.c_str(), ctx);
    } else {
        Campo = std::make_shared<CampoVariable>(UnToken, Indices, Dim, Identificador.c_str(), ctx);
        if (ctx.buzon().GetHuboError()) {
            Campo.reset();
            return;
        }
        FU = true;
        Tipo = Campo->GetTipo();
        if (FP) {
            ctx.pila().ActualizarVariables(this);
        }
    }
}

std::optional<Token> Variable::Leer(const unsigned int* Indices, int Dim,
                                    dfd::ExecutionContext& ctx) const {
    if (!FU || !Campo) {
        ctx.buzon().SetIdentificadorAsociado(Identificador.c_str());
        ctx.buzon().Error(VARIABLE_NO_INICIALIZADA);
        return std::nullopt;
    }
    return Campo->Leer(Indices, Dim, Identificador.c_str(), ctx);
}
