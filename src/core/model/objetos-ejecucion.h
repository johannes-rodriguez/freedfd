#ifndef FREEDFD_CORE_MODEL_OBJETOS_EJECUCION_H
#define FREEDFD_CORE_MODEL_OBJETOS_EJECUCION_H

#include "dfd.h"
#include "io_interface.h"
#include "lista-expresiones.h"
#include "numeric.h"
#include "token.h"
#include "variable-o-vector.h"

#include <memory>
#include <string>
#include <utility>
#include <vector>

namespace dfd {
class ExecutionContext;
class Hoja;
} // namespace dfd

enum TipoObjeto {
    INICIO = 0,
    FIN = 1,
    SUBPROGRAMA = 2,
    REGRESE = 3,
    IMPRESION = 4,
    LECTURA = 5,
    ASIGNACION = 6,
    DECISION = 7,
    CICLOPARA = 8,
    CICLOMIENTRAS = 9,
    CIERREPARA = 10,
    CIERREMIENTRAS = 11,
    LLAMADA = 12,
    PUNTO = 13,
    NINGUNO = 14
};

class ObjetoEjecucion {
  protected:
    TipoObjeto Tipo;
    dfd::Hoja* HojaPropietaria = nullptr;

    explicit ObjetoEjecucion(TipoObjeto tipo) : Tipo(tipo) {}

  public:
    virtual ~ObjetoEjecucion() = default;

    ObjetoEjecucion(const ObjetoEjecucion&) = delete;
    ObjetoEjecucion& operator=(const ObjetoEjecucion&) = delete;

    virtual void Preprocesar(dfd::ExecutionContext& ctx) = 0;
    virtual void Despreprocesar() = 0;
    virtual ObjetoEjecucion* Ejecutar(dfd::ExecutionContext& ctx, dfd::IOHandler* io = nullptr) = 0;

    TipoObjeto GetTipo() const { return Tipo; }
    dfd::Hoja* GetHoja() const { return HojaPropietaria; }
    void SetHoja(dfd::Hoja* hoja) { HojaPropietaria = hoja; }
};

class OE_Inicio : public ObjetoEjecucion {
    std::string Descripcion;
    ObjetoEjecucion* Siguiente = nullptr;

  public:
    OE_Inicio() : ObjetoEjecucion(INICIO) {}

    void Preprocesar(dfd::ExecutionContext& /*ctx*/) override {}
    void Despreprocesar() override {}
    ObjetoEjecucion* Ejecutar(dfd::ExecutionContext& ctx, dfd::IOHandler* io = nullptr) override;

    void SetDescripcion(std::string descripcion) { Descripcion = std::move(descripcion); }
    const std::string& GetDescripcion() const { return Descripcion; }
    void SetSiguiente(ObjetoEjecucion* ob) { Siguiente = ob; }
    ObjetoEjecucion* GetSiguiente() const { return Siguiente; }
};

class OE_Fin : public ObjetoEjecucion {
  public:
    OE_Fin() : ObjetoEjecucion(FIN) {}

    void Preprocesar(dfd::ExecutionContext& /*ctx*/) override {}
    void Despreprocesar() override {}
    ObjetoEjecucion* Ejecutar(dfd::ExecutionContext& ctx, dfd::IOHandler* io = nullptr) override;
};

class OE_Punto : public ObjetoEjecucion {
    ObjetoEjecucion* Siguiente = nullptr;

  public:
    OE_Punto() : ObjetoEjecucion(PUNTO) {}

    void Preprocesar(dfd::ExecutionContext& /*ctx*/) override {}
    void Despreprocesar() override {}
    ObjetoEjecucion* Ejecutar(dfd::ExecutionContext& ctx, dfd::IOHandler* io = nullptr) override;

    void SetSiguiente(ObjetoEjecucion* ob) { Siguiente = ob; }
    ObjetoEjecucion* GetSiguiente() const { return Siguiente; }
};

class OE_Impresion : public ObjetoEjecucion {
    std::string Cadena;
    ListaExpresiones Lista;
    ObjetoEjecucion* Siguiente = nullptr;

