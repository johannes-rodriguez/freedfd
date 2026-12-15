/*
 * Operaciones aritméticas, trigonométricas, lógicas y de cadenas del motor FreeDFD.
 * Todas las operaciones numéricas usan IEEE 754 binary64 (dfd::Real).
 */

#include "funcion.h"

#include "dfd.h"
#include "entorno-ejecucion.h"
#include "errores.h"
#include "numeric.h"
#include "token.h"

#include <cmath>
#include <cstddef>
#include <cstdlib>
#include <cstring>

static bool ReportarEstadoMatematico(dfd::numeric::MathStatus status) {
    switch (status) {
    case dfd::numeric::MathStatus::Ok:
        return false;
    case dfd::numeric::MathStatus::Overflow:
        Buzon.Error(DESBORDAMIENTO);
        return true;
    case dfd::numeric::MathStatus::Underflow:
        Buzon.Error(DESBORDAMIENTO_NEGATIVO);
        return true;
    case dfd::numeric::MathStatus::DivisionByZero:
        Buzon.Error(DIVISION_POR_CERO);
        return true;
    case dfd::numeric::MathStatus::DomainError:
    default:
        Buzon.Error(LLAMADO_DE_FUNCION_NO_VALIDO);
        return true;
    }
}

static bool NoEsReal(Token* UnToken) {
    if (UnToken->GetTipoDato() != REAL) {
        Buzon.Error(OPERADOR_ILEGAL);
        return true;
    }
    return false;
}

static bool NoEsLogico(Token* UnToken) {
    if (UnToken->GetTipoDato() != LOGICO) {
        Buzon.Error(OPERADOR_LOGICO_ILEGAL);
        return true;
    }
    return false;
}

static bool NoEsString(Token* UnToken) {
    if (UnToken->GetTipoDato() != STRING) {
        Buzon.Error(OPERADOR_ILEGAL);
        return true;
    }
    return false;
}

template <class TIPO> static Token* ConsigueToken(TIPO Valor) {
    return new Token(Valor, OPERANDO, CONSTANTE);
}

template <typename Fn> static void AplicarUnariaReal(Token** Pila, Fn fn) {
    Token* Operando = EntornoEjecucion_BuscaSimbolo(*Pila);
    if (Buzon.GetHuboError()) {
        return;
    }
    if (NoEsReal(Operando)) {
        BorrarTokenSiEsVariable(Operando);
        return;
    }

    const dfd::Real entrada = static_cast<dfd::Real>(Operando->GetDatoReal());
    BorrarTokenSiEsVariable(Operando);

    dfd::Real resultado = 0.0;
    if (ReportarEstadoMatematico(fn(entrada, resultado))) {
        return;
    }

    Token* TokenRetorno = ConsigueToken(resultado);
    delete Desapila(Pila);
    Apila(Pila, TokenRetorno);
}

// ============================================================================
// Funciones unarias
// ============================================================================

void MenosUnitario(Token** Pila) {
    AplicarUnariaReal(Pila, [](dfd::Real x, dfd::Real& out) {
        out = dfd::numeric::normalize_zero(-x);
        return dfd::numeric::MathStatus::Ok;
    });
}

void Seno(Token** Pila) {
    AplicarUnariaReal(Pila, [](dfd::Real x, dfd::Real& out) {
        return dfd::numeric::sin_val(x, Estado.AngulosEnGrados, out);
    });
}

void Coseno(Token** Pila) {
    AplicarUnariaReal(Pila, [](dfd::Real x, dfd::Real& out) {
        return dfd::numeric::cos_val(x, Estado.AngulosEnGrados, out);
    });
}

void Tangente(Token** Pila) {
    AplicarUnariaReal(Pila, [](dfd::Real x, dfd::Real& out) {
        return dfd::numeric::tan_val(x, Estado.AngulosEnGrados, out);
    });
}

void SenoHiperbolico(Token** Pila) {
    AplicarUnariaReal(Pila, dfd::numeric::sinh_val);
}

void CosenoHiperbolico(Token** Pila) {
    AplicarUnariaReal(Pila, dfd::numeric::cosh_val);
}

void TangenteHiperbolica(Token** Pila) {
    AplicarUnariaReal(Pila, dfd::numeric::tanh_val);
}

