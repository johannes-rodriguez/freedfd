#include "objetos-ejecucion.h"

#include "diagrama.h"
#include "entorno-ejecucion.h"
#include "errores.h"
#include "evaluacion.h"
#include "execution_context.h"
#include "messages.h"
#include "numeric.h"
#include "tabla-simbolos.h"
#include "tokeniza.h"

#include <cctype>
#include <cstddef>
#include <memory>
#include <optional>

namespace {

bool es_solo_espacios(const std::string& texto) {
    for (char c : texto) {
        if (!std::isspace(static_cast<unsigned char>(c))) {
            return false;
        }
    }
    return true;
}

std::optional<Token> leer_constante_desde_io(dfd::ExecutionContext& ctx, dfd::IOHandler* io,
                                             bool& detenido) {
    detenido = false;
    if (!io) {
        detenido = true;
        return std::nullopt;
    }

    while (true) {
        std::string entrada;
        if (!io->read_input(entrada)) {
            detenido = true;
            return std::nullopt;
        }

        dfd::TokenList t = GetPostfijo(entrada.c_str(), ctx);
        if (t.empty() || ctx.buzon().GetHuboError()) {
            ctx.buzon().Vacear();
            io->report_error(TXT_DIALOG_ADD_CONSTANT);
            continue;
        }

        if (t.front().GetTipoAlmacenamiento() != CONSTANTE) {
            io->report_error(TXT_DIALOG_ADD_CONSTANT);
            continue;
        }

        if (t.size() > 1) {
            const Token& aux = t[1];
            const char* op = aux.GetDatoStr();
            const bool es_signo_unitario = (t.size() == 2) && (aux.GetTipoToken() == OPERADOR) &&
                                           (op != nullptr) &&
                                           ((op[0] == '-' || op[0] == '+') && op[1] == '\0');
            if (!es_signo_unitario) {
                io->report_error(TXT_DIALOG_ADD_CONSTANT);
                continue;
            }
        }

        auto resultado = EvaluaPostfijo(t, ctx);
        if (!resultado || ctx.buzon().GetHuboError()) {
            ctx.buzon().Vacear();
            io->report_error(TXT_DIALOG_EVALUATION_ERROR);
            continue;
        }

        return resultado;
    }
}

} // namespace

// -----------------------------------------------------------------------------
// OE_Inicio / OE_Fin / OE_Punto
// -----------------------------------------------------------------------------

ObjetoEjecucion* OE_Inicio::Ejecutar(dfd::ExecutionContext& /*ctx*/, dfd::IOHandler* /*io*/) {
    return Siguiente;
}

ObjetoEjecucion* OE_Fin::Ejecutar(dfd::ExecutionContext& /*ctx*/, dfd::IOHandler* /*io*/) {
    return nullptr;
}

ObjetoEjecucion* OE_Punto::Ejecutar(dfd::ExecutionContext& /*ctx*/, dfd::IOHandler* /*io*/) {
    return Siguiente;
}

// -----------------------------------------------------------------------------
// OE_Impresion
// -----------------------------------------------------------------------------

OE_Impresion::~OE_Impresion() {
    Despreprocesar();
}

void OE_Impresion::Preprocesar(dfd::ExecutionContext& ctx) {
    Lista.Vacear();
    if (Cadena.empty()) {
        ctx.buzon().Error(ILEGAL_COMA_O_CADENA_VACIA);
        return;
    }
    Lista.GetListaExpresiones(Cadena.c_str(), ctx);
}

void OE_Impresion::Despreprocesar() {
    Lista.Vacear();
}

ObjetoEjecucion* OE_Impresion::Ejecutar(dfd::ExecutionContext& ctx, dfd::IOHandler* io) {
    Lista.Reset();
    const int cuantos = Lista.GetNItems();
    std::string salida;

    for (int i = 0; i < cuantos; ++i) {
        auto valor = EvaluaPostfijo(Lista.Itera(), ctx);
        if (ctx.buzon().GetHuboError() || !valor) {
            return nullptr;
        }
        salida += valor->AsStdString();
    }

    if (cuantos > 0) {
        if (!io || !io->write_output(salida)) {
            ctx.estado().Modo = DEPURACION;
            return this;
        }
    }

    return Siguiente;
}

