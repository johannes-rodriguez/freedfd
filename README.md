# FreeDFD 2.0

Motor e intérprete moderno de diagramas de flujo **FreeDFD**, migrado a **C++17**, **CMake** e **IEEE 754 binary64 (`double`)** sin dependencias de UI ni de sistema operativo en su núcleo (`src/core/`).

El código monolítico original en Borland C++ / OWL se conserva en `deprecated-owl/` únicamente en modo de solo lectura como referencia funcional.

## Estado de la modernización

- [x] **Núcleo matemático IEEE 754 y build CMake:** `dfd::Real` (`double`), `dfd::numeric::*` con `MathStatus`, presets `mingw-debug` y `msvc-debug`, cero dependencias de UI en `src/core/`.
- [x] **Fase 1 — Modelo de nodos ejecutables:** los 14 nodos de `ObjetoEjecucion` + `dfd::Hoja` y `dfd::Diagrama` *headless*, integrados con `dfd::IOHandler`.
- [x] **Fase 2 — Serializador `.dfd`:** `dfd::DfdSerializer` para lectura y escritura portable compatible con CRLF (archivos originales) y LF.
- [x] **Fase 3 — Pruebas de integración:** `MockIOHandler` y ejecución de punta a punta en CTest de diagramas reales de `examples/` (`substring.dfd`, `Decimal-Binario.dfd`, `Factorial.dfd`, `Fibonacci1.dfd`, `Burbuja.dfd`, `Determinante.dfd`, `8_Reinas.dfd`, `Torres_de Hanoi.dfd`, `Raiz-Square-root.dfd`).
- [x] **Fase 4 — Estado encapsulado y RAII:** `dfd::ExecutionContext` y `dfd::Engine` sin estado global mutable, 0 `new`/`delete` crudos en `src/core/`, y pruebas de aislamiento concurrente con 0 fugas.

Consulta el detalle de cada entrega en [CHANGELOG.md](CHANGELOG.md).

## Estructura del repositorio

```text
├── CMakeLists.txt          # Configuración CMake (C++17, freedfd_core, freedfd_cli, CTest)
├── CMakePresets.json       # Presets mingw-debug y msvc-debug
├── CHANGELOG.md            # Registro de cambios e hitos completados
├── LICENSE                 # Licencia GNU GPL v2+
├── src/
│   ├── cli/                # Ejecutable de consola (freedfd_cli)
│   ├── core/
│   │   ├── engine.{h,cpp}  # Fachada principal dfd::Engine
│   │   ├── numeric.{h,cpp} # Aritmética segura IEEE 754 (dfd::Real)
│   │   ├── lexer/          # Token (RAII) y tokenizador infijo -> postfijo
│   │   ├── eval/           # Evaluador postfijo, operadores y funciones integradas
│   │   ├── runtime/        # ExecutionContext, tabla de símbolos, variables y arreglos
│   │   ├── model/          # Jerarquía ObjetoEjecucion (14 nodos), Hoja y Diagrama
│   │   ├── io/             # Interfaz dfd::IOHandler y serializador dfd::DfdSerializer
│   │   └── diagnostics/    # BuzonDeErrores y catálogo de mensajes (ES / PT)
│   └── utils/              # Tipos compartidos (dfd.h) y compatibilidad (compat.h)
├── tests/                  # Suite CTest (unitarias, serializador, integración y concurrencia)
├── examples/               # 22 diagramas .dfd reales usados como banco de pruebas
└── deprecated-owl/         # Código original Borland/OWL (solo lectura)
```

## Compilación y pruebas

### Windows (MinGW)

```powershell
cmake --preset mingw-debug
cmake --build build/mingw-debug
ctest --test-dir build/mingw-debug --output-on-failure
```

### Windows (MSVC)

```powershell
cmake --preset msvc-debug
cmake --build build/msvc-debug --config Debug
ctest --test-dir build/msvc-debug -C Debug --output-on-failure
```

### Opciones de CMake

- `FREEDFD_LANGUAGE`: idioma de diagnósticos (`SPANISH` por defecto, o `PORTUGUESE`).
- `FREEDFD_BUILD_CLI`: compilar `freedfd_cli` (`ON` por defecto).
- `FREEDFD_BUILD_TESTS`: compilar la suite CTest (`ON` por defecto).
- `FREEDFD_USE_READLINE`: enlazar GNU readline en `freedfd_cli` (`OFF` por defecto).

## Uso básico del motor en C++17

```cpp
#include "engine.h"

class ConsoleIO : public dfd::IOHandler {
  public:
    bool read_input(std::string& out_expression) override { /* leer expresión constante */ }
    bool write_output(const std::string& text) override { /* mostrar salida */ return true; }
    void report_error(const std::string& message) override { /* reportar error */ }
};

dfd::Engine engine;
if (engine.load_file("examples/Recursion/Factorial.dfd").ok) {
    ConsoleIO io;
    engine.run(io);
}
```

## Estilo y formato

El código C++ sigue las reglas definidas en `.clang-format` (basado en LLVM, 4 espacios, 100 columnas, `PointerAlignment: Left`, LF).

## Licencia

Distribuido bajo los términos de la **GNU General Public License v2** o posterior. Consulta [LICENSE](LICENSE) para más detalles.
