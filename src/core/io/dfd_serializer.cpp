#include "dfd_serializer.h"

#include "messages.h"

#include <cstring>
#include <fstream>
#include <string>
#include <utility>

namespace dfd {

namespace {

constexpr int kMaxSheets = 10000;
constexpr int kMaxStringLength = 10 * 1024 * 1024;
constexpr int kMaxAssignmentsPerNode = 10000;

// Lee un caracter normalizando CRLF (\r\n) a LF (\n), replicando de forma
// portable en cualquier SO el comportamiento de ifstream en modo texto de Windows.
bool leer_caracter_texto(std::istream& in, char& out_char) {
    int ch = in.get();
    if (ch == std::istream::traits_type::eof()) {
        return false;
    }
    if (ch == '\r' && in.peek() == '\n') {
        in.get();
        out_char = '\n';
        return true;
    }
    out_char = static_cast<char>(ch);
    return true;
}

bool leer_cadena(std::istream& in, int largo, std::string& out_str, std::string& out_error) {
    if (largo < 0 || largo > kMaxStringLength) {
        out_error = TXT_DIALOG_INVALID_FILE_FORMAT;
        return false;
    }

    // Consume el salto de línea (LF o CRLF) que separa la longitud del contenido.
    char separador = '\0';
    if (!leer_caracter_texto(in, separador)) {
        out_error = TXT_DIALOG_INVALID_FILE_FORMAT;
        return false;
    }

    out_str.clear();
    out_str.reserve(static_cast<std::size_t>(largo));
    for (int k = 0; k < largo; ++k) {
        char ch = '\0';
        if (!leer_caracter_texto(in, ch)) {
            out_error = TXT_DIALOG_INVALID_FILE_FORMAT;
            return false;
        }
        out_str.push_back(ch);
    }
    return true;
}

bool leer_cadena_opcional(std::istream& in, std::string& out_str, std::string& out_error) {
    int hay_cadena = 0;
    if (!(in >> hay_cadena) || (hay_cadena != 0 && hay_cadena != 1)) {
        out_error = TXT_DIALOG_INVALID_FILE_FORMAT;
        return false;
    }
    if (hay_cadena == 0) {
        out_str.clear();
        return true;
    }

    int largo = 0;
    if (!(in >> largo)) {
        out_error = TXT_DIALOG_INVALID_FILE_FORMAT;
        return false;
    }
    return leer_cadena(in, largo, out_str, out_error);
}

std::string normalizar_para_guardado(const std::string& str) {
    std::string resultado;
    resultado.reserve(str.size());
    for (std::size_t i = 0; i < str.size(); ++i) {
        if (str[i] == '\r' && (i + 1) < str.size() && str[i + 1] == '\n') {
            continue;
        }
        resultado.push_back(str[i]);
    }
    return resultado;
}

void escribir_cadena_opcional(std::ostream& out, const std::string& str) {
    if (str.empty()) {
        out << 0 << '\n';
        return;
    }
    const std::string normalizada = normalizar_para_guardado(str);
    out << 1 << '\n' << normalizada.size() << '\n' << normalizada << '\n';
}

bool guardar_objeto(std::ostream& out, const ObjetoEjecucion* ob, std::string& out_error) {
    if (!ob) {
        return true;
    }

    switch (ob->GetTipo()) {
    case PUNTO:
    case CIERREPARA:
    case CIERREMIENTRAS:
        return true;

    case INICIO: {
        const auto* obj = static_cast<const OE_Inicio*>(ob);
        out << INICIO << '\n';
        escribir_cadena_opcional(out, obj->GetDescripcion());
        return guardar_objeto(out, obj->GetSiguiente(), out_error);
    }

    case FIN:
        out << FIN << '\n';
        return static_cast<bool>(out);

    case SUBPROGRAMA: {
        const auto* obj = static_cast<const OE_Subprograma*>(ob);
        out << SUBPROGRAMA << '\n';
        escribir_cadena_opcional(out, obj->GetCadenaNombre());
        escribir_cadena_opcional(out, obj->GetCadenaParametros());
        escribir_cadena_opcional(out, obj->GetCadenaDescripcion());
        return guardar_objeto(out, obj->GetSiguiente(), out_error);
    }

    case REGRESE:
        out << REGRESE << '\n';
        return static_cast<bool>(out);

    case IMPRESION: {
        const auto* obj = static_cast<const OE_Impresion*>(ob);
        out << IMPRESION << '\n';
        escribir_cadena_opcional(out, obj->GetCadena());
        return guardar_objeto(out, obj->GetSiguiente(), out_error);
    }

    case LECTURA: {
        const auto* obj = static_cast<const OE_Lectura*>(ob);
        out << LECTURA << '\n';
        escribir_cadena_opcional(out, obj->GetCadena());
        return guardar_objeto(out, obj->GetSiguiente(), out_error);
    }

    case ASIGNACION: {
        const auto* obj = static_cast<const OE_Asignacion*>(ob);
        out << ASIGNACION << '\n';
        const auto& asignaciones = obj->GetAsignaciones();
        out << asignaciones.size() << '\n';
        for (const auto& par : asignaciones) {
            const std::string dest = normalizar_para_guardado(par.first);
            const std::string src = normalizar_para_guardado(par.second);
            out << dest.size() << '\n' << dest << '\n';
            out << src.size() << '\n' << src << '\n';
        }
        return guardar_objeto(out, obj->GetSiguiente(), out_error);
    }

    case DECISION: {
        const auto* obj = static_cast<const OE_Decision*>(ob);
        out << DECISION << '\n';
        out << (obj->GetSiIzquierda() ? 1 : 0) << '\n';
        escribir_cadena_opcional(out, obj->GetCadena());
        if (!guardar_objeto(out, obj->GetSi(), out_error)) {
            return false;
        }
        out << PUNTO << '\n';
        if (!guardar_objeto(out, obj->GetNo(), out_error)) {
            return false;
        }
        out << PUNTO << '\n';
        const OE_Punto* punto = obj->GetPunto();
        return guardar_objeto(out, punto ? punto->GetSiguiente() : nullptr, out_error);
    }

    case CICLOPARA: {
        const auto* obj = static_cast<const OE_CicloPara*>(ob);
        out << CICLOPARA << '\n';
        escribir_cadena_opcional(out, obj->GetCadenaId());
        escribir_cadena_opcional(out, obj->GetCadenaVInicial());
        escribir_cadena_opcional(out, obj->GetCadenaVFinal());
        escribir_cadena_opcional(out, obj->GetCadenaIncremento());
        if (!guardar_objeto(out, obj->GetSiguiente(), out_error)) {
            return false;
        }
        out << CIERREPARA << '\n';
        const OE_CierrePara* cierre = obj->GetCierre();
        return guardar_objeto(out, cierre ? cierre->GetSiguiente() : nullptr, out_error);
    }

    case CICLOMIENTRAS: {
        const auto* obj = static_cast<const OE_CicloMientras*>(ob);
        out << CICLOMIENTRAS << '\n';
        escribir_cadena_opcional(out, obj->GetCadena());
        if (!guardar_objeto(out, obj->GetSiguiente(), out_error)) {
            return false;
        }
        out << CIERREMIENTRAS << '\n';
        const OE_CierreMientras* cierre = obj->GetCierre();
        return guardar_objeto(out, cierre ? cierre->GetSiguiente() : nullptr, out_error);
    }

    case LLAMADA: {
        const auto* obj = static_cast<const OE_Llamada*>(ob);
        out << LLAMADA << '\n';
        escribir_cadena_opcional(out, obj->GetCadenaNombre());
        escribir_cadena_opcional(out, obj->GetCadenaArgumentos());
        return guardar_objeto(out, obj->GetSiguiente(), out_error);
    }

    default:
        out_error = TXT_DIALOG_UNABLE_SAVE_FILE;
        return false;
    }
}

ObjetoEjecucion* cargar_objeto(std::istream& in, Hoja* hoja, ObjetoEjecucion* punto_cierre,
                               std::string& out_error) {
    int tipo = -1;
    if (!(in >> tipo)) {
        out_error = TXT_DIALOG_INVALID_FILE_FORMAT;
        return nullptr;
    }

    switch (tipo) {
    case CIERREMIENTRAS:
    case CIERREPARA:
    case PUNTO:
        if (!punto_cierre) {
            out_error = TXT_DIALOG_INVALID_FILE_FORMAT;
            return nullptr;
        }
        return punto_cierre;

    case INICIO: {
        auto* retorno = hoja->CrearObjeto<OE_Inicio>();
        std::string descripcion;
        if (!leer_cadena_opcional(in, descripcion, out_error)) {
            return nullptr;
        }
        retorno->SetDescripcion(std::move(descripcion));
        ObjetoEjecucion* sig = cargar_objeto(in, hoja, punto_cierre, out_error);
        if (!sig) {
            return nullptr;
        }
        retorno->SetSiguiente(sig);
        return retorno;
    }

    case FIN:
        return hoja->CrearObjeto<OE_Fin>();

    case SUBPROGRAMA: {
        auto* retorno = hoja->CrearObjeto<OE_Subprograma>();
        std::string nombre;
        std::string parametros;
        std::string descripcion;
        if (!leer_cadena_opcional(in, nombre, out_error) ||
            !leer_cadena_opcional(in, parametros, out_error) ||
            !leer_cadena_opcional(in, descripcion, out_error)) {
            return nullptr;
        }
        retorno->SetCadenaNombre(std::move(nombre));
        retorno->SetCadenaParametros(std::move(parametros));
        retorno->SetCadenaDescripcion(std::move(descripcion));
        ObjetoEjecucion* sig = cargar_objeto(in, hoja, punto_cierre, out_error);
        if (!sig) {
            return nullptr;
        }
        retorno->SetSiguiente(sig);
        return retorno;
    }

    case REGRESE:
        return hoja->CrearObjeto<OE_Regrese>();

    case IMPRESION: {
        auto* retorno = hoja->CrearObjeto<OE_Impresion>();
        std::string cadena;
        if (!leer_cadena_opcional(in, cadena, out_error)) {
            return nullptr;
        }
        retorno->SetCadena(std::move(cadena));
        ObjetoEjecucion* sig = cargar_objeto(in, hoja, punto_cierre, out_error);
        if (!sig) {
            return nullptr;
        }
        retorno->SetSiguiente(sig);
        return retorno;
    }

    case LECTURA: {
        auto* retorno = hoja->CrearObjeto<OE_Lectura>();
        std::string cadena;
        if (!leer_cadena_opcional(in, cadena, out_error)) {
            return nullptr;
        }
        retorno->SetCadena(std::move(cadena));
        ObjetoEjecucion* sig = cargar_objeto(in, hoja, punto_cierre, out_error);
        if (!sig) {
            return nullptr;
        }
        retorno->SetSiguiente(sig);
        return retorno;
    }

    case ASIGNACION: {
        auto* retorno = hoja->CrearObjeto<OE_Asignacion>();
        int n_items = 0;
        if (!(in >> n_items) || n_items < 0 || n_items > kMaxAssignmentsPerNode) {
            out_error = TXT_DIALOG_INVALID_FILE_FORMAT;
            return nullptr;
        }
        for (int i = 0; i < n_items; ++i) {
            int largo = 0;
            std::string dest;
            std::string src;
            if (!(in >> largo) || !leer_cadena(in, largo, dest, out_error)) {
                return nullptr;
            }
            if (!(in >> largo) || !leer_cadena(in, largo, src, out_error)) {
                return nullptr;
            }
            retorno->AgregarAsignacion(std::move(dest), std::move(src));
        }
        ObjetoEjecucion* sig = cargar_objeto(in, hoja, punto_cierre, out_error);
        if (!sig) {
            return nullptr;
        }
        retorno->SetSiguiente(sig);
        return retorno;
    }

    case DECISION: {
        auto* retorno = hoja->CrearObjeto<OE_Decision>();
        auto* punto = hoja->CrearObjeto<OE_Punto>();
        retorno->SetPunto(punto);

        int si_izquierda = 0;
        if (!(in >> si_izquierda) || (si_izquierda != 0 && si_izquierda != 1)) {
            out_error = TXT_DIALOG_INVALID_FILE_FORMAT;
            return nullptr;
        }
        retorno->SetSiIzquierda(si_izquierda != 0);

        std::string cadena;
        if (!leer_cadena_opcional(in, cadena, out_error)) {
            return nullptr;
        }
        retorno->SetCadena(std::move(cadena));

        ObjetoEjecucion* rama_si = cargar_objeto(in, hoja, punto, out_error);
        if (!rama_si) {
            return nullptr;
        }
        retorno->SetSi(rama_si);

        ObjetoEjecucion* rama_no = cargar_objeto(in, hoja, punto, out_error);
        if (!rama_no) {
            return nullptr;
        }
        retorno->SetNo(rama_no);

        ObjetoEjecucion* sig = cargar_objeto(in, hoja, punto_cierre, out_error);
        if (!sig) {
            return nullptr;
        }
        punto->SetSiguiente(sig);
        return retorno;
    }

    case CICLOPARA: {
        auto* retorno = hoja->CrearObjeto<OE_CicloPara>();
        auto* cierre = hoja->CrearObjeto<OE_CierrePara>();
        retorno->SetCierre(cierre);
        cierre->SetCiclo(retorno);

        std::string id;
        std::string v_ini;
        std::string v_fin;
        std::string inc;
        if (!leer_cadena_opcional(in, id, out_error) ||
            !leer_cadena_opcional(in, v_ini, out_error) ||
            !leer_cadena_opcional(in, v_fin, out_error) ||
            !leer_cadena_opcional(in, inc, out_error)) {
            return nullptr;
        }
        retorno->SetCadenaId(std::move(id));
        retorno->SetCadenaVInicial(std::move(v_ini));
        retorno->SetCadenaVFinal(std::move(v_fin));
        retorno->SetCadenaIncremento(std::move(inc));

        ObjetoEjecucion* cuerpo = cargar_objeto(in, hoja, cierre, out_error);
        if (!cuerpo) {
            return nullptr;
        }
        retorno->SetSiguiente(cuerpo);

        ObjetoEjecucion* sig = cargar_objeto(in, hoja, punto_cierre, out_error);
        if (!sig) {
            return nullptr;
        }
        cierre->SetSiguiente(sig);
        return retorno;
    }

    case CICLOMIENTRAS: {
        auto* retorno = hoja->CrearObjeto<OE_CicloMientras>();
        auto* cierre = hoja->CrearObjeto<OE_CierreMientras>();
        retorno->SetCierre(cierre);
        cierre->SetCiclo(retorno);

        std::string cadena;
        if (!leer_cadena_opcional(in, cadena, out_error)) {
            return nullptr;
        }
        retorno->SetCadena(std::move(cadena));

        ObjetoEjecucion* cuerpo = cargar_objeto(in, hoja, cierre, out_error);
        if (!cuerpo) {
            return nullptr;
        }
        retorno->SetSiguiente(cuerpo);

        ObjetoEjecucion* sig = cargar_objeto(in, hoja, punto_cierre, out_error);
        if (!sig) {
            return nullptr;
        }
        cierre->SetSiguiente(sig);
        return retorno;
    }

    case LLAMADA: {
        auto* retorno = hoja->CrearObjeto<OE_Llamada>();
        std::string nombre;
        std::string argumentos;
        if (!leer_cadena_opcional(in, nombre, out_error) ||
            !leer_cadena_opcional(in, argumentos, out_error)) {
            return nullptr;
        }
        retorno->SetCadenaNombre(std::move(nombre));
        retorno->SetCadenaArgumentos(std::move(argumentos));

        ObjetoEjecucion* sig = cargar_objeto(in, hoja, punto_cierre, out_error);
        if (!sig) {
            return nullptr;
        }
        retorno->SetSiguiente(sig);
        return retorno;
    }

    default:
        out_error = TXT_DIALOG_INVALID_FILE_FORMAT;
        return nullptr;
    }
}

} // namespace

SerializeResult DfdSerializer::load_from_stream(std::istream& in, Diagrama& out_diagrama) {
    const std::size_t magic_len = std::strlen(kDfdFileMagic);
    std::string header(magic_len, '\0');
    in.read(&header[0], static_cast<std::streamsize>(magic_len));
    if (static_cast<std::size_t>(in.gcount()) != magic_len || header != kDfdFileMagic) {
        return {false, TXT_DIALOG_INVALID_FILE_FORMAT};
    }

    int version = 0;
    int angulos_en_grados = 1;
    int n_hojas = 0;
    if (!(in >> version >> angulos_en_grados >> n_hojas) || version < 1 || n_hojas < 1 ||
        n_hojas > kMaxSheets) {
        return {false, TXT_DIALOG_INVALID_FILE_FORMAT};
    }

    Diagrama temp;
    temp.SetAngulosEnGrados(angulos_en_grados != 0);

    std::string error_msg;
    for (int i = 0; i < n_hojas; ++i) {
        Hoja* hoja = temp.NuevaHoja();
        ObjetoEjecucion* raiz = cargar_objeto(in, hoja, nullptr, error_msg);
        if (!raiz) {
            return {false, error_msg.empty() ? TXT_DIALOG_INVALID_FILE_FORMAT : error_msg};
        }
    }

    out_diagrama = std::move(temp);
    return {true, {}};
}

SerializeResult DfdSerializer::load_from_file(const std::string& path, Diagrama& out_diagrama) {
    std::ifstream archivo(path, std::ios::binary);
    if (!archivo) {
        return {false, TXT_DIALOG_UNABLE_OPEN_FILE};
    }
    return load_from_stream(archivo, out_diagrama);
}

SerializeResult DfdSerializer::save_to_stream(std::ostream& out, const Diagrama& diagrama) {
    out << kDfdFileMagic << '\n';
    out << kDfdFileVersion << '\n';
    out << (diagrama.GetAngulosEnGrados() ? 1 : 0) << '\n';
    out << diagrama.GetNHojas() << '\n';

    std::string error_msg;
    for (const auto& hoja : diagrama.GetHojas()) {
        if (!guardar_objeto(out, hoja->GetInicio(), error_msg)) {
            return {false, error_msg.empty() ? TXT_DIALOG_UNABLE_SAVE_FILE : error_msg};
        }
    }

    if (!out) {
        return {false, TXT_DIALOG_UNABLE_SAVE_FILE};
    }
    return {true, {}};
}

SerializeResult DfdSerializer::save_to_file(const std::string& path, const Diagrama& diagrama) {
    std::ofstream archivo(path, std::ios::binary | std::ios::trunc);
    if (!archivo) {
        return {false, TXT_DIALOG_UNABLE_SAVE_FILE};
    }
    return save_to_stream(archivo, diagrama);
}

} // namespace dfd
