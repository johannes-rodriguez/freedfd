// Este handler evita que el programa se muera cuando se presentan
// algunas excepciones. Al mismo tiempo, permite dar mensajes más
// útiles al usuario.

#ifndef __ERRORMAT_CPP
#define __ERRORMAT_CPP

int _matherrl(struct _exceptionl* a) {

    if (!strcmpi(a->name, "powl"))
        Buzon.SetIdentificadorAsociado("^");

    else if (!strcmpi(a->name, "sinl"))
        Buzon.SetIdentificadorAsociado("SIN");

    else if (!strcmpi(a->name, "cosl"))
        Buzon.SetIdentificadorAsociado("COS");

    else if (!strcmpi(a->name, "tanl"))
        Buzon.SetIdentificadorAsociado("TAN");

    else if (!strcmpi(a->name, "acosl"))
        Buzon.SetIdentificadorAsociado("ACOS");

    else if (!strcmpi(a->name, "asinl"))
        Buzon.SetIdentificadorAsociado("ASIN");

    else if (!strcmpi(a->name, "atanl"))
        Buzon.SetIdentificadorAsociado("ATAN");

    else if (!strcmpi(a->name, "sinhl"))
        Buzon.SetIdentificadorAsociado("SINH");

    else if (!strcmpi(a->name, "coshl"))
        Buzon.SetIdentificadorAsociado("COSH");

    else if (!strcmpi(a->name, "tanhl"))
        Buzon.SetIdentificadorAsociado("TANH");

    else if (!strcmpi(a->name, "expl"))
        Buzon.SetIdentificadorAsociado("EXP");

    else if (!strcmpi(a->name, "logl"))
        Buzon.SetIdentificadorAsociado("LN");

    else if (!strcmpi(a->name, "log10l"))
        Buzon.SetIdentificadorAsociado("LOG");

    else if (!strcmpi(a->name, "sqrtl"))
        Buzon.SetIdentificadorAsociado("SQRT");

    else
        Buzon.SetIdentificadorAsociado("????/MATHERRL");

    Buzon.Error(LLAMADO_DE_FUNCION_NO_VALIDO);
    a->retval = 1;
    return 1;
}

#endif
