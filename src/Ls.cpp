#include "Ls.hpp"
#include "Error.hpp"
#include <iomanip>
#include <utility>

namespace sim {
void Ls::execute(Context& ctx, const Args& args) {
    bool all = false, longForm = false;
    std::size_t i = 0;
    while (i < args.size() && args[i].size() > 1 && args[i][0] == '-') {
        for (char flag : args[i].substr(1)) {
            switch (flag) {
                case 'a': all = true; break;
                case 'l': longForm = true; break;
                default: throw ShellError(std::string("invalid option -- '") + flag + "'");
            }
        }
        ++i;
    }

    Args paths(args.begin() + i, args.end());
    if (paths.empty()) paths.push_back(".");
    std::vector<std::pair<std::string, NodePtr>> files;
    std::vector<std::pair<std::string, DirPtr>> dirs;
    // Validate every path before writing any output.
    for (const auto& path : paths) {
        try {
            auto node = ctx.fs().resolve(path);
            if (auto dir = std::dynamic_pointer_cast<Directory>(node))
                dirs.emplace_back(path, dir);
            else
                files.emplace_back(path, node);
        } catch (const PathError& e) {
            throw ShellError("cannot access '" + path + "': " + e.what());
        }
    }

    auto& out = ctx.out();
    auto print = [&](const std::string& name, const NodePtr& node) {
        if (longForm)
            out << (node->isDirectory() ? 'd' : '-') << ' '
                << std::setw(6) << node->size() << ' ';
        out << name << '\n';
    };
    for (const auto& [path, file] : files) print(path, file);
    bool printed = !files.empty();
    for (const auto& [path, dir] : dirs) {
        if (paths.size() > 1) {
            if (printed) out << '\n';
            out << path << ":\n";
            printed = true;
        }
        if (all) {
            print(".", dir);
            auto parent = dir->parent();
            print("..", parent ? parent : dir);
        }
        for (const auto& [name, child] : dir->children()) {
            if (all || name.front() != '.') print(name, child);
        }
    }
}
}
