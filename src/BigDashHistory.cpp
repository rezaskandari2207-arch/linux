#include "BigDashHistory.hpp"
#include "Error.hpp"
#include <charconv>
#include <system_error>

namespace sim {
void BigDashHistory::execute(Context& ctx, const Args& args) {
    const auto& lines = ctx.history();
    auto print = [&](std::size_t index) {
        ctx.out() << index + 1 << "  " << lines[index] << '\n';
    };
    std::size_t start = 0;
    std::string filter;
    if (!args.empty()) {
        const auto& option = args.front();
        if (option == "-s") {
            if (args.size() == 1) throw ShellError("missing search text");
            for (std::size_t i = 1; i < args.size(); ++i) {
                if (i > 1) filter += ' ';
                filter += args[i];
            }
        } else {
            if (args.size() > 1) throw ShellError("too many arguments");
            if (option == "-c") {
                ctx.clearHistory();
                return;
            }
            if (option == "-r") {
                for (auto i = lines.size(); i > 0; --i) print(i - 1);
                return;
            }
            if (option.size() > 1 && option.front() == '-')
                throw ShellError(std::string("invalid option -- '") + option[1] + "'");
            std::size_t count = 0;
            const auto end = option.data() + option.size();
            const auto result = std::from_chars(option.data(), end, count);
            if (result.ec != std::errc{} || result.ptr != end)
                throw ShellError("invalid count: " + option);
            if (count < lines.size()) start = lines.size() - count;
        }
    }
    for (std::size_t i = start; i < lines.size(); ++i) {
        if (lines[i].find(filter) != std::string::npos) print(i);
    }
}
}
