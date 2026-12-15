#include "dfd.h"
#include "entorno-ejecucion.h"
#include "errores.h"

const char* program_name = "FreeDFD";

/* Contadores de depuración para detectar fugas de memoria */
int ContadorCajita = 0;
int ContadorCampoVariable = 0;
int ContadorVariable = 0;
int ContadorToken = 0;
int ContadorTabla = 0;
int ContadorNodoListaExpresiones = 0;
int ContadorVariableVector = 0;

/* Estado global del motor (pendiente de encapsular en una clase Engine/Context) */
EstadoPrograma Estado;
class PilaDeTablas PilaDeTablas;
BuzonDeErrores Buzon;
