#include "Mv.hpp"
#include "Error.hpp"

namespace sim {
namespace {
using std::string;
struct Options {
    char mode = 'f';
    bool verbose = false;
};

bool confirm(Context& ctx, char mode, const string& target) {
    if (mode != 'i') return mode == 'f';
    ctx.out() << "mv: overwrite '" << target << "'? " << std::flush;
    string reply;
    return std::getline(ctx.in(), reply) && !reply.empty() &&
           (reply.front() == 'y' || reply.front() == 'Y');
}

void moveOne(Context& ctx, const string& src, const string& dest, const Options& opt) {
    auto& fs = ctx.fs();
    const string move = "cannot move '" + src + "' to '";
    auto from = [&]() {
        try {
            auto entry = fs.locate(src);
            entry.require();
            return entry;
        } catch (const PathError& e) {
            throw ShellError("cannot stat '" + src + "': " + e.what());
        }
    }();
    if (from.key().empty())
        throw ShellError(move + dest + "': Device or resource busy");

    string target = dest;
    auto to = [&]() {
        try {
            auto entry = fs.locate(dest);
            if (auto dir = std::dynamic_pointer_cast<Directory>(entry.node())) {
                target = trimSlashes(dest) + '/' + from.key();
                return Location(dir, from.key());
            }
            return entry;
        } catch (const PathError& e) {
            throw ShellError(move + dest + "': " + e.what());
        }
    }();

    auto item = from.require();
    auto old = to.node();
    if (item == old)
        throw ShellError("'" + src + "' and '" + target + "' are the same file");
    if (FileSystem::contains(item, to.parent()))
        throw ShellError("cannot move '" + src + "' to a subdirectory of itself, '" + target + "'");
    if (old) {
        if (item->isDirectory() && !old->isDirectory())
            throw ShellError("cannot overwrite non-directory '" + target + "' with directory '" + src + "'");
        if (!item->isDirectory() && old->isDirectory())
            throw ShellError("cannot overwrite directory '" + target + "' with non-directory");
        if (old->isDirectory()) throw ShellError(move + target + "': Directory not empty");
        if (!confirm(ctx, opt.mode, target)) return;
    }
    fs.relocate(from, to);
    if (opt.verbose) ctx.out() << "renamed '" << src << "' -> '" << target << "'\n";
}
}

void Mv::execute(Context& ctx, const Args& args) {
    Options opt;
    std::size_t i = 0;
    while (i < args.size() && args[i].size() > 1 && args[i][0] == '-') {
        for (char flag : args[i].substr(1)) {
            switch (flag) {
            case 'v': opt.verbose = true; break;
            case 'i': case 'f': case 'n': opt.mode = flag; break;
            default: throw ShellError(string("invalid option -- '") + flag + "'");
            }
        }
        ++i;
    }
    if (i == args.size()) throw ShellError("missing file operand");
    const auto& dest = args.back();
    if (args.size() - i == 1)
        throw ShellError("missing destination file operand after '" + dest + "'");
    if (args.size() - i > 2) {
        try { ctx.fs().directory(dest); }
        catch (const PathError&) { throw ShellError("target '" + dest + "' is not a directory"); }
    }
    for (; i + 1 < args.size(); ++i) moveOne(ctx, args[i], dest, opt);
}
}