// -----------------------------------------------------------------------------
// OE_Lectura
// -----------------------------------------------------------------------------

OE_Lectura::~OE_Lectura() {
    Despreprocesar();
}

void OE_Lectura::Preprocesar(dfd::ExecutionContext& ctx) {
    Destinos.clear();
    if (Cadena.empty()) {
        ctx.buzon().Error(ILEGAL_COMA_O_CADENA_VACIA);
        return;
    }

    int parent = 0;
    bool en_cadena = false;
    std::size_t inicio = 0;
    const std::size_t largo = Cadena.size();

    for (std::size_t i = 0; i <= largo; ++i) {
        const char ch = (i < largo) ? Cadena[i] : '\0';
        if (ch == '\'' && i < largo) {
            en_cadena = !en_cadena;
        } else if (ch == '(' && !en_cadena) {
            ++parent;
        } else if (ch == ')' && !en_cadena) {
            --parent;
        } else if (ch == '\0' || (ch == ',' && parent == 0 && !en_cadena)) {
            const std::string segmento = Cadena.substr(inicio, i - inicio);
            VariableVector var;
            var.AlmacenaVector(segmento.c_str(), ctx);
            if (ctx.buzon().GetHuboError()) {
                return;
            }
            Destinos.push_back(std::move(var));
            inicio = i + 1;
        }
    }
}

void OE_Lectura::Despreprocesar() {
    Destinos.clear();
}

ObjetoEjecucion* OE_Lectura::Ejecutar(dfd::ExecutionContext& ctx, dfd::IOHandler* io) {
    for (auto& dest : Destinos) {
        dest.EvaluaIndices(ctx);
        if (ctx.buzon().GetHuboError()) {
            return nullptr;
        }

        bool detenido = false;
        auto entrada = leer_constante_desde_io(ctx, io, detenido);
        if (detenido || !entrada) {
            ctx.estado().Modo = DEPURACION;
            return this;
        }

        ctx.pila().AsignarValor(dest.GetIdentificador(), *entrada, dest.GetVectorIndices(),
                                dest.GetLista().GetNItems(), ctx);
        if (ctx.buzon().GetHuboError()) {
            return nullptr;
        }
    }

    return Siguiente;
}

// -----------------------------------------------------------------------------
// OE_Asignacion
// -----------------------------------------------------------------------------

OE_Asignacion::~OE_Asignacion() {
    Despreprocesar();
}

void OE_Asignacion::AgregarAsignacion(std::string destino, std::string fuente) {
    Asignaciones.emplace_back(std::move(destino), std::move(fuente));
}

void OE_Asignacion::LimpiarAsignaciones() {
    Despreprocesar();
    Asignaciones.clear();
}

void OE_Asignacion::NuevaAsignacion(const char* destino, const char* fuente) {
    LimpiarAsignaciones();
    AgregarAsignacion(destino ? std::string(destino) : std::string(),
                      fuente ? std::string(fuente) : std::string());
}

const char* OE_Asignacion::GetDestino() const {
    return Asignaciones.empty() ? nullptr : Asignaciones.front().first.c_str();
}

const char* OE_Asignacion::GetFuente() const {
    return Asignaciones.empty() ? nullptr : Asignaciones.front().second.c_str();
}

void OE_Asignacion::Preprocesar(dfd::ExecutionContext& ctx) {
    Despreprocesar();
    if (Asignaciones.empty()) {
        ctx.buzon().Error(ILEGAL_COMA_O_CADENA_VACIA);
        return;
    }

    for (const auto& par : Asignaciones) {
        VariableVector dest;
        dest.AlmacenaVector(par.first.c_str(), ctx);
        if (ctx.buzon().GetHuboError()) {
            return;
        }
        Destinos.push_back(std::move(dest));

        dfd::TokenList temp = GetPostfijo(par.second.c_str(), ctx);
        if (ctx.buzon().GetHuboError()) {
            return;
        }
        if (temp.empty()) {
            ctx.buzon().Error(ILEGAL_COMA_O_CADENA_VACIA);
            return;
        }
        Fuentes.Insertar(std::move(temp));
    }
}

