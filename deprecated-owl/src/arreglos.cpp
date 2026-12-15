// Esta funcion accesa al valor de un arreglo cuyos nombre y respectivos
// subindices se encuentran en la pila que se recibe como parametro.

#ifndef __ARREGLOS_CPP
#define __ARREGLOS_CPP

void AccesoArreglo(Token** Pila, int Dim) {

    unsigned* Indices = new unsigned[Dim];
    Token** TokenIndice = new Token*[Dim];
    Token* YoRecorro = *Pila;

    // Se guarda la direccion de los Token's que serviran de indices en
    // el vector de apuntadores TokenIndice
    for (int i = 0; i < Dim; ++i) {
        TokenIndice[i] = ObtieneTokenPila(YoRecorro);
        if (Buzon.GetHuboError()) {
            for (int j = 0; j < i; ++j)
                BorrarToken(TokenIndice[j]);
            delete[] TokenIndice; // nelson280897
            delete[] Indices;
            return;
        }
        YoRecorro = YoRecorro->GetSig();
    }
    bool Error = false;

    // Se revisa que los indices san valores adecuados
    for (int i = 0; i < Dim; ++i) {
        if (TokenIndice[i]->GetTipoDato() != REAL) {
            Error = true;
            break;
        }
        long double ValorReal = TokenIndice[i]->GetDatoReal();
        if (ValorReal < 0.0L || ValorReal > 65535.0L || (floorl(ValorReal) != ValorReal)) {
            Error = true;
            break;
        }
        Indices[Dim - 1 - i] = (unsigned)ValorReal;
    }

    if (Error) {
        Buzon.SetIdentificadorAsociado(YoRecorro->GetDatoStr());
        Buzon.Error(INDICES);
        for (int j = 0; j < Dim; ++j)
            BorrarToken(TokenIndice[j]);
        delete[] TokenIndice; // nelson280897
        delete[] Indices;
        return;
    }
    Token* TokenRetorno = PilaDeTablas.Leer(YoRecorro->GetDatoStr(), Indices, Dim);
    for (int i = 0; i < Dim; ++i)
        BorrarToken(TokenIndice[i]);
    delete[] Indices;
    delete[] TokenIndice; // nelson280897
    if (Buzon.GetHuboError())
        return;
    for (int i = 0; i < Dim + 1; ++i)
        delete Desapila(Pila);
    Apila(Pila, TokenRetorno);
    return;
}

#endif