  public:
    OE_Impresion() : ObjetoEjecucion(IMPRESION) {}
    ~OE_Impresion() override;

    void Preprocesar(dfd::ExecutionContext& ctx) override;
    void Despreprocesar() override;
    ObjetoEjecucion* Ejecutar(dfd::ExecutionContext& ctx, dfd::IOHandler* io = nullptr) override;

    void SetCadena(std::string cadena) { Cadena = std::move(cadena); }
    const std::string& GetCadena() const { return Cadena; }
    void SetSiguiente(ObjetoEjecucion* ob) { Siguiente = ob; }
    ObjetoEjecucion* GetSiguiente() const { return Siguiente; }
};

class OE_Lectura : public ObjetoEjecucion {
    std::string Cadena;
    std::vector<VariableVector> Destinos;
    ObjetoEjecucion* Siguiente = nullptr;

  public:
    OE_Lectura() : ObjetoEjecucion(LECTURA) {}
    ~OE_Lectura() override;

    void Preprocesar(dfd::ExecutionContext& ctx) override;
    void Despreprocesar() override;
    ObjetoEjecucion* Ejecutar(dfd::ExecutionContext& ctx, dfd::IOHandler* io = nullptr) override;

    void SetCadena(std::string cadena) { Cadena = std::move(cadena); }
    const std::string& GetCadena() const { return Cadena; }
    void SetSiguiente(ObjetoEjecucion* ob) { Siguiente = ob; }
    ObjetoEjecucion* GetSiguiente() const { return Siguiente; }
};

class OE_Asignacion : public ObjetoEjecucion {
    std::vector<std::pair<std::string, std::string>> Asignaciones;
    std::vector<VariableVector> Destinos;
    ListaExpresiones Fuentes;
    ObjetoEjecucion* Siguiente = nullptr;

  public:
    OE_Asignacion() : ObjetoEjecucion(ASIGNACION) {}
    ~OE_Asignacion() override;

    void Preprocesar(dfd::ExecutionContext& ctx) override;
    void Despreprocesar() override;
    ObjetoEjecucion* Ejecutar(dfd::ExecutionContext& ctx, dfd::IOHandler* io = nullptr) override;

    void AgregarAsignacion(std::string destino, std::string fuente);
    void LimpiarAsignaciones();
    void NuevaAsignacion(const char* destino, const char* fuente);

    const std::vector<std::pair<std::string, std::string>>& GetAsignaciones() const {
        return Asignaciones;
    }
    const char* GetDestino() const;
    const char* GetFuente() const;

    void SetSiguiente(ObjetoEjecucion* ob) { Siguiente = ob; }
    ObjetoEjecucion* GetSiguiente() const { return Siguiente; }
};

class OE_Decision : public ObjetoEjecucion {
    std::string Cadena;
    dfd::TokenList Expresion;
    ObjetoEjecucion* Si = nullptr;
    ObjetoEjecucion* No = nullptr;
    OE_Punto* Punto = nullptr;
    bool SiIzquierda = false;

  public:
    OE_Decision() : ObjetoEjecucion(DECISION) {}
    ~OE_Decision() override;

    void Preprocesar(dfd::ExecutionContext& ctx) override;
    void Despreprocesar() override;
    ObjetoEjecucion* Ejecutar(dfd::ExecutionContext& ctx, dfd::IOHandler* io = nullptr) override;

    void SetCadena(std::string cadena) { Cadena = std::move(cadena); }
    const std::string& GetCadena() const { return Cadena; }
    void SetSi(ObjetoEjecucion* ob) { Si = ob; }
    ObjetoEjecucion* GetSi() const { return Si; }
    void SetNo(ObjetoEjecucion* ob) { No = ob; }
    ObjetoEjecucion* GetNo() const { return No; }
    void SetPunto(OE_Punto* punto) { Punto = punto; }
    OE_Punto* GetPunto() const { return Punto; }
    void SetSiIzquierda(bool si_izquierda) { SiIzquierda = si_izquierda; }
    bool GetSiIzquierda() const { return SiIzquierda; }
};

class OE_CicloPara;

