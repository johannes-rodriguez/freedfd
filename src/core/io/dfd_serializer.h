#ifndef FREEDFD_CORE_IO_DFD_SERIALIZER_H
#define FREEDFD_CORE_IO_DFD_SERIALIZER_H

#include "diagrama.h"

#include <istream>
#include <ostream>
#include <string>

namespace dfd {

constexpr const char* kDfdFileMagic = "\x04 Dfd \x02\x08(c)";
constexpr int kDfdFileVersion = 1;

struct SerializeResult {
    bool ok = false;
    std::string error_message;
};

class DfdSerializer {
  public:
    static SerializeResult load_from_file(const std::string& path, Diagrama& out_diagrama);
    static SerializeResult load_from_stream(std::istream& in, Diagrama& out_diagrama);

    static SerializeResult save_to_file(const std::string& path, const Diagrama& diagrama);
    static SerializeResult save_to_stream(std::ostream& out, const Diagrama& diagrama);
};

} // namespace dfd

#endif // FREEDFD_CORE_IO_DFD_SERIALIZER_H
