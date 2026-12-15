#ifndef FREEDFD_CORE_LEXER_TOKEN_H
#define FREEDFD_CORE_LEXER_TOKEN_H

#include "dfd.h"
#include "numeric.h"
#include "operador.h"

#include <string>
#include <vector>

class Token {
    TipoDato TipoD = REAL;
    TipoToken TipoT = OPERANDO;

    AlcanceOperador Alcance = UNITARIO;
    TipoAlmacenamiento Almacenamiento = CONSTANTE;

    // Con estas prioridades se define la precedencia de los operadores
    int Pdp = 0; // Prioridad dentro de la pila
    int Pfp = 0; // Prioridad fuera de la pila

    dfd::Real DatoReal = 0.0;
    std::string DatoStr;
    bool DatoLogico = false;

  public:
    ~Token();

    Token(bool ValorLogico, TipoToken UnTipoToken, TipoAlmacenamiento UnTipoAlmacenamiento);
    Token(dfd::Real ValorReal, TipoToken UnTipoToken, TipoAlmacenamiento UnTipoAlmacenamiento);
    Token(const char* ValorStr, TipoToken UnTipoToken, TipoAlmacenamiento UnTipoAlmacenamiento,
          int Pdp = 0, int Pfp = 0, AlcanceOperador UnAlcance = UNITARIO);
    Token(std::string ValorStr, TipoToken UnTipoToken, TipoAlmacenamiento UnTipoAlmacenamiento,
          int Pdp = 0, int Pfp = 0, AlcanceOperador UnAlcance = UNITARIO);
    Token(const Token& UnToken);
    Token(Token&& UnToken) noexcept;
    Token& operator=(const Token& UnToken) = default;
    Token& operator=(Token&& UnToken) noexcept = default;

    bool GetDatoLogico() const { return DatoLogico; }
    const char* GetDatoStr() const { return DatoStr.c_str(); }
    const std::string& GetDatoString() const { return DatoStr; }
    dfd::Real GetDatoReal() const { return DatoReal; }
    const char* GetOperador() const { return DatoStr.c_str(); }
    TipoDato GetTipoDato() const { return TipoD; }
    TipoToken GetTipoToken() const { return TipoT; }
    TipoAlmacenamiento GetTipoAlmacenamiento() const { return Almacenamiento; }
    AlcanceOperador GetAlcanceOperador() const { return Alcance; }
    int GetPfp() const { return Pfp; }
    int GetPdp() const { return Pdp; }

    void SetPdp(int UnPdp) { Pdp = UnPdp; }
    void SetPfp(int UnPfp) { Pfp = UnPfp; }
    void SetDato(const char* ValorStr);
    void SetDato(std::string ValorStr);
    void SetDato(bool ValorLogico) {
        TipoD = LOGICO;
        DatoLogico = ValorLogico;
    }
    void SetDato(dfd::Real ValorReal) {
        TipoD = REAL;
        DatoReal = dfd::numeric::normalize_zero(ValorReal);
    }
    void SetTipoAlmacenamiento(TipoAlmacenamiento UnTipo) { Almacenamiento = UnTipo; }
    void SetAlcanceOperador(AlcanceOperador UnAlcance) { Alcance = UnAlcance; }

    /* Retorna la representación en texto del token */
    std::string AsStdString() const;
    const char* AsString(char* buff, int buff_size) const;
};

namespace dfd {
using TokenList = std::vector<Token>;
} // namespace dfd

#endif // FREEDFD_CORE_LEXER_TOKEN_H
