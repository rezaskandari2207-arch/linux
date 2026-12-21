#include "Nano.hpp"
#include "Error.hpp"
#include <string>

namespace sim {
void Nano::execute(Context& ctx, const Args& args) {
    if (args.empty()) throw ShellError("missing file operand");
    if (args.size() > 1) throw ShellError("too many arguments");

    const auto& path = args.front();
    try {
        const auto dest = ctx.fs().locate(path);
        if (auto node = dest.node(); node && node->isDirectory())
            throw PathError("Is a directory");

        // Defer even file creation until :wq so :q and EOF leave no changes.
        std::string pending, line;
        while (std::getline(ctx.in(), line)) {
            if (line == ":q") return;
            if (line == ":wq") {
                ctx.fs().append(dest, pending);
                ctx.out() << "[nano] saved '" << path << "' ("
                          << dest.require()->size() << " bytes)\n";
                return;
            }
            pending += line;
            pending += '\n';
        }
    } catch (const PathError& e) {
        throw ShellError(path + ": " + e.what());
    }
}
}
