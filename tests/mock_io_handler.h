#ifndef FREEDFD_TESTS_MOCK_IO_HANDLER_H
#define FREEDFD_TESTS_MOCK_IO_HANDLER_H

#include "io_interface.h"

#include <deque>
#include <string>
#include <vector>

namespace dfd::test {

class MockIOHandler : public dfd::IOHandler {
  public:
    std::deque<std::string> inputs;
    std::vector<std::string> outputs;
    std::vector<std::string> errors;
    bool allow_output = true;

    bool read_input(std::string& out_expression) override {
        if (inputs.empty()) {
            return false;
        }
        out_expression = inputs.front();
        inputs.pop_front();
        return true;
    }

    bool write_output(const std::string& text) override {
        outputs.push_back(text);
        return allow_output;
    }

    void report_error(const std::string& message) override { errors.push_back(message); }
};

} // namespace dfd::test

#endif // FREEDFD_TESTS_MOCK_IO_HANDLER_H