void OE_Asignacion::Despreprocesar() {
    Destinos.clear();
    Fuentes.Vacear();
}

ObjetoEjecucion* OE_Asignacion::Ejecutar(dfd::ExecutionContext& ctx, dfd::IOHandler* /*io*/) {
    Fuentes.Reset();
    for (auto& dest : Destinos) {
        dest.EvaluaIndices(ctx);
        if (ctx.buzon().GetHuboError()) {
            return nullptr;
        }

        auto valor = EvaluaPostfijo(Fuentes.Itera(), ctx);
        if (ctx.buzon().GetHuboError() || !valor) {
            return nullptr;
        }

        ctx.pila().AsignarValor(dest.GetIdentificador(), *valor, dest.GetVectorIndices(),
                                dest.GetLista().GetNItems(), ctx);
        if (ctx.buzon().GetHuboError()) {
            return nullptr;
        }
    }
    return Siguiente;
}

// -----------------------------------------------------------------------------
// OE_Decision
// -----------------------------------------------------------------------------

OE_Decision::~OE_Decision() {
    Despreprocesar();
}

void OE_Decision::Preprocesar(dfd::ExecutionContext& ctx) {
    Despreprocesar();
    if (Cadena.empty()) {
        ctx.buzon().Error(ILEGAL_COMA_O_CADENA_VACIA);
        return;
    }
    Expresion = GetPostfijo(Cadena.c_str(), ctx);
    if (ctx.buzon().GetHuboError()) {
        Expresion.clear();
        return;
    }
    if (Expresion.empty()) {
        ctx.buzon().Error(ILEGAL_COMA_O_CADENA_VACIA);
    }
}

void OE_Decision::Despreprocesar() {
    Expresion.clear();
}

ObjetoEjecucion* OE_Decision::Ejecutar(dfd::ExecutionContext& ctx, dfd::IOHandler* /*io*/) {
    auto res = EvaluaPostfijo(Expresion, ctx);
    if (ctx.buzon().GetHuboError() || !res) {
        return nullptr;
    }
    if (res->GetTipoDato() != LOGICO) {
        ctx.buzon().Error(TIPO_DEBE_SER_LOGICO);
        return nullptr;
    }
    const bool condicion = res->GetDatoLogico();

    if (SiIzquierda) {
        return condicion ? Si : No;
    }
    return condicion ? No : Si;
}

// -----------------------------------------------------------------------------
// OE_CicloPara / OE_CierrePara
// -----------------------------------------------------------------------------

OE_CicloPara::~OE_CicloPara() {
    Despreprocesar();
}

void OE_CicloPara::ApilaPrimeraVez() {
    PilaPrimeraVez.push_back(true);
}

void OE_CicloPara::DesapilaPrimeraVez() {
    if (!PilaPrimeraVez.empty()) {
        PilaPrimeraVez.pop_back();
    }
}

void OE_CicloPara::Preprocesar(dfd::ExecutionContext& ctx) {
    Despreprocesar();

    Contador.AlmacenaVector(CadenaId.c_str(), ctx);
    ApilaPrimeraVez();
    if (ctx.buzon().GetHuboError()) {
        return;
    }

    VInicial = GetPostfijo(CadenaVInicial.c_str(), ctx);
    if (ctx.buzon().GetHuboError()) {
        VInicial.clear();
        return;
    }
    if (VInicial.empty()) {
        ctx.buzon().Error(VINICIAL_CONTADOR);
        return;
    }

    VFinal = GetPostfijo(CadenaVFinal.c_str(), ctx);
    if (ctx.buzon().GetHuboError()) {
        VFinal.clear();
        return;
    }
    if (VFinal.empty()) {
        ctx.buzon().Error(VFINAL_CONTADOR);
        return;
    }

    dfd::TokenList t = GetPostfijo(CadenaIncremento.c_str(), ctx);
    if (ctx.buzon().GetHuboError()) {
        return;
    }
    if (t.empty()) {
        Incremento = 1.0;
        return;
    }

    if (t.size() > 1) {
        const Token& aux = t[1];
        const char* op = aux.GetDatoStr();
        const bool es_signo_unitario = (t.size() == 2) && (aux.GetTipoToken() == OPERADOR) &&
                                       (op != nullptr) &&
                                       ((op[0] == '-' || op[0] == '+') && op[1] == '\0');
        if (!es_signo_unitario) {
            ctx.buzon().Error(INCREMENTO_CONSTANTE);
            return;
        }
    }

    if (t.front().GetTipoAlmacenamiento() != CONSTANTE || t.front().GetTipoDato() != REAL) {
        ctx.buzon().Error(INCREMENTO_CONSTANTE);
        return;
    }

    auto evaluado = EvaluaPostfijo(t, ctx);
    if (ctx.buzon().GetHuboError() || !evaluado) {
        return;
    }
    Incremento = evaluado->GetDatoReal();
}

