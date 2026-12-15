#ifndef FREEDFD_CORE_IO_INTERFACE_H
#define FREEDFD_CORE_IO_INTERFACE_H

#include <string>

namespace dfd {

class IOHandler {
  public:
    virtual ~IOHandler() = default;

    // Retorna false si el usuario solicitó detener la ejecución
    virtual bool read_input(std::string& out_expression) = 0;
    virtual bool write_output(const std::string& text) = 0;
    virtual void report_error(const std::string& message) = 0;
};

} // namespace dfd

#endif // FREEDFD_CORE_IO_INTERFACE_H
