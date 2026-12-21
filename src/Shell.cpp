#include "Shell.hpp"
#include "BigDashHistory.hpp"
#include "BigDashTree.hpp"
#include "Wildcard.hpp"
#include "Nano.hpp"
#include "Mv.hpp"
#include "Ls.hpp"
#include "FileCommand.hpp"
#include "Error.hpp"
#include <sstream>

namespace sim {
namespace {
class Pwd final : public Command {
public:
    void execute(Context& ctx, const Args& args) override {
        if (!args.empty()) throw ShellError("too many arguments");
        ctx.out() << ctx.fs().pwd() << '\n';
    }
};

class Cd final : public Command {
public:
    void execute(Context& ctx, const Args& args) override {
        if (args.size() > 1) throw ShellError("too many arguments");
        const std::string path = args.empty() ? FileSystem::home : args.front();
        try {
            ctx.fs().cd(path);
        } catch (const PathError& e) {
            throw ShellError(path + ": " + e.what());
        }
    }
};

class Exit final : public Command {
public:
    void execute(Context& ctx, const Args& args) override {
        if (!args.empty()) throw ShellError("too many arguments");
        ctx.stop();
    }
};
}

Shell::Shell() {
    commands_["BigDashHistory"] = std::make_unique<BigDashHistory>();
    commands_["BigDashTree"] = std::make_unique<BigDashTree>();
    commands_["nano"] = std::make_unique<Nano>();
    commands_["mv"] = std::make_unique<Mv>();
    commands_["file"] = std::make_unique<FileCommand>();
    commands_["ls"] = std::make_unique<Ls>();
    commands_["pwd"] = std::make_unique<Pwd>();
    commands_["cd"] = std::make_unique<Cd>();
    commands_["exit"] = std::make_unique<Exit>();
}

std::string Shell::prompt() const {
    auto path = fs_.pwd();
    const std::string home = FileSystem::home;
    if (path == home || path.rfind(home + "/", 0) == 0)
        path.replace(0, home.size(), "~");
    return "ali@linux-sim:" + path + "$ ";
}

void Shell::run(std::istream& in, std::ostream& out, std::ostream& err) {
    Context ctx(fs_, in, out);
    std::string line;
    while (ctx.running()) {
        out << prompt() << std::flush;
        if (!std::getline(in, line)) break;
        std::istringstream words(line);
        std::string name;
        if (!(words >> name)) continue;
        ctx.record(line);
        std::string prefix = "bash";
        try {
            auto it = commands_.find(name);
            if (it == commands_.end()) throw ShellError(name + ": command not found");
            prefix = name;
            Args args;
            for (std::string arg; words >> arg;) {
                if (arg == "~" || arg.rfind("~/", 0) == 0)
                    arg.replace(0, 1, FileSystem::home);
                args.push_back(arg);
            }
            it->second->execute(ctx, expandWildcards(fs_, args));
        } catch (const std::exception& e) {
            err << prefix << ": " << e.what() << '\n';
        }
    }
}
}
