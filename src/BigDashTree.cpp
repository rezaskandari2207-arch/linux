#include "BigDashTree.hpp"
#include "Error.hpp"
#include <vector>

namespace sim {
namespace {
struct TreePrinter {
    std::ostream& out;
    bool all = false, dirsOnly = false;
    std::size_t dirs = 0, files = 0;

    void print(const DirPtr& dir, const std::string& prefix) {
        std::vector<std::pair<std::string, NodePtr>> visible;
        for (const auto& [name, node] : dir->children()) {
            if (!all && name.front() == '.') continue;
            if (dirsOnly && !node->isDirectory()) continue;
            visible.emplace_back(name, node);
        }
        for (std::size_t i = 0; i < visible.size(); ++i) {
            const auto& [name, node] = visible[i];
            bool last = i + 1 == visible.size();
            out << prefix << (last ? "`-- " : "|-- ") << name << '\n';
            if (auto child = std::dynamic_pointer_cast<Directory>(node)) {
                ++dirs;
                print(child, prefix + (last ? "    " : "|   "));
            } else ++files;
        }
    }
};
}

void BigDashTree::execute(Context& ctx, const Args& args) {
    TreePrinter tree{ctx.out()};
    std::size_t i = 0;
    while (i < args.size() && args[i].size() > 1 && args[i][0] == '-') {
        if (args[i] == "--") { ++i; break; }
        for (char flag : args[i++].substr(1)) {
            if (flag == 'a') tree.all = true;
            else if (flag == 'd') tree.dirsOnly = true;
            else throw ShellError(std::string("invalid option -- '") + flag + "'");
        }
    }
    if (args.size() > i + 1) throw ShellError("too many arguments");
    std::string path = i < args.size() ? args[i] : ".";
    DirPtr root;
    try {
        root = std::dynamic_pointer_cast<Directory>(ctx.fs().resolve(path));
    } catch (const PathError& e) {
        throw ShellError(path + ": " + e.what());
    }
    if (!root) throw ShellError(path + ": Not a directory");
    ctx.out() << path << '\n';
    tree.print(root, "");
    ctx.out() << '\n' << tree.dirs << (tree.dirs == 1 ? " directory" : " directories");
    if (!tree.dirsOnly) ctx.out() << ", " << tree.files << (tree.files == 1 ? " file" : " files");
    ctx.out() << '\n';
}
}
