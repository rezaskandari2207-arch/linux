#pragma once

#include <stdexcept>

namespace sim {

class ShellError : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

// The shell adds the command name; each command supplies its own path context.
class PathError : public ShellError {
public:
    using ShellError::ShellError;
};

} // namespace sim
