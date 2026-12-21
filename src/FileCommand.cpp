#include "FileCommand.hpp"
#include "Error.hpp"
#include <sstream>

namespace sim {
namespace {
bool endsWith(const std::string& path, const std::string& suffix) {
    return path.size() >= suffix.size() &&
           path.compare(path.size() - suffix.size(), suffix.size(), suffix) == 0;
}

const char* describe(const std::string& path, const Node& node) {
    if (node.isDirectory()) return "directory";
    if (node.size() == 0) return "empty";
    const auto name = trimSlashes(path);
    if (endsWith(name, ".cpp") || endsWith(name, ".h"))
        return "C++ source, ASCII text";
    return "ASCII text";
}
}

void FileCommand::execute(Context& ctx, const Args& args) {
    if (args.empty()) throw ShellError("missing operand");
    if (args.front().size() > 1 && args.front()[0] == '-')
        throw ShellError(std::string("invalid option -- '") + args.front()[1] + "'");

    // Keep output private until every path has resolved successfully.
    std::ostringstream result;
    for (const auto& path : args) {
        try {
            auto node = ctx.fs().resolve(path);
            result << path << ": " << describe(path, *node) << '\n';
        } catch (const PathError& e) {
            throw ShellError("cannot open '" + path + "' (" + e.what() + ")");
        }
    }
    ctx.out() << result.str();
}
}
