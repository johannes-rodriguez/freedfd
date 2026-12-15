# Changelog

Todos los cambios notables de **FreeDFD** se documentan en este archivo.

El formato está basado en [Keep a Changelog](https://keepachangelog.com/es-ES/1.1.0/) y el proyecto utiliza [Semantic Versioning](https://semver.org/lang/es/).

## [2.0.0] - 2026-12-15

Modernización integral del motor FreeDFD a **C++17**, **CMake** e **IEEE 754 binary64 (`double`)**, desacoplado por completo de Borland C++ / OWL / Windows GDI.

### Hitos completados

- [x] **Base — Modularización, CMake y núcleo matemático IEEE 754**
  - Separación del motor en biblioteca estática `freedfd_core` (`src/core/`) y ejecutable de consola `freedfd_cli` (`src/cli/`).
  - Presets de compilación en `CMakePresets.json` (`mingw-debug`, `msvc-debug`) y soporte de idioma `FREEDFD_LANGUAGE` (`SPANISH` / `PORTUGUESE`).
  - Tipo único numérico `dfd::Real` (`double`, IEEE 754 binary64) y operaciones seguras `dfd::numeric::*` con `MathStatus` (`Overflow`, `Underflow`, `DomainError`, `DivisionByZero`), validación estricta de índices (`is_valid_array_index`) y formateo sin artefactos de `-0` (`format_real`).
  - Interfaz de compatibilidad portable `dfd::compat::str_icmp` e interfaz de E/S desacoplada `dfd::IOHandler`.
- [x] **Fase 1 — Modelo de nodos ejecutables y diagrama *headless***
  - Portada desde `deprecated-owl/src/oe.cpp` la jerarquía completa de 14 nodos de `ObjetoEjecucion` (`OE_Inicio`, `OE_Fin`, `OE_Subprograma`, `OE_Regrese`, `OE_Impresion`, `OE_Lectura`, `OE_Asignacion`, `OE_Decision`, `OE_CicloPara`, `OE_CicloMientras`, `OE_CierrePara`, `OE_CierreMientras`, `OE_Llamada`, `OE_Punto`) sin código de UI/GDI/OWL.
  - `OE_Lectura` y `OE_Impresion` conectados exclusivamente a `dfd::IOHandler`, incluyendo reintento ante entradas no constantes y detención limpia solicitada por el usuario.
  - Preservación fiel de semántica DFD: orientación `SiIzquierda` en `OE_Decision`, pila `PrimeraVez` en `OE_CicloPara` para recursión, paso por referencia de variables no inicializadas en `OE_Llamada` y aritmética IEEE 754 en `OE_CicloPara::Incrementar()`.
  - Implementación *headless* de `dfd::Hoja` y `dfd::Diagrama` (`src/core/model/diagrama.{h,cpp}`) con preprocesamiento, validación de subprogramas duplicados/inexistentes, verificación de aridad y bucle de ejecución completo.
- [x] **Fase 2 — Serializador `.dfd` portable**
  - Implementado `dfd::DfdSerializer` (`src/core/io/dfd_serializer.{h,cpp}`) para carga y guardado desde archivo y flujos (`std::istream`/`std::ostream`), retornando `dfd::SerializeResult` sin `MessageBox`.
  - Normalización portable `CRLF → LF` en modo binario compatible con los archivos `.dfd` originales de Windows y archivos LF modernos.
  - Carga atómica sobre un `dfd::Diagrama` temporal con validación de cabecera mágica (`\x04 Dfd \x02\x08(c)`), versión y estructura.
  - Corregido el reconocimiento de identificadores acentuados en Latin-1 (archivos `.dfd` originales como `Torres_de Hanoi.dfd`) además de UTF-8 en `tokeniza.cpp`, y el mapeo de `PARAMETRO_ILEGAL` en `errores.cpp`.
- [x] **Fase 3 — Red de pruebas de integración sobre diagramas reales**
  - Implementado `dfd::test::MockIOHandler` reutilizable (`tests/mock_io_handler.h`).
  - Suite `dfd_serializer` validando carga, preprocesamiento y *round-trip* LF/CRLF sobre los 22 archivos reales en `examples/`.
  - Suite `integration_examples` ejecutando de punta a punta diagramas reales de `examples/`: `substring.dfd`, `Decimal-Binario.dfd`, `Factorial.dfd`, `Fibonacci1.dfd`, `Burbuja.dfd`, `Determinante.dfd`, `8_Reinas.dfd`, `Torres_de Hanoi.dfd` y `Raiz-Square-root.dfd`.
- [x] **Fase 4 — Encapsulamiento de estado y migración total a RAII**
  - Encapsulados los antiguos globales mutables (`Estado`, `PilaDeTablas`, `Buzon`) en `dfd::ExecutionContext` (`src/core/runtime/execution_context.h`) y expuesta la fachada pública `dfd::Engine` (`src/core/engine.{h,cpp}`).
  - Eliminado todo uso de `new`/`delete` crudo en `src/core/`, migrando a `std::vector`, `std::string`, `std::unique_ptr`, `std::shared_ptr` (para `CampoVariable` compartido por referencia), `std::optional` y tablas inmutables `constexpr std::array`.
  - Contadores de depuración migrados a `std::atomic<int>` y verificados en **0 fugas** en todas las suites, incluyendo ejecución concurrente multi-hilo de dos `dfd::Engine` independientes.
- [x] **Limpieza de `src/` y documentación**
  - Eliminados archivos muertos y legados de la raíz de `src/` (`js_compile.sh`, `TODO`, `HACKING.txt`, `README.txt`, `LEAME.txt`, `LEIAME.txt`, `LICENCIA.txt`, `Changelog.txt`) y el código muerto `src/utils/dfd-wrappers.{h,cpp}`.
  - Promovidos `LICENSE` (GPL-2.0) y `CHANGELOG.md` a la raíz del repositorio y actualizado `README.md`.

---

## [1.5.1] - 2009-05-21

- Soporte de asignación de valores a vectores. *(Nelson Castillo, 2009-05-21)*
- Evaluador de expresiones operativo en REPL interactivo. *(Nelson Castillo, 2008-04-18)*
- Compilación inicial con GCC y traducción infijo a postfijo funcionando. *(Nelson Castillo, 2008-04-17)*

## [1.1-RC4] - 2008

- Lanzamiento inicial bajo licencia GPL. *(Nelson Castillo, Eduardo Daza, Fabián Cárdenas)*
