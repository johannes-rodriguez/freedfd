#include "token.h"

#include "dfd.h"
#include "numeric.h"

#include <cassert>
#include <cstddef>
#include <cstdio>
#include <utility>

Token::~Token() {
    --ContadorToken;
}

Token::Token(const Token& UnToken)
    : TipoD(UnToken.TipoD), TipoT(UnToken.TipoT), Alcance(UnToken.Alcance),
      Almacenamiento(UnToken.Almacenamiento), Pdp(UnToken.Pdp), Pfp(UnToken.Pfp),
      DatoReal(UnToken.DatoReal), DatoStr(UnToken.DatoStr), DatoLogico(UnToken.DatoLogico) {
    ++ContadorToken;
}

Token::Token(Token&& UnToken) noexcept
    : TipoD(UnToken.TipoD), TipoT(UnToken.TipoT), Alcance(UnToken.Alcance),
      Almacenamiento(UnToken.Almacenamiento), Pdp(UnToken.Pdp), Pfp(UnToken.Pfp),
      DatoReal(UnToken.DatoReal), DatoStr(std::move(UnToken.DatoStr)),
      DatoLogico(UnToken.DatoLogico) {
    ++ContadorToken;
}

Token::Token(bool ValorLogico, TipoToken UnTipoToken, TipoAlmacenamiento UnTipoAlmacenamiento)
    : TipoD(LOGICO), TipoT(UnTipoToken), Alcance(UNITARIO), Almacenamiento(UnTipoAlmacenamiento),
      Pdp(0), Pfp(0), DatoReal(0.0), DatoLogico(ValorLogico) {
    ++ContadorToken;
}

Token::Token(dfd::Real ValorReal, TipoToken UnTipoToken, TipoAlmacenamiento UnTipoAlmacenamiento)
    : TipoD(REAL), TipoT(UnTipoToken), Alcance(UNITARIO), Almacenamiento(UnTipoAlmacenamiento),
      Pdp(0), Pfp(0), DatoReal(dfd::numeric::normalize_zero(ValorReal)), DatoLogico(false) {
    ++ContadorToken;
}

Token::Token(const char* ValorStr, TipoToken UnTipoToken, TipoAlmacenamiento UnTipoAlmacenamiento,
             int UnPdp, int UnPfp, AlcanceOperador UnAlcance)
    : TipoD(STRING), TipoT(UnTipoToken), Alcance(UnAlcance), Almacenamiento(UnTipoAlmacenamiento),
      Pdp(UnPdp), Pfp(UnPfp), DatoReal(0.0), DatoStr(ValorStr ? ValorStr : ""), DatoLogico(false) {
    ++ContadorToken;
}

Token::Token(std::string ValorStr, TipoToken UnTipoToken, TipoAlmacenamiento UnTipoAlmacenamiento,
             int UnPdp, int UnPfp, AlcanceOperador UnAlcance)
    : TipoD(STRING), TipoT(UnTipoToken), Alcance(UnAlcance), Almacenamiento(UnTipoAlmacenamiento),
      Pdp(UnPdp), Pfp(UnPfp), DatoReal(0.0), DatoStr(std::move(ValorStr)), DatoLogico(false) {
    ++ContadorToken;
}

void Token::SetDato(const char* ValorStr) {
    TipoD = STRING;
    DatoStr = ValorStr ? ValorStr : "";
}

void Token::SetDato(std::string ValorStr) {
    TipoD = STRING;
    DatoStr = std::move(ValorStr);
}

std::string Token::AsStdString() const {
    switch (TipoD) {
    case REAL:
        return dfd::numeric::format_real(DatoReal);
    case STRING:
        return DatoStr;
    case LOGICO:
        return DatoLogico ? ".V." : ".F.";
    default:
        assert(false);
        return {};
    }
}

const char* Token::AsString(char* buff, int buff_size) const {
    if (!buff || buff_size <= 0) {
        return buff;
    }
    const std::string formatted = AsStdString();
    std::snprintf(buff, static_cast<std::size_t>(buff_size), "%s", formatted.c_str());
    return buff;
}
