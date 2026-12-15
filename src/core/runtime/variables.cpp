#include "variables.h"

#include "dfd-wrappers.h"
#include "dfd.h"
#include "entorno-ejecucion.h"
#include "errores.h"
#include "numeric.h"
#include "token.h"

#include <cstring>

void CampoVariable::AsignarValor(Token* UnToken, unsigned* Indices, int Dim, const char* Id) {
    bool valido = true;

    if (UnToken->GetTipoDato() != Tipo) {
        Buzon.SetIdentificadorAsociado(Id);
        Buzon.Error(LOS_TIPOS_NO_COINCIDEN);
        valido = false;
    }
    if (Dim != Dimension) {
        Buzon.SetIdentificadorAsociado(Id);
        if (!Dimension) {
            Buzon.Error(ID_NO_ES_ARREGLO);
        } else {
            Buzon.Error(DIMENSION_NO_VALIDA);
        }
        valido = false;
    }
    if (!valido) {
        return;
    }

    Cajita* AsignarEn = Inicio;
    for (; AsignarEn; AsignarEn = AsignarEn->Sig) {
        bool EsEste = true;
        for (int i = 0; i < Dimension; ++i) {
            if (Indices[i] != AsignarEn->Indices[i]) {
                EsEste = false;
                break;
            }
        }
        if (EsEste) {
            break;
        }
    }

    // No se encontró la posición: crear nueva cajita
    if (!AsignarEn) {
        AsignarEn = new Cajita;
        if (Dimension > 0) {
            AsignarEn->Indices = new unsigned int[static_cast<std::size_t>(Dimension)];
            for (int i = 0; i < Dimension; ++i) {
                AsignarEn->Indices[i] = Indices[i];
            }
        }
        AsignarEn->Sig = Inicio;
        Inicio = AsignarEn;

        if (Tipo == STRING) {
            AsignarEn->DatoStr = dfd_strdup(UnToken->GetDatoStr());
        } else if (Tipo == REAL) {
            AsignarEn->DatoReal = UnToken->GetDatoReal();
        } else {
            AsignarEn->DatoLogico = UnToken->GetDatoLogico();
        }
        return;
    }

    // Se asigna en una posición ya existente
    if (Tipo == STRING) {
        delete[] AsignarEn->DatoStr;
        AsignarEn->DatoStr = dfd_strdup(UnToken->GetDatoStr());
    } else if (Tipo == REAL) {
        AsignarEn->DatoReal = UnToken->GetDatoReal();
    } else {
        AsignarEn->DatoLogico = UnToken->GetDatoLogico();
    }
}

CampoVariable::CampoVariable(Token* UnToken, unsigned* Indices, int Dim, const char* Id)
    : Tipo(UnToken->GetTipoDato()), Dimension(Dim), Inicio(nullptr) {
    ContadorCampoVariable++;
    AsignarValor(UnToken, Indices, Dim, Id);
}

Token* CampoVariable::Leer(unsigned* Indices, int Dim, const char* Id) {
    Cajita* LeerDe = Inicio;
    if (Dim != Dimension) {
        Buzon.SetIdentificadorAsociado(Id);
        if (Dimension) {
            Buzon.Error(DIMENSION_NO_VALIDA);
        } else {
            Buzon.Error(ID_NO_ES_ARREGLO);
        }
        return nullptr;
    }

    if (Indices) {
        for (; LeerDe; LeerDe = LeerDe->Sig) {
            bool EsEste = true;
            for (int i = 0; i < Dimension; ++i) {
                if (Indices[i] != LeerDe->Indices[i]) {
                    EsEste = false;
                    break;
                }
            }
            if (EsEste) {
                break;
            }
        }
    }

    Token* Nuevo = nullptr;
    if (Tipo == STRING) {
        const char* CadenaParaToken = LeerDe ? LeerDe->DatoStr : "\x01 BASURA \x01";
        Nuevo = new Token(CadenaParaToken, OPERANDO, CONSTANTE);
    } else if (Tipo == REAL) {
        const dfd::Real RealParaToken = LeerDe ? LeerDe->DatoReal : 99999.99999;
        Nuevo = new Token(RealParaToken, OPERANDO, CONSTANTE);
    } else {
        const bool LogicoParaToken = LeerDe ? LeerDe->DatoLogico : false;
        Nuevo = new Token(LogicoParaToken, OPERANDO, CONSTANTE);
    }

    if (Buzon.GetHuboError()) {
        delete Nuevo;
        return nullptr;
    }
    return Nuevo;
}

CampoVariable::~CampoVariable() {
    ContadorCampoVariable--;

    while (Inicio) {
        Cajita* Aux = Inicio->Sig;
        if (Tipo == STRING && Inicio->DatoStr) {
            delete[] Inicio->DatoStr;
        }
        if (Dimension > 0 && Inicio->Indices) {
            delete[] Inicio->Indices;
        }
        delete Inicio;
        Inicio = Aux;
    }
}

Variable::Variable(const char* Id, Token* UnToken, Variable* Vengo, unsigned* Indices, int Dim)
    : Identificador(dfd_strdup(Id)), Campo(nullptr), Tipo(UnToken->GetTipoDato()), FP(false),
      FU(false), VengoDe(Vengo), PrimerPadre(Vengo ? Vengo->PrimerPadre : this), Sig(nullptr) {
    ContadorVariable++;
    Campo = new CampoVariable(UnToken, Indices, Dim, Id);
    if (Buzon.GetHuboError()) {
        delete Campo;
        Campo = nullptr;
        return;
    }
    FU = true;
}

Variable::Variable(const char* Id, Variable* Vengo)
    : Identificador(dfd_strdup(Id)), Campo(nullptr), Tipo(REAL), FP(false), FU(false),
      VengoDe(Vengo), PrimerPadre(Vengo ? Vengo->PrimerPadre : this), Sig(nullptr) {
    ContadorVariable++;
}

Variable::~Variable() {
    ContadorVariable--;
    delete[] Identificador;
}

void Variable::AsignarValor(Token* UnToken, unsigned* Indices, int Dim) {
    if (FU) {
        Campo->AsignarValor(UnToken, Indices, Dim, Identificador);
    } else {
        Campo = new CampoVariable(UnToken, Indices, Dim, Identificador);
        FU = true;
        Tipo = Campo->GetTipo();
        if (FP) {
            ActualizarVariables(this);
        }
    }
}

Token* Variable::Leer(unsigned* Indices, int Dim) {
    if (!FU) {
        Buzon.SetIdentificadorAsociado(Identificador);
        Buzon.Error(VARIABLE_NO_INICIALIZADA);
        return nullptr;
    }
    return Campo->Leer(Indices, Dim, Identificador);
}