void ArcoSeno(Token** Pila) {
    AplicarUnariaReal(Pila, [](dfd::Real x, dfd::Real& out) {
        return dfd::numeric::asin_val(x, Estado.AngulosEnGrados, out);
    });
}

void ArcoCoseno(Token** Pila) {
    AplicarUnariaReal(Pila, [](dfd::Real x, dfd::Real& out) {
        return dfd::numeric::acos_val(x, Estado.AngulosEnGrados, out);
    });
}

void ArcoTangente(Token** Pila) {
    AplicarUnariaReal(Pila, [](dfd::Real x, dfd::Real& out) {
        return dfd::numeric::atan_val(x, Estado.AngulosEnGrados, out);
    });
}

void Exp(Token** Pila) {
    AplicarUnariaReal(Pila, dfd::numeric::exp_val);
}

void Log(Token** Pila) {
    AplicarUnariaReal(Pila, dfd::numeric::log10_val);
}

void Ln(Token** Pila) {
    AplicarUnariaReal(Pila, dfd::numeric::ln_val);
}

void Trunc(Token** Pila) {
    AplicarUnariaReal(Pila, [](dfd::Real x, dfd::Real& out) {
        out = dfd::numeric::normalize_zero(std::trunc(x));
        return dfd::numeric::MathStatus::Ok;
    });
}

void Round(Token** Pila) {
    AplicarUnariaReal(Pila, [](dfd::Real x, dfd::Real& out) {
        out = dfd::numeric::normalize_zero(std::round(x));
        return dfd::numeric::MathStatus::Ok;
    });
}

void Abs(Token** Pila) {
    AplicarUnariaReal(Pila, [](dfd::Real x, dfd::Real& out) {
        out = dfd::numeric::normalize_zero(std::fabs(x));
        return dfd::numeric::MathStatus::Ok;
    });
}

void Sqrt(Token** Pila) {
    AplicarUnariaReal(Pila, dfd::numeric::sqrt_val);
}

void Random(Token** Pila) {
    AplicarUnariaReal(Pila, [](dfd::Real dominio, dfd::Real& out) {
        if (!std::isfinite(dominio) || dominio <= 0.0) {
            return dfd::numeric::MathStatus::DomainError;
        }
        dfd::Real aleatorio = static_cast<dfd::Real>(std::rand());
        if (dominio > static_cast<dfd::Real>(RAND_MAX)) {
            aleatorio *= dominio / static_cast<dfd::Real>(RAND_MAX);
        }
        out = dfd::numeric::normalize_zero(std::ceil(std::fmod(aleatorio, dominio)));
        return dfd::numeric::MathStatus::Ok;
    });
}

void Not(Token** Pila) {
    Token* Operando = EntornoEjecucion_BuscaSimbolo(*Pila);
    if (Buzon.GetHuboError()) {
        return;
    }
    if (NoEsLogico(Operando)) {
        BorrarTokenSiEsVariable(Operando);
        return;
    }
    const bool ValorRetorno = !Operando->GetDatoLogico();
    BorrarTokenSiEsVariable(Operando);

    Token* TokenRetorno = ConsigueToken(ValorRetorno);
    delete Desapila(Pila);
    Apila(Pila, TokenRetorno);
}

void Len(Token** Pila) {
    Token* Operando = EntornoEjecucion_BuscaSimbolo(*Pila);
    if (Buzon.GetHuboError()) {
        return;
    }
    if (NoEsString(Operando)) {
        BorrarTokenSiEsVariable(Operando);
        return;
    }
    const dfd::Real ValorRetorno = static_cast<dfd::Real>(std::strlen(Operando->GetDatoStr()));
    BorrarTokenSiEsVariable(Operando);

    Token* TokenRetorno = ConsigueToken(ValorRetorno);
    delete Desapila(Pila);
    Apila(Pila, TokenRetorno);
}

// ============================================================================
// Operadores relacionales
// ============================================================================

