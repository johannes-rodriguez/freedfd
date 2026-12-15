#ifndef FREEDFD_CORE_LEXER_TOKEN_H
#define FREEDFD_CORE_LEXER_TOKEN_H

#include "dfd.h"
#include "numeric.h"
#include "operador.h"

class Token {
    TipoDato TipoD;
    TipoToken TipoT;

    AlcanceOperador Alcance;
    TipoAlmacenamiento Almacenamiento;

    // Con estas prioridades se define la precedencia de los operadores
    int Pdp; // Prioridad dentro de la pila
    int Pfp; // Prioridad fuera de la pila

    union {
        dfd::Real DatoReal;
        char* DatoStr;
        bool DatoLogico;
    };
    Token* Sig;

  public:
    ~Token();

    Token(bool ValorLogico, TipoToken UnTipoToken, TipoAlmacenamiento UnTipoAlmacenamiento);
    Token(dfd::Real ValorReal, TipoToken UnTipoToken, TipoAlmacenamiento UnTipoAlmacenamiento);
    Token(const char* ValorStr, TipoToken UnTipoToken, TipoAlmacenamiento UnTipoAlmacenamiento,
          int Pdp = 0, int Pfp = 0, AlcanceOperador UnAlcance = UNITARIO);
    Token(const Token& UnToken);
    Token& operator=(const Token& UnToken);

    bool GetDatoLogico() const { return DatoLogico; }
    char* GetDatoStr() const { return DatoStr; }
    dfd::Real GetDatoReal() const { return DatoReal; }
    char* GetOperador() const { return DatoStr; }
    TipoDato GetTipoDato() const { return TipoD; }
    TipoToken GetTipoToken() const { return TipoT; }
    TipoAlmacenamiento GetTipoAlmacenamiento() const { return Almacenamiento; }
    AlcanceOperador GetAlcanceOperador() const { return Alcance; }
    Token* GetSig() const { return Sig; }
    int GetPfp() const { return Pfp; }
    int GetPdp() const { return Pdp; }

    void SetPdp(int UnPdp) { Pdp = UnPdp; }
    void SetPfp(int UnPfp) { Pfp = UnPfp; }
    void SetDato(const char* ValorStr);
    void SetDato(bool ValorLogico) { DatoLogico = ValorLogico; }
    void SetDato(dfd::Real ValorReal) { DatoReal = ValorReal; }
    void SetTipoAlmacenamiento(TipoAlmacenamiento UnTipo) { Almacenamiento = UnTipo; }
    void SetAlcanceOperador(AlcanceOperador UnAlcance) { Alcance = UnAlcance; }
    void SetSig(Token* UnSig) { Sig = UnSig; }

    /* Retorna la representación en texto del token */
    const char* AsString(char* buff, int buff_size) const;
};

/* Funciones auxiliares para el manejo de Tokens */
void Apila(Token** Inicio, Token* Nuevo);
Token* Desapila(Token** Inicio);
void LiberarListaToken(Token* Inicio);
void BorrarTokenSiEsVariable(Token* UnToken);

#endif // FREEDFD_CORE_LEXER_TOKEN_H
