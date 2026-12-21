#pragma once
#include "Command.hpp"
#include <map>
#include <memory>

namespace sim {
class Shell {
    FileSystem fs_;
    std::map<std::string, std::unique_ptr<Command>> commands_;
    std::string prompt() const;
public:
    Shell();
    void run(std::istream& in, std::ostream& out, std::ostream& err);
    void run(std::istream& in, std::ostream& out) { run(in, out, out); }
};
}