void Relacion(Token** Pila, int Caso) {
    Token* Op2 = EntornoEjecucion_BuscaSimbolo(*Pila);
    if (Buzon.GetHuboError()) {
        return;
    }
    Token* Op1 = EntornoEjecucion_BuscaSimbolo((*Pila)->GetSig());
    if (Buzon.GetHuboError()) {
        BorrarTokenSiEsVariable(Op2);
        return;
    }
    if (Op1->GetTipoDato() != Op2->GetTipoDato()) {
        BorrarTokenSiEsVariable(Op2);
        BorrarTokenSiEsVariable(Op1);
        Buzon.Error(LOS_TIPOS_NO_COINCIDEN);
        return;
    }

    const TipoDato Tipo = Op1->GetTipoDato();
    bool Respuesta = false;

    switch (Caso) {
    case 1:
    case 4:
        switch (Tipo) {
        case REAL:
            Respuesta = (Op1->GetDatoReal() < Op2->GetDatoReal());
            break;
        case STRING:
            Respuesta = (std::strcmp(Op1->GetDatoStr(), Op2->GetDatoStr()) < 0);
            break;
        default:
            Buzon.Error(OPERADOR_LOGICO_ILEGAL);
            break;
        }
        break;

    case 2:
    case 3:
        switch (Tipo) {
        case REAL:
            Respuesta = (Op1->GetDatoReal() > Op2->GetDatoReal());
            break;
        case STRING:
            Respuesta = (std::strcmp(Op1->GetDatoStr(), Op2->GetDatoStr()) > 0);
            break;
        default:
            Buzon.Error(OPERADOR_LOGICO_ILEGAL);
            break;
        }
        break;

    case 5:
    case 6:
        switch (Tipo) {
        case REAL:
            Respuesta = (Op1->GetDatoReal() == Op2->GetDatoReal());
            break;
        case STRING:
            Respuesta = (std::strcmp(Op1->GetDatoStr(), Op2->GetDatoStr()) == 0);
            break;
        case LOGICO:
            Respuesta = (Op1->GetDatoLogico() == Op2->GetDatoLogico());
            break;
        }
        break;

    default:
        Buzon.Error(ERROR_INDEFINIDO);
        break;
    }

    BorrarTokenSiEsVariable(Op1);
    BorrarTokenSiEsVariable(Op2);
    if (Buzon.GetHuboError()) {
        return;
    }

    if (Caso == 3 || Caso == 4 || Caso == 6) {
        Respuesta = !Respuesta;
    }

    Token* TokenRetorno = ConsigueToken(Respuesta);
    delete Desapila(Pila);
    delete Desapila(Pila);
    Apila(Pila, TokenRetorno);
}

void Menor(Token** Pila) {
    Relacion(Pila, 1);
}

void Mayor(Token** Pila) {
    Relacion(Pila, 2);
}

void MenorIgual(Token** Pila) {
    Relacion(Pila, 3);
}

void MayorIgual(Token** Pila) {
    Relacion(Pila, 4);
}

void Igual(Token** Pila) {
    Relacion(Pila, 5);
}

void NoIgual(Token** Pila) {
    Relacion(Pila, 6);
}

// ============================================================================
// Operadores lógicos binarios
// ============================================================================

void LogicosBinarios(Token** Pila, int Caso) {
    Token* Operando2 = EntornoEjecucion_BuscaSimbolo(*Pila);
    if (Buzon.GetHuboError()) {
        return;
    }
    Token* Operando1 = EntornoEjecucion_BuscaSimbolo((*Pila)->GetSig());
    if (Buzon.GetHuboError()) {
        BorrarTokenSiEsVariable(Operando2);
        return;
    }
    if (NoEsLogico(Operando1) || NoEsLogico(Operando2)) {
        BorrarTokenSiEsVariable(Operando2);
        BorrarTokenSiEsVariable(Operando1);
        return;
    }

    const bool Op2 = Operando2->GetDatoLogico();
    const bool Op1 = Operando1->GetDatoLogico();
    BorrarTokenSiEsVariable(Operando2);
    BorrarTokenSiEsVariable(Operando1);

    bool Respuesta = false;
    switch (Caso) {
    case 1:
    case 2:
        Respuesta = (Op1 && Op2);
        break;
    case 3:
    case 4:
        Respuesta = (Op1 || Op2);
        break;
    case 5:
    case 6:
        Respuesta = ((Op1 || Op2) && !(Op1 && Op2));
        break;
    default:
        Buzon.Error(ERROR_INDEFINIDO);
        return;
    }

    if (Caso % 2 == 0) {
        Respuesta = !Respuesta;
    }

    Token* TokenRetorno = ConsigueToken(Respuesta);
    delete Desapila(Pila);
    delete Desapila(Pila);
    Apila(Pila, TokenRetorno);
}

void And(Token** Pila) {
    LogicosBinarios(Pila, 1);
}