class OE_CierrePara : public ObjetoEjecucion {
    ObjetoEjecucion* Siguiente = nullptr;
    OE_CicloPara* Ciclo = nullptr;

  public:
    OE_CierrePara() : ObjetoEjecucion(CIERREPARA) {}

    void Preprocesar(dfd::ExecutionContext& /*ctx*/) override {}
    void Despreprocesar() override {}
    ObjetoEjecucion* Ejecutar(dfd::ExecutionContext& ctx, dfd::IOHandler* io = nullptr) override;

    void SetSiguiente(ObjetoEjecucion* ob) { Siguiente = ob; }
    ObjetoEjecucion* GetSiguiente() const { return Siguiente; }
    void SetCiclo(OE_CicloPara* ciclo) { Ciclo = ciclo; }
    OE_CicloPara* GetCiclo() const { return Ciclo; }
};

class OE_CicloPara : public ObjetoEjecucion {
    std::string CadenaId;
    std::string CadenaVInicial;
    std::string CadenaVFinal;
    std::string CadenaIncremento;

    VariableVector Contador;
    dfd::TokenList VInicial;
    dfd::TokenList VFinal;
    dfd::Real Incremento = 1.0;
    std::vector<bool> PilaPrimeraVez;

    ObjetoEjecucion* Siguiente = nullptr;
    OE_CierrePara* Cierre = nullptr;

  public:
    OE_CicloPara() : ObjetoEjecucion(CICLOPARA) {}
    ~OE_CicloPara() override;

    void Preprocesar(dfd::ExecutionContext& ctx) override;
    void Despreprocesar() override;
    ObjetoEjecucion* Ejecutar(dfd::ExecutionContext& ctx, dfd::IOHandler* io = nullptr) override;

    void Incrementar(dfd::ExecutionContext& ctx);
    void ApilaPrimeraVez();
    void DesapilaPrimeraVez();

    void SetCadenaId(std::string id) { CadenaId = std::move(id); }
    void SetCadenaVInicial(std::string val) { CadenaVInicial = std::move(val); }
    void SetCadenaVFinal(std::string val) { CadenaVFinal = std::move(val); }
    void SetCadenaIncremento(std::string inc) { CadenaIncremento = std::move(inc); }

    const std::string& GetCadenaId() const { return CadenaId; }
    const std::string& GetCadenaVInicial() const { return CadenaVInicial; }
    const std::string& GetCadenaVFinal() const { return CadenaVFinal; }
    const std::string& GetCadenaIncremento() const { return CadenaIncremento; }

    void SetSiguiente(ObjetoEjecucion* ob) { Siguiente = ob; }
    ObjetoEjecucion* GetSiguiente() const { return Siguiente; }
    void SetCierre(OE_CierrePara* cierre) { Cierre = cierre; }
    OE_CierrePara* GetCierre() const { return Cierre; }
};

class OE_CicloMientras;

class OE_CierreMientras : public ObjetoEjecucion {
    ObjetoEjecucion* Siguiente = nullptr;
    OE_CicloMientras* Ciclo = nullptr;

  public:
    OE_CierreMientras() : ObjetoEjecucion(CIERREMIENTRAS) {}

    void Preprocesar(dfd::ExecutionContext& /*ctx*/) override {}
    void Despreprocesar() override {}
    ObjetoEjecucion* Ejecutar(dfd::ExecutionContext& ctx, dfd::IOHandler* io = nullptr) override;

    void SetSiguiente(ObjetoEjecucion* ob) { Siguiente = ob; }
    ObjetoEjecucion* GetSiguiente() const { return Siguiente; }
    void SetCiclo(OE_CicloMientras* ciclo) { Ciclo = ciclo; }
    OE_CicloMientras* GetCiclo() const { return Ciclo; }
};

class OE_CicloMientras : public ObjetoEjecucion {
    std::string Cadena;
    dfd::TokenList Condicion;
    ObjetoEjecucion* Siguiente = nullptr;
    OE_CierreMientras* Cierre = nullptr;

  public:
    OE_CicloMientras() : ObjetoEjecucion(CICLOMIENTRAS) {}
    ~OE_CicloMientras() override;

