#ifndef __OPERADOR__H__
#define __OPERADOR__H__

enum AlcanceOperador { UNITARIO, BINARIO, UNITARIOBINARIO, ARRAY };

class NodoOperador {
    const char* Dato;
    int Pdp; /* prioridad dentro de la pila */
    int Pfp; /* prioridad fuera de la pila */

    NodoOperador* Sig;       /* el siguiente, para una lista */
    AlcanceOperador Alcance; /* unitario, binario, etc. */

  public:
    NodoOperador(const char* Nombre, int UnPdp, int UnPfp, AlcanceOperador UnAlcance);

    ~NodoOperador() {}

    NodoOperador* GetSig() { return Sig; }

    void SetSig(NodoOperador* UnSig) { Sig = UnSig; }

    void SetAlcance(AlcanceOperador UnAlcance) { Alcance = UnAlcance; }

    AlcanceOperador GetAlcance() { return Alcance; }

    const char* GetDato() { return Dato; }

    int GetPdp() { return Pdp; }

    int GetPfp() { return Pfp; }
};

NodoOperador* operador_buscar(const char* Operador);
bool operador_funcion_buscar(const char* Funcion);

#endif
