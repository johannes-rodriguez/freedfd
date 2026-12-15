#include "operador.h"

#include "compat.h"

#include <cstdlib>

struct NodoFuncion {
    const char* Dato;
    NodoFuncion* Sig;
}* InicioFunciones;

// Con la reestructuración lo único importante acá es el destructor.

class Operadores {
    void Insertar(const char* Str, int UnPdp, int UnPfp, AlcanceOperador UnAlcance);
    void Insertar(const char* Str);

  public:
    Operadores();
    ~Operadores();
};

static Operadores g_registro_operadores;

NodoOperador* InicioOperadores;

NodoOperador::NodoOperador(const char* Nombre, int UnPdp, int UnPfp, AlcanceOperador UnAlcance) {
    Dato = Nombre;
    Pdp = UnPdp;
    Pfp = UnPfp;
    Alcance = UnAlcance;
}

Operadores::Operadores() {
    InicioOperadores = 0;
    InicioFunciones = 0;

    Insertar("^", 80, 81, BINARIO);
    Insertar("SIN", 80, 81, UNITARIO);
    Insertar("COS", 80, 81, UNITARIO);
    Insertar("TAN", 80, 81, UNITARIO);
    Insertar("NOT", 80, 81, UNITARIO);
    Insertar("SINH", 80, 81, UNITARIO);
    Insertar("COSH", 80, 81, UNITARIO);
    Insertar("TANH", 80, 81, UNITARIO);
    Insertar("ASIN", 80, 81, UNITARIO);
    Insertar("ACOS", 80, 81, UNITARIO);
    Insertar("ATAN", 80, 81, UNITARIO);
    Insertar("TRUNC", 80, 81, UNITARIO);
    Insertar("ROUND", 80, 81, UNITARIO);
    Insertar("ABS", 80, 81, UNITARIO);
    Insertar("SQRT", 80, 81, UNITARIO);
    Insertar("RANDOM", 80, 81, UNITARIO);
    Insertar("LEN", 80, 81, UNITARIO);
    Insertar("LN", 80, 81, UNITARIO);
    Insertar("LOG", 80, 81, UNITARIO);
    Insertar("EXP", 80, 81, UNITARIO);
    Insertar("MOD", 70, 70, BINARIO);
    Insertar("*", 70, 70, BINARIO);
    Insertar("/", 70, 70, BINARIO);
    Insertar("+", 60, 60, BINARIO);
    Insertar("-", 60, 60, BINARIO);
    Insertar("<", 50, 50, BINARIO);
    Insertar(">", 50, 50, BINARIO);
    Insertar(">=", 50, 50, BINARIO);
    Insertar("<=", 50, 50, BINARIO);
    Insertar("=", 40, 40, BINARIO);
    Insertar("!=", 40, 40, BINARIO);
    Insertar("AND", 20, 20, BINARIO);
    Insertar("NAND", 20, 20, BINARIO);
    Insertar("OR", 10, 10, BINARIO);
    Insertar("NOR", 20, 20, BINARIO);
    Insertar("XOR", 10, 10, BINARIO);
    Insertar("XNOR", 10, 10, BINARIO);
    Insertar("(", 0, 100, BINARIO);
    Insertar(")", -1, -1, BINARIO);
    Insertar(",", -1, -1, BINARIO);
    Insertar("SUBSTRING");
}

Operadores::~Operadores() {

    NodoOperador* Aux;
    while (InicioOperadores) {
        Aux = InicioOperadores;
        InicioOperadores = InicioOperadores->GetSig();
        delete Aux;
    }
}

NodoOperador* operador_buscar(const char* Operador) {
    for (NodoOperador* Aux = InicioOperadores; Aux; Aux = Aux->GetSig()) {
        if (dfd::compat::str_icmp(Aux->GetDato(), Operador) == 0)
            return Aux;
    }
    return nullptr;
}

bool operador_funcion_buscar(const char* NombreFuncion) {
    for (NodoFuncion* Aux = InicioFunciones; Aux; Aux = Aux->Sig) {
        if (dfd::compat::str_icmp(Aux->Dato, NombreFuncion) == 0)
            return true;
    }
    return false;
}

void Operadores::Insertar(const char* Str, int UnPdp, int UnPfp, AlcanceOperador UnAlcance) {
    NodoOperador* NuevoNodoOperador = new NodoOperador(Str, UnPdp, UnPfp, UnAlcance);
    NuevoNodoOperador->SetSig(InicioOperadores);
    InicioOperadores = NuevoNodoOperador;
}

void Operadores::Insertar(const char* Str) {
    NodoFuncion* Nuevo = new NodoFuncion;
    Nuevo->Dato = Str;
    Nuevo->Sig = InicioFunciones;
    InicioFunciones = Nuevo;
}