    void Preprocesar(dfd::ExecutionContext& ctx) override;
    void Despreprocesar() override;
    ObjetoEjecucion* Ejecutar(dfd::ExecutionContext& ctx, dfd::IOHandler* io = nullptr) override;

    void SetCadena(std::string cadena) { Cadena = std::move(cadena); }
    const std::string& GetCadena() const { return Cadena; }
    void SetSiguiente(ObjetoEjecucion* ob) { Siguiente = ob; }
    ObjetoEjecucion* GetSiguiente() const { return Siguiente; }
    void SetCierre(OE_CierreMientras* cierre) { Cierre = cierre; }
    OE_CierreMientras* GetCierre() const { return Cierre; }
};

class OE_Subprograma : public ObjetoEjecucion {
    std::string CadenaNombre;
    std::string CadenaParametros;
    std::string CadenaDescripcion;
    ListaExpresiones Parametros;
    ObjetoEjecucion* Siguiente = nullptr;

  public:
    OE_Subprograma() : ObjetoEjecucion(SUBPROGRAMA) {}
    ~OE_Subprograma() override;

    void Preprocesar(dfd::ExecutionContext& ctx) override;
    void Despreprocesar() override;
    ObjetoEjecucion* Ejecutar(dfd::ExecutionContext& ctx, dfd::IOHandler* io = nullptr) override;

    void SetCadenaNombre(std::string nombre) { CadenaNombre = std::move(nombre); }
    void SetCadenaParametros(std::string parametros) { CadenaParametros = std::move(parametros); }
    void SetCadenaDescripcion(std::string descripcion) {
        CadenaDescripcion = std::move(descripcion);
    }

    const std::string& GetCadenaNombre() const { return CadenaNombre; }
    const std::string& GetCadenaParametros() const { return CadenaParametros; }
    const std::string& GetCadenaDescripcion() const { return CadenaDescripcion; }

    ListaExpresiones& GetParametros() { return Parametros; }
    int GetNParametros() const { return Parametros.GetNItems(); }

    void SetSiguiente(ObjetoEjecucion* ob) { Siguiente = ob; }
    ObjetoEjecucion* GetSiguiente() const { return Siguiente; }
};

class OE_Regrese : public ObjetoEjecucion {
  public:
    OE_Regrese() : ObjetoEjecucion(REGRESE) {}

    void Preprocesar(dfd::ExecutionContext& /*ctx*/) override {}
    void Despreprocesar() override {}
    ObjetoEjecucion* Ejecutar(dfd::ExecutionContext& ctx, dfd::IOHandler* io = nullptr) override;
};

class OE_Llamada : public ObjetoEjecucion {
    std::string CadenaNombre;
    std::string CadenaArgumentos;
    ListaExpresiones Argumentos;
    OE_Subprograma* Subprograma = nullptr;
    ObjetoEjecucion* Siguiente = nullptr;

  public:
    OE_Llamada() : ObjetoEjecucion(LLAMADA) {}
    ~OE_Llamada() override;

    void Preprocesar(dfd::ExecutionContext& ctx) override;
    void Despreprocesar() override;
    ObjetoEjecucion* Ejecutar(dfd::ExecutionContext& ctx, dfd::IOHandler* io = nullptr) override;

    void SetCadenaNombre(std::string nombre) { CadenaNombre = std::move(nombre); }
    void SetCadenaArgumentos(std::string argumentos) { CadenaArgumentos = std::move(argumentos); }

    const std::string& GetCadenaNombre() const { return CadenaNombre; }
    const std::string& GetCadenaArgumentos() const { return CadenaArgumentos; }
    int GetNArgumentos() const { return Argumentos.GetNItems(); }

    void SetSubprograma(OE_Subprograma* sub) { Subprograma = sub; }
    OE_Subprograma* GetSubprograma() const { return Subprograma; }
    void SetSiguiente(ObjetoEjecucion* ob) { Siguiente = ob; }
    ObjetoEjecucion* GetSiguiente() const { return Siguiente; }
};

#endif // FREEDFD_CORE_MODEL_OBJETOS_EJECUCION_H
