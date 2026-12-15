#ifndef FREEDFD_CORE_RUNTIME_VARIABLES_H
#define FREEDFD_CORE_RUNTIME_VARIABLES_H

#include "dfd.h"
#include "numeric.h"
#include "token.h"

#include <memory>
#include <optional>
#include <string>
#include <vector>

namespace dfd {
class ExecutionContext;
} // namespace dfd

class CampoVariable {
    TipoDato Tipo;
    int Dimension;

    struct Cajita {
        Cajita() { ContadorCajita++; }
        Cajita(const Cajita& other)
            : Indices(other.Indices), DatoStr(other.DatoStr), DatoReal(other.DatoReal),
              DatoLogico(other.DatoLogico) {
            ContadorCajita++;
        }
        Cajita(Cajita&& other) noexcept
            : Indices(std::move(other.Indices)), DatoStr(std::move(other.DatoStr)),
              DatoReal(other.DatoReal), DatoLogico(other.DatoLogico) {
            ContadorCajita++;
        }
        Cajita& operator=(const Cajita&) = default;
        Cajita& operator=(Cajita&&) noexcept = default;
        ~Cajita() { ContadorCajita--; }

        std::vector<unsigned int> Indices;
        std::string DatoStr;
        dfd::Real DatoReal = 0.0;
        bool DatoLogico = false;
    };

    std::vector<Cajita> Cajitas;

  public:
    CampoVariable(const Token& UnToken, const unsigned int* Indices, int Dim, const char* Id,
                  dfd::ExecutionContext& ctx);
    ~CampoVariable();

    std::optional<Token> Leer(const unsigned int* Indices, int Dim, const char* Id,
                              dfd::ExecutionContext& ctx) const;
    void AsignarValor(const Token& UnToken, const unsigned int* Indices, int Dim, const char* Id,
                      dfd::ExecutionContext& ctx);
    TipoDato GetTipo() const { return Tipo; }
};

class Variable {
    std::string Identificador;
    std::shared_ptr<CampoVariable> Campo;
    TipoDato Tipo = REAL;
    bool FP = false;
    bool FU = false;
    Variable* VengoDe = nullptr;
    Variable* PrimerPadre = nullptr;

  public:
    Variable(const char* Id, const Token& UnToken, Variable* Vengo, const unsigned int* Indices,
             int Dim, dfd::ExecutionContext& ctx);
    Variable(const char* Id, Variable* Vengo);
    ~Variable();

    void AsignarValor(const Token& UnToken, const unsigned int* Indices, int Dim,
                      dfd::ExecutionContext& ctx);
    std::optional<Token> Leer(const unsigned int* Indices, int Dim,
                              dfd::ExecutionContext& ctx) const;

    TipoDato GetTipo() const { return Tipo; }
    bool GetFP() const { return FP; }
    bool GetFU() const { return FU; }
    Variable* GetVengoDe() const { return VengoDe; }
    Variable* GetPrimerPadre() const { return PrimerPadre; }

    const std::shared_ptr<CampoVariable>& GetCampo() const { return Campo; }
    void SetCampo(std::shared_ptr<CampoVariable> UnCampo) { Campo = std::move(UnCampo); }

    const char* GetIdentificador() const { return Identificador.c_str(); }
    void SetFP(bool UnFP) { FP = UnFP; }
    void SetFU(bool UnFU) { FU = UnFU; }
    void SetTipo(TipoDato UnTipo) { Tipo = UnTipo; }
};

#endif // FREEDFD_CORE_RUNTIME_VARIABLES_H
