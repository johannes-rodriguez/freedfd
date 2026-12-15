#ifndef FREEDFD_CORE_ENGINE_H
#define FREEDFD_CORE_ENGINE_H

#include "dfd_serializer.h"
#include "diagrama.h"
#include "execution_context.h"
#include "io_interface.h"
#include "token.h"

#include <istream>
#include <optional>
#include <ostream>
#include <string>

namespace dfd {

class Engine {
    ExecutionContext Context_;
    Diagrama Diagram_;

  public:
    Engine() = default;
    ~Engine() = default;

    Engine(const Engine&) = delete;
    Engine& operator=(const Engine&) = delete;

    ExecutionContext& context() { return Context_; }
    const ExecutionContext& context() const { return Context_; }

    Diagrama& diagram() { return Diagram_; }
    const Diagrama& diagram() const { return Diagram_; }

    SerializeResult load_file(const std::string& path);
    SerializeResult load_stream(std::istream& in);
    SerializeResult save_file(const std::string& path) const;
    SerializeResult save_stream(std::ostream& out) const;

    bool preprocess();
    bool run(IOHandler& io);
    bool run(Diagrama& external_diagram, IOHandler& io);

    std::optional<Token> evaluate_expression(const std::string& expr);
};

} // namespace dfd

#endif // FREEDFD_CORE_ENGINE_H
