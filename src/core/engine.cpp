#include "engine.h"

#include "evaluacion.h"
#include "tokeniza.h"

namespace dfd {

SerializeResult Engine::load_file(const std::string& path) {
    return DfdSerializer::load_from_file(path, Diagram_);
}

SerializeResult Engine::load_stream(std::istream& in) {
    return DfdSerializer::load_from_stream(in, Diagram_);
}

SerializeResult Engine::save_file(const std::string& path) const {
    return DfdSerializer::save_to_file(path, Diagram_);
}

SerializeResult Engine::save_stream(std::ostream& out) const {
    return DfdSerializer::save_to_stream(out, Diagram_);
}

bool Engine::preprocess() {
    return Diagram_.Preprocesar(Context_);
}

bool Engine::run(IOHandler& io) {
    return Diagram_.Ejecutar(Context_, io);
}

bool Engine::run(Diagrama& external_diagram, IOHandler& io) {
    return external_diagram.Ejecutar(Context_, io);
}

std::optional<Token> Engine::evaluate_expression(const std::string& expr) {
    Context_.buzon().Vacear();
    TokenList post = GetPostfijo(expr.c_str(), Context_);
    if (Context_.buzon().GetHuboError() || post.empty()) {
        return std::nullopt;
    }
    return EvaluaPostfijo(post, Context_);
}

} // namespace dfd