void OE_CicloPara::Despreprocesar() {
    PilaPrimeraVez.clear();
    VInicial.clear();
    VFinal.clear();
    Contador.Vacear();
    Incremento = 1.0;
}

ObjetoEjecucion* OE_CicloPara::Ejecutar(dfd::ExecutionContext& ctx, dfd::IOHandler* /*io*/) {
    if (PilaPrimeraVez.empty()) {
        PilaPrimeraVez.push_back(true);
    }

    if (PilaPrimeraVez.back()) {
        Contador.EvaluaIndices(ctx);
        if (ctx.buzon().GetHuboError()) {
            return nullptr;
        }
        auto t = EvaluaPostfijo(VInicial, ctx);
        if (ctx.buzon().GetHuboError() || !t) {
            return nullptr;
        }
        if (t->GetTipoDato() != REAL) {
            ctx.buzon().Error(CONTADOR_REAL);
            return nullptr;
        }

        ctx.pila().AsignarValor(Contador.GetIdentificador(), *t, Contador.GetVectorIndices(),
                                Contador.GetLista().GetNItems(), ctx);
        if (ctx.buzon().GetHuboError()) {
            return nullptr;
        }
        PilaPrimeraVez.back() = false;
    }

    auto t_final = EvaluaPostfijo(VFinal, ctx);
    if (ctx.buzon().GetHuboError() || !t_final) {
        return nullptr;
    }
    if (t_final->GetTipoDato() != REAL) {
        ctx.buzon().Error(LIMITE_REAL);
        return nullptr;
    }
    const dfd::Real valor_final = t_final->GetDatoReal();

    Contador.EvaluaIndices(ctx);
    if (ctx.buzon().GetHuboError()) {
        return nullptr;
    }
    auto t_var = ctx.pila().Leer(Contador.GetIdentificador(), Contador.GetVectorIndices(),
                                 Contador.GetLista().GetNItems(), ctx);
    if (ctx.buzon().GetHuboError() || !t_var) {
        return nullptr;
    }
    if (t_var->GetTipoDato() != REAL) {
        ctx.buzon().Error(CONTADOR_REAL);
        return nullptr;
    }
    const dfd::Real valor_variable = t_var->GetDatoReal();

    if (Incremento < 0.0) {
        if (valor_variable < valor_final) {
            PilaPrimeraVez.back() = true;
            return Cierre ? Cierre->GetSiguiente() : nullptr;
        }
        return Siguiente;
    }

    if (valor_variable > valor_final) {
        PilaPrimeraVez.back() = true;
        return Cierre ? Cierre->GetSiguiente() : nullptr;
    }
    return Siguiente;
}

void OE_CicloPara::Incrementar(dfd::ExecutionContext& ctx) {
    Contador.EvaluaIndices(ctx);
    if (ctx.buzon().GetHuboError()) {
        return;
    }

    auto t = ctx.pila().Leer(Contador.GetIdentificador(), Contador.GetVectorIndices(),
                             Contador.GetLista().GetNItems(), ctx);
    if (ctx.buzon().GetHuboError() || !t) {
        return;
    }
    if (t->GetTipoDato() != REAL) {
        ctx.buzon().Error(CONTADOR_REAL);
        return;
    }
    const dfd::Real valor_actual = t->GetDatoReal();

    dfd::Real valor_nuevo = 0.0;
    const auto status = dfd::numeric::add(valor_actual, Incremento, valor_nuevo);
    if (status == dfd::numeric::MathStatus::Overflow) {
        ctx.buzon().Error(DESBORDAMIENTO);
        return;
    }
    if (status == dfd::numeric::MathStatus::Underflow) {
        ctx.buzon().Error(DESBORDAMIENTO_NEGATIVO);
        return;
    }
    if (status != dfd::numeric::MathStatus::Ok) {
        ctx.buzon().Error(ERROR_INDEFINIDO);
        return;
    }

    Token nuevo_token(valor_nuevo, OPERANDO, CONSTANTE);
    Contador.EvaluaIndices(ctx);
    if (ctx.buzon().GetHuboError()) {
        return;
    }
    ctx.pila().AsignarValor(Contador.GetIdentificador(), nuevo_token, Contador.GetVectorIndices(),
                            Contador.GetLista().GetNItems(), ctx);
}

