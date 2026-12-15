#ifndef FREEDFD_CORE_RUNTIME_VARIABLES_H
#define FREEDFD_CORE_RUNTIME_VARIABLES_H

#include "dfd.h"
#include "numeric.h"
#include "token.h"

class CampoVariable {
    TipoDato Tipo;
    int Dimension;

    struct Cajita {
        Cajita() : Indices(nullptr), DatoReal(0.0), Sig(nullptr) { ContadorCajita++; }
        ~Cajita() { ContadorCajita--; }

        unsigned int* Indices;
        union {
            char* DatoStr;
            dfd::Real DatoReal;
            bool DatoLogico;
        };
        Cajita* Sig;
    }* Inicio;

  public:
    CampoVariable(Token* UnToken, unsigned* Indices, int Dim, const char* Id);
    Token* Leer(unsigned* Indices, int Dim, const char* Id);
    void AsignarValor(Token* UnToken, unsigned* Indices, int Dim, const char* Id);
    ~CampoVariable();
    TipoDato GetTipo() const { return Tipo; }
};

class Variable {
    char* Identificador;
    CampoVariable* Campo;
    TipoDato Tipo;
    bool FP;
    bool FU;
    Variable* VengoDe;
    Variable* PrimerPadre;
    Variable* Sig;

  public:
    Variable(const char* Id, Token* UnToken, Variable* Vengo, unsigned* Indices, int Dim);
    Variable(const char* Id, Variable* Vengo);
    void AsignarValor(Token* UnToken, unsigned* Indices, int Dim);
    Token* Leer(unsigned* Indices, int Dim);

    TipoDato GetTipo() const { return Tipo; }
    bool GetFP() const { return FP; }
    bool GetFU() const { return FU; }
    Variable* GetVengoDe() const { return VengoDe; }
    Variable* GetSig() const { return Sig; }
    Variable* GetPrimerPadre() const { return PrimerPadre; }

    CampoVariable* GetCampo() const { return Campo; }
    void SetCampo(CampoVariable* UnCampo) { Campo = UnCampo; }

    char* GetIdentificador() const { return Identificador; }
    void SetSig(Variable* UnSig) { Sig = UnSig; }
    void SetFP(bool UnFP) { FP = UnFP; }
    void SetFU(bool UnFU) { FU = UnFU; }
    void SetTipo(TipoDato UnTipo) { Tipo = UnTipo; }

    ~Variable();
};

#endif // FREEDFD_CORE_RUNTIME_VARIABLES_H
