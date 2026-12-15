#ifndef FREEDFD_CORE_DIAGNOSTICS_ERRORES_H
#define FREEDFD_CORE_DIAGNOSTICS_ERRORES_H

// En este archivo se define la clase que se usa para guardar los errores
// que se producen en la ejecución y en la evaluación de expresiones.

#include "dfd.h"

#include <string>
#include <vector>

struct Mensaje {
    std::string Info;
    TipoError Tipo;
};

class BuzonDeErrores {
    std::string IdentificadorAsociado;
    bool TieneIdentificador = false;
    std::vector<Mensaje> Mensajes;
    bool HuboError = false;

    void IntroducirError(const char* msg, TipoError UnError);

  public:
    BuzonDeErrores() = default;
    ~BuzonDeErrores() = default;

    void Error(TipoError UnError);

    bool GetHuboError() const { return HuboError; }

    const char* GetIdentificadorAsociado() const {
        return TieneIdentificador ? IdentificadorAsociado.c_str() : nullptr;
    }

    const char* GetErrorInfo();

    void SetIdentificadorAsociado(const char* Id);

    void Vacear();
};

#endif // FREEDFD_CORE_DIAGNOSTICS_ERRORES_H
