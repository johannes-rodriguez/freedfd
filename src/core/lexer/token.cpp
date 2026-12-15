#include "token.h"

#include "dfd-wrappers.h"
#include "dfd.h"
#include "numeric.h"

#include <cassert>
#include <cstddef>
#include <cstdio>
#include <string>

Token::~Token() {
    --ContadorToken;

    if (TipoD == STRING && DatoStr) {
        delete[] DatoStr;
    }
}

Token::Token(const Token& UnToken)
    : TipoD(UnToken.TipoD), TipoT(UnToken.TipoT), Alcance(UnToken.Alcance),
      Almacenamiento(UnToken.Almacenamiento), Pdp(UnToken.Pdp), Pfp(UnToken.Pfp), Sig(nullptr) {
    ++ContadorToken;

    switch (TipoD) {
    case STRING:
        DatoStr = UnToken.DatoStr ? dfd_strdup(UnToken.DatoStr) : nullptr;
        break;
    case REAL:
        DatoReal = UnToken.DatoReal;
        break;
    case LOGICO:
        DatoLogico = UnToken.DatoLogico;
        break;
    default:
        DatoReal = 0.0;
        break;
    }
}

Token& Token::operator=(const Token& UnToken) {
    if (this == &UnToken) {
        return *this;
    }

    if (TipoD == STRING && DatoStr) {
        delete[] DatoStr;
        DatoStr = nullptr;
    }

    TipoD = UnToken.TipoD;
    TipoT = UnToken.TipoT;
    Alcance = UnToken.Alcance;
    Almacenamiento = UnToken.Almacenamiento;
    Pdp = UnToken.Pdp;
    Pfp = UnToken.Pfp;
    Sig = nullptr;

    switch (TipoD) {
    case STRING:
        DatoStr = UnToken.DatoStr ? dfd_strdup(UnToken.DatoStr) : nullptr;
        break;
    case REAL:
        DatoReal = UnToken.DatoReal;
        break;
    case LOGICO:
        DatoLogico = UnToken.DatoLogico;
        break;
    default:
        DatoReal = 0.0;
        break;
    }

    return *this;
}

Token::Token(bool ValorLogico, TipoToken UnTipoToken, TipoAlmacenamiento UnTipoAlmacenamiento)
    : TipoD(LOGICO), TipoT(UnTipoToken), Alcance(UNITARIO), Almacenamiento(UnTipoAlmacenamiento),
      Pdp(0), Pfp(0), DatoLogico(ValorLogico), Sig(nullptr) {
    ++ContadorToken;
}

Token::Token(dfd::Real ValorReal, TipoToken UnTipoToken, TipoAlmacenamiento UnTipoAlmacenamiento)
    : TipoD(REAL), TipoT(UnTipoToken), Alcance(UNITARIO), Almacenamiento(UnTipoAlmacenamiento),
      Pdp(0), Pfp(0), DatoReal(dfd::numeric::normalize_zero(ValorReal)), Sig(nullptr) {
    ++ContadorToken;
}

Token::Token(const char* ValorStr, TipoToken UnTipoToken, TipoAlmacenamiento UnTipoAlmacenamiento,
             int UnPdp, int UnPfp, AlcanceOperador UnAlcance)
    : TipoD(STRING), TipoT(UnTipoToken), Alcance(UnAlcance), Almacenamiento(UnTipoAlmacenamiento),
      Pdp(UnPdp), Pfp(UnPfp), DatoStr(ValorStr ? dfd_strdup(ValorStr) : nullptr), Sig(nullptr) {
    ++ContadorToken;
}

void Token::SetDato(const char* ValorStr) {
    if (TipoD == STRING && DatoStr) {
        delete[] DatoStr;
    }
    TipoD = STRING;
    DatoStr = ValorStr ? dfd_strdup(ValorStr) : nullptr;
}

const char* Token::AsString(char* buff, int buff_size) const {
    if (!buff || buff_size <= 0) {
        return buff;
    }

    switch (TipoD) {
    case REAL: {
        const std::string formatted = dfd::numeric::format_real(DatoReal);
        std::snprintf(buff, static_cast<std::size_t>(buff_size), "%s", formatted.c_str());
        break;
    }
    case STRING:
        std::snprintf(buff, static_cast<std::size_t>(buff_size), "%s", DatoStr ? DatoStr : "");
        break;
    case LOGICO:
        std::snprintf(buff, static_cast<std::size_t>(buff_size), "%s", DatoLogico ? ".V." : ".F.");
        break;
    default:
        assert(false);
        buff[0] = '\0';
        break;
    }

    return buff;
}

void Apila(Token** Inicio, Token* Nuevo) {
    if (!Inicio || !Nuevo) {
        return;
    }
    Nuevo->SetSig(*Inicio);
    *Inicio = Nuevo;
}

Token* Desapila(Token** Inicio) {
    if (!Inicio || !*Inicio) {
        return nullptr;
    }
    Token* Ret = *Inicio;
    *Inicio = (*Inicio)->GetSig();
    Ret->SetSig(nullptr);
    return Ret;
}

void LiberarListaToken(Token* Inicio) {
    while (Inicio) {
        Token* Aux = Inicio;
        Inicio = Inicio->GetSig();
        delete Aux;
    }
}

void BorrarTokenSiEsVariable(Token* UnToken) {
    if (UnToken && UnToken->GetTipoAlmacenamiento() == VARIABLE) {
        delete UnToken;
    }
}