ObjetoEjecucion* OE_CierrePara::Ejecutar(dfd::ExecutionContext& ctx, dfd::IOHandler* /*io*/) {
    if (!Ciclo) {
        return nullptr;
    }
    Ciclo->Incrementar(ctx);
    if (ctx.buzon().GetHuboError()) {
        return nullptr;
    }
    return Ciclo;
}

// -----------------------------------------------------------------------------
// OE_CicloMientras / OE_CierreMientras
// -----------------------------------------------------------------------------

OE_CicloMientras::~OE_CicloMientras() {
    Despreprocesar();
}

void OE_CicloMientras::Preprocesar(dfd::ExecutionContext& ctx) {
    Despreprocesar();
    if (Cadena.empty()) {
        ctx.buzon().Error(ILEGAL_COMA_O_CADENA_VACIA);
        return;
    }
    Condicion = GetPostfijo(Cadena.c_str(), ctx);
    if (ctx.buzon().GetHuboError()) {
        Condicion.clear();
        return;
    }
    if (Condicion.empty()) {
        ctx.buzon().Error(ILEGAL_COMA_O_CADENA_VACIA);
    }
}

void OE_CicloMientras::Despreprocesar() {
    Condicion.clear();
}

ObjetoEjecucion* OE_CicloMientras::Ejecutar(dfd::ExecutionContext& ctx, dfd::IOHandler* /*io*/) {
    auto t = EvaluaPostfijo(Condicion, ctx);
    if (ctx.buzon().GetHuboError() || !t) {
        return nullptr;
    }
    if (t->GetTipoDato() != LOGICO) {
        ctx.buzon().Error(TIPO_DEBE_SER_LOGICO);
        return nullptr;
    }
    const bool valor_condicion = t->GetDatoLogico();

    if (valor_condicion) {
        return Siguiente;
    }
    return Cierre ? Cierre->GetSiguiente() : nullptr;
}

ObjetoEjecucion* OE_CierreMientras::Ejecutar(dfd::ExecutionContext& /*ctx*/,
                                             dfd::IOHandler* /*io*/) {
    return Ciclo;
}

// -----------------------------------------------------------------------------
// OE_Subprograma / OE_Regrese / OE_Llamada
// -----------------------------------------------------------------------------

OE_Subprograma::~OE_Subprograma() {
    Despreprocesar();
}

void OE_Subprograma::Preprocesar(dfd::ExecutionContext& ctx) {
    Despreprocesar();

    if (CadenaNombre.empty()) {
        ctx.buzon().Error(ILEGAL_NOMBRE_SUBPROGRAMA);
        return;
    }
    dfd::TokenList t = GetPostfijo(CadenaNombre.c_str(), ctx);
    if (ctx.buzon().GetHuboError()) {
        return;
    }
    if (t.empty() || t.size() != 1 || t.front().GetTipoAlmacenamiento() == CONSTANTE) {
        ctx.buzon().Error(ILEGAL_NOMBRE_SUBPROGRAMA);
        return;
    }
    CadenaNombre = t.front().GetDatoString();

    if (es_solo_espacios(CadenaParametros)) {
        return;
    }

    Parametros.GetListaExpresiones(CadenaParametros.c_str(), ctx);
    if (ctx.buzon().GetHuboError()) {
        return;
    }
    Parametros.OE_SubPrograma_RevisarParametros(ctx);
}

void OE_Subprograma::Despreprocesar() {
    Parametros.Vacear();
}

