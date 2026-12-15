#ifndef FREEDFD_CORE_MODEL_DIAGRAMA_H
#define FREEDFD_CORE_MODEL_DIAGRAMA_H

#include "io_interface.h"
#include "objetos-ejecucion.h"

#include <cstddef>
#include <memory>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

namespace dfd {

class ExecutionContext;

class Hoja {
    ObjetoEjecucion* Inicio = nullptr;
    std::vector<std::unique_ptr<ObjetoEjecucion>> Nodos;

  public:
    Hoja() = default;
    ~Hoja() = default;

    Hoja(const Hoja&) = delete;
    Hoja& operator=(const Hoja&) = delete;

    ObjetoEjecucion* GetInicio() const { return Inicio; }
    const std::vector<std::unique_ptr<ObjetoEjecucion>>& GetNodos() const { return Nodos; }

    template <typename T> T* InsertarObjeto(std::unique_ptr<T> nodo) {
        static_assert(std::is_base_of<ObjetoEjecucion, T>::value,
                      "T debe heredar de ObjetoEjecucion.");
        if (!nodo) {
            return nullptr;
        }
        T* ptr = nodo.get();
        ptr->SetHoja(this);
        if (!Inicio) {
            Inicio = ptr;
        }
        Nodos.push_back(std::move(nodo));
        return ptr;
    }

    template <typename T, typename... Args> T* CrearObjeto(Args&&... args) {
        return InsertarObjeto(std::make_unique<T>(std::forward<Args>(args)...));
    }

    void ApilarCiclosPara();
    void DesapilarCiclosPara();
    bool Contiene(const ObjetoEjecucion* nodo) const;
};

class Diagrama {
    std::vector<std::unique_ptr<Hoja>> Hojas;
    bool AngulosEnGrados = true;
    ObjetoEjecucion* NodoConError = nullptr;

  public:
    Diagrama() = default;
    ~Diagrama() = default;

    Diagrama(const Diagrama&) = delete;
    Diagrama& operator=(const Diagrama&) = delete;
    Diagrama(Diagrama&&) noexcept = default;
    Diagrama& operator=(Diagrama&&) noexcept = default;

    Hoja* NuevaHoja();
    Hoja* GetHoja(std::size_t indice) const;
    const std::vector<std::unique_ptr<Hoja>>& GetHojas() const { return Hojas; }
    std::size_t GetNHojas() const { return Hojas.size(); }
    ObjetoEjecucion* GetInicioAlgoritmo() const;

    void Vacear();

    bool GetAngulosEnGrados() const { return AngulosEnGrados; }
    void SetAngulosEnGrados(bool en_grados) { AngulosEnGrados = en_grados; }
    ObjetoEjecucion* GetNodoConError() const { return NodoConError; }

    OE_Subprograma* BuscarSubprograma(const std::string& nombre) const;
    bool BuscarSubprogramaRepetido(const std::string& nombre) const;
    Hoja* BuscarHoja(const ObjetoEjecucion* nodo) const;

    bool Preprocesar(ExecutionContext& ctx);
    void Despreprocesar();
    bool Ejecutar(ExecutionContext& ctx, IOHandler& io);
};

} // namespace dfd

#endif // FREEDFD_CORE_MODEL_DIAGRAMA_H