void Nand(Token** Pila) {
    LogicosBinarios(Pila, 2);
}

void Or(Token** Pila) {
    LogicosBinarios(Pila, 3);
}

void Nor(Token** Pila) {
    LogicosBinarios(Pila, 4);
}

void Xor(Token** Pila) {
    LogicosBinarios(Pila, 5);
}

void Xnor(Token** Pila) {
    LogicosBinarios(Pila, 6);
}

// ============================================================================
// Operadores aritméticos y de cadena
// ============================================================================

void Sumar(Token** Pila) {
    Token* Op2 = EntornoEjecucion_BuscaSimbolo(*Pila);
    if (Buzon.GetHuboError()) {
        return;
    }
    Token* Op1 = EntornoEjecucion_BuscaSimbolo((*Pila)->GetSig());
    if (Buzon.GetHuboError()) {
        BorrarTokenSiEsVariable(Op2);
        return;
    }
    if (Op1->GetTipoDato() != Op2->GetTipoDato()) {
        BorrarTokenSiEsVariable(Op2);
        BorrarTokenSiEsVariable(Op1);
        Buzon.Error(LOS_TIPOS_NO_COINCIDEN);
        return;
    }

    const TipoDato Tipo = Op1->GetTipoDato();
    Token* TokenRetorno = nullptr;

    switch (Tipo) {
    case REAL: {
        const dfd::Real a = static_cast<dfd::Real>(Op1->GetDatoReal());
        const dfd::Real b = static_cast<dfd::Real>(Op2->GetDatoReal());
        BorrarTokenSiEsVariable(Op1);
        BorrarTokenSiEsVariable(Op2);

        dfd::Real resultado = 0.0;
        if (ReportarEstadoMatematico(dfd::numeric::add(a, b, resultado))) {
            return;
        }
        TokenRetorno = ConsigueToken(resultado);
        break;
    }
    case STRING: {
        const std::size_t longitud =
            std::strlen(Op1->GetDatoStr()) + std::strlen(Op2->GetDatoStr()) + 1;
        char* Temp = new char[longitud];
        std::strcpy(Temp, Op1->GetDatoStr());
        std::strcat(Temp, Op2->GetDatoStr());

        BorrarTokenSiEsVariable(Op1);
        BorrarTokenSiEsVariable(Op2);

        TokenRetorno = ConsigueToken(Temp);
        delete[] Temp;
        break;
    }
    default:
        BorrarTokenSiEsVariable(Op1);
        BorrarTokenSiEsVariable(Op2);
        Buzon.Error(OPERADOR_LOGICO_ILEGAL);
        return;
    }

    delete Desapila(Pila);
    delete Desapila(Pila);
    Apila(Pila, TokenRetorno);
}

void NumericosBinarios(Token** Pila, int Caso) {
    Token* Operando2 = EntornoEjecucion_BuscaSimbolo(*Pila);
    if (Buzon.GetHuboError()) {
        return;
    }
    Token* Operando1 = EntornoEjecucion_BuscaSimbolo((*Pila)->GetSig());
    if (Buzon.GetHuboError()) {
        BorrarTokenSiEsVariable(Operando2);
        return;
    }
    if (NoEsReal(Operando1) || NoEsReal(Operando2)) {
        BorrarTokenSiEsVariable(Operando1);
        BorrarTokenSiEsVariable(Operando2);
        return;
    }

    const dfd::Real op1 = static_cast<dfd::Real>(Operando1->GetDatoReal());
    const dfd::Real op2 = static_cast<dfd::Real>(Operando2->GetDatoReal());
    BorrarTokenSiEsVariable(Operando1);
    BorrarTokenSiEsVariable(Operando2);

    dfd::Real resultado = 0.0;
    dfd::numeric::MathStatus st = dfd::numeric::MathStatus::Ok;
    switch (Caso) {
    case 1:
        st = dfd::numeric::sub(op1, op2, resultado);
        break;
    case 2:
        st = dfd::numeric::mul(op1, op2, resultado);
        break;
    case 3:
        st = dfd::numeric::div(op1, op2, resultado);
        break;
    case 4:
        st = dfd::numeric::mod(op1, op2, resultado);
        break;
    case 5:
        st = dfd::numeric::pow(op1, op2, resultado);
        break;
    default:
        st = dfd::numeric::MathStatus::DomainError;
        break;
    }

    if (ReportarEstadoMatematico(st)) {
        return;
    }

    Token* TokenRetorno = ConsigueToken(resultado);
    delete Desapila(Pila);
    delete Desapila(Pila);
    Apila(Pila, TokenRetorno);
}