ObjetoEjecucion* OE_Subprograma::Ejecutar(dfd::ExecutionContext& /*ctx*/, dfd::IOHandler* /*io*/) {
    return Siguiente;
}

ObjetoEjecucion* OE_Regrese::Ejecutar(dfd::ExecutionContext& ctx, dfd::IOHandler* /*io*/) {
    Tabla* tope = ctx.pila().GetTope();
    if (!tope) {
        return nullptr;
    }
    ObjetoEjecucion* retorno = tope->GetRetorno();
    if (retorno && retorno->GetHoja()) {
        retorno->GetHoja()->DesapilarCiclosPara();
    }
    ctx.pila().Desapilar();
    return retorno;
}

OE_Llamada::~OE_Llamada() {
    Despreprocesar();
}

void OE_Llamada::Preprocesar(dfd::ExecutionContext& ctx) {
    Despreprocesar();

    if (CadenaNombre.empty()) {
        ctx.buzon().Error(ILEGAL_NOMBRE_SUBPROGRAMA);
        return;
    }
    dfd::TokenList t = GetPostfijo(CadenaNombre.c_str(), ctx);
    if (ctx.buzon().GetHuboError()) {
        return;
    }
    if (t.empty() || t.size() != 1 || t.front().GetTipoAlmacenamiento() == CONSTANTE) {
        ctx.buzon().Error(ILEGAL_NOMBRE_SUBPROGRAMA);
        return;
    }
    CadenaNombre = t.front().GetDatoString();

    if (es_solo_espacios(CadenaArgumentos)) {
        return;
    }

    Argumentos.GetListaExpresiones(CadenaArgumentos.c_str(), ctx);
}

void OE_Llamada::Despreprocesar() {
    Argumentos.Vacear();
    Subprograma = nullptr;
}

ObjetoEjecucion* OE_Llamada::Ejecutar(dfd::ExecutionContext& ctx, dfd::IOHandler* /*io*/) {
    if (!Subprograma) {
        ctx.buzon().SetIdentificadorAsociado(CadenaNombre.c_str());
        ctx.buzon().Error(SUBPROGRAMA_NO_EXISTE);
        return nullptr;
    }

    auto nueva_tabla = std::make_unique<Tabla>();
    nueva_tabla->SetRetorno(Siguiente);

    ListaExpresiones& parametros = Subprograma->GetParametros();
    Argumentos.Reset();
    parametros.Reset();
    const int n = Argumentos.GetNItems();

    for (int i = 0; i < n; ++i) {
        const dfd::TokenList& param_list = parametros.Itera();
        const dfd::TokenList& arg_list = Argumentos.Itera();
        const Token& param = param_list.front();

        if (arg_list.size() == 1 && arg_list.front().GetTipoAlmacenamiento() == VARIABLE) {
            const Token& arg = arg_list.front();
            Variable* var = ctx.pila().Buscar(arg.GetDatoStr(), ctx);
            if (ctx.buzon().GetHuboError()) {
                return nullptr;
            }
            if (!var) {
                var = ctx.pila().Crear(arg.GetDatoStr(), nullptr, false, ctx);
                if (ctx.buzon().GetHuboError() || !var) {
                    return nullptr;
                }
            }
            Variable* local = nueva_tabla->Crear(param.GetDatoStr(), var, true, ctx);
            if (ctx.buzon().GetHuboError() || !local) {
                return nullptr;
            }
            local->SetCampo(var->GetCampo());
            local->SetTipo(var->GetTipo());
            local->SetFU(var->GetFU());
        } else {
            auto valor_constante = EvaluaPostfijo(arg_list, ctx);
            if (ctx.buzon().GetHuboError() || !valor_constante) {
                return nullptr;
            }
            Variable* local =
                nueva_tabla->Crear(param.GetDatoStr(), *valor_constante, nullptr, nullptr, 0, ctx);
            if (ctx.buzon().GetHuboError() || !local) {
                return nullptr;
            }
            local->SetFP(false);
        }
    }

    if (HojaPropietaria) {
        HojaPropietaria->ApilarCiclosPara();
    }
    ctx.pila().Apilar(std::move(nueva_tabla));
    return Subprograma;
}
