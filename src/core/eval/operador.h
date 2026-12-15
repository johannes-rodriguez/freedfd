#ifndef FREEDFD_CORE_EVAL_OPERADOR_H
#define FREEDFD_CORE_EVAL_OPERADOR_H

enum AlcanceOperador { UNITARIO, BINARIO, UNITARIOBINARIO, ARRAY };

class NodoOperador {
    const char* Dato;
    int Pdp;                 /* prioridad dentro de la pila */
    int Pfp;                 /* prioridad fuera de la pila */
    AlcanceOperador Alcance; /* unitario, binario, etc. */

  public:
    constexpr NodoOperador(const char* Nombre, int UnPdp, int UnPfp, AlcanceOperador UnAlcance)
        : Dato(Nombre), Pdp(UnPdp), Pfp(UnPfp), Alcance(UnAlcance) {}

    AlcanceOperador GetAlcance() const { return Alcance; }
    const char* GetDato() const { return Dato; }
    int GetPdp() const { return Pdp; }
    int GetPfp() const { return Pfp; }
};

const NodoOperador* operador_buscar(const char* Operador);
bool operador_funcion_buscar(const char* Funcion);

#endif // FREEDFD_CORE_EVAL_OPERADOR_H
