#include "tabla-simbolos.h"

#include "compat.h"
#include "dfd.h"
#include "errores.h"

Tabla::Tabla() : Inicio(nullptr), Sig(nullptr) {
    ContadorTabla++;
}

Variable* Tabla::Buscar(const char* Id) {
    // TODO: optimizar búsqueda con tabla hash
    Variable* Aux = Inicio;
    while (Aux) {
        if (dfd::compat::str_icmp(Id, Aux->GetIdentificador()) == 0) {
            break;
        }
        Aux = Aux->GetSig();
    }
    return Aux;
}

Token* Tabla::Leer(const char* Id, unsigned* Indices, int Dim) {
    Variable* Aux = Buscar(Id);
    if (!Aux) {
        Buzon.SetIdentificadorAsociado(Id);
        Buzon.Error(VARIABLE_NO_EXISTE);
        return nullptr;
    }
    return Aux->Leer(Indices, Dim);
}

Tabla::~Tabla() {
    ContadorTabla--;
    while (Inicio) {
        Variable* Aux = Inicio;
        Inicio = Inicio->GetSig();
        if (Aux->GetFU() && !Aux->GetFP()) {
            delete Aux->GetCampo();
        }
        delete Aux;
    }
}

Variable* Tabla::Crear(const char* Id, Token* UnToken, Variable* Vengo, unsigned* Indices,
                       int Dim) {
    Variable* NuevaVariable = new Variable(Id, UnToken, Vengo, Indices, Dim);
    if (Buzon.GetHuboError()) {
        delete NuevaVariable;
        return nullptr;
    }
    NuevaVariable->SetSig(Inicio);
    Inicio = NuevaVariable;
    return NuevaVariable;
}

Variable* Tabla::Crear(const char* Id, Variable* Vengo, bool FP) {
    Variable* NuevaVariable = new Variable(Id, Vengo);
    NuevaVariable->SetFP(FP);
    if (Buzon.GetHuboError()) {
        delete NuevaVariable;
        return nullptr;
    }
    NuevaVariable->SetSig(Inicio);
    Inicio = NuevaVariable;
    return NuevaVariable;
}

void Tabla::AsignarValor(const char* Id, Token* UnToken, unsigned* Indices, int Dim) {
    Variable* Aux = Buscar(Id);
    if (!Aux) {
        Crear(Id, UnToken, nullptr, Indices, Dim);
    } else {
        Aux->AsignarValor(UnToken, Indices, Dim);
    }
}