void Restar(Token** Pila) {
    NumericosBinarios(Pila, 1);
}

void Multiplicar(Token** Pila) {
    NumericosBinarios(Pila, 2);
}

void Dividir(Token** Pila) {
    NumericosBinarios(Pila, 3);
}

void Modulo(Token** Pila) {
    NumericosBinarios(Pila, 4);
}

void Elevar(Token** Pila) {
    NumericosBinarios(Pila, 5);
}

void Substring(Token** Pila, int NArgumentos) {
    Token* YoRecorro = *Pila;

    if (NArgumentos != 3) {
        Buzon.SetIdentificadorAsociado("SUBSTRING");
        if (NArgumentos > 3) {
            Buzon.Error(MUCHOS_ARGUMENTOS);
        } else {
            Buzon.Error(POCOS_ARGUMENTOS);
        }
        return;
    }

    Token* TokHasta = EntornoEjecucion_BuscaSimbolo(YoRecorro);
    if (Buzon.GetHuboError()) {
        return;
    }
    YoRecorro = YoRecorro->GetSig();

    Token* TokInicio = EntornoEjecucion_BuscaSimbolo(YoRecorro);
    if (Buzon.GetHuboError()) {
        BorrarTokenSiEsVariable(TokHasta);
        return;
    }
    YoRecorro = YoRecorro->GetSig();

    Token* TokCadena = EntornoEjecucion_BuscaSimbolo(YoRecorro);
    if (Buzon.GetHuboError()) {
        BorrarTokenSiEsVariable(TokInicio);
        BorrarTokenSiEsVariable(TokHasta);
        return;
    }

    int Error = 0;

    if (TokCadena->GetTipoDato() != STRING) {
        Error = 2;
    }
    if (TokInicio->GetTipoDato() != REAL && !Error) {
        Error = 2;
    } else if (!Error) {
        const dfd::Real ValorReal = static_cast<dfd::Real>(TokInicio->GetDatoReal());
        if (!std::isfinite(ValorReal) || ValorReal < 1.0 || ValorReal > 32000.0 ||
            std::trunc(ValorReal) != ValorReal) {
            Error = 1;
        }
    }
    if (TokHasta->GetTipoDato() != REAL && !Error) {
        Error = 2;
    } else if (!Error) {
        const dfd::Real ValorReal = static_cast<dfd::Real>(TokHasta->GetDatoReal());
        if (!std::isfinite(ValorReal) || ValorReal < 0.0 || ValorReal > 32000.0 ||
            std::trunc(ValorReal) != ValorReal) {
            Error = 1;
        }
    }

    if (Error) {
        Buzon.SetIdentificadorAsociado("SUBSTRING");
        if (Error == 2) {
            Buzon.Error(OPERADOR_ILEGAL);
        } else {
            Buzon.Error(LLAMADO_DE_FUNCION_NO_VALIDO);
        }
        BorrarTokenSiEsVariable(TokCadena);
        BorrarTokenSiEsVariable(TokInicio);
        BorrarTokenSiEsVariable(TokHasta);
        return;
    }

    const char* Cadena = TokCadena->GetDatoStr();
    const int Hasta = static_cast<int>(TokHasta->GetDatoReal());
    const int Inicio = static_cast<int>(TokInicio->GetDatoReal());
    BorrarTokenSiEsVariable(TokInicio);
    BorrarTokenSiEsVariable(TokHasta);

    const int Largo = static_cast<int>(std::strlen(Cadena));
    int NAux = 0;
    char* Aux = new char[static_cast<std::size_t>(Largo) + 1];

    for (int Cont = Inicio - 1; (Cont < Inicio + Hasta - 1) && (Cont < Largo); ++Cont) {
        Aux[NAux++] = Cadena[Cont];
    }
    Aux[NAux] = '\0';

    Token* TokenRetorno = new Token(Aux, OPERANDO, CONSTANTE);
    delete[] Aux;

    BorrarTokenSiEsVariable(TokCadena);
    for (int i = 0; i < 4; ++i) {
        delete Desapila(Pila);
    }
    Apila(Pila, TokenRetorno);
}
