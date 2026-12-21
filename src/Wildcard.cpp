#include "Wildcard.hpp"
#include "Error.hpp"
#include <string_view>
#include <vector>

namespace sim {
namespace {
using View = std::string_view;

bool matches(View pattern, View name) {
    if (name == "." || name == "..") return false;
    if (!name.empty() && name.front() == '.' && pattern.substr(0, 1) != ".") return false;

    // dp[j]: the pattern processed so far matches the first j bytes.
    std::vector<char> dp(name.size() + 1, false);
    dp[0] = true;
    while (!pattern.empty()) {
        char token = pattern.front();
        pattern.remove_prefix(1);
        if (token == '*') {
            for (std::size_t j = 1; j <= name.size(); ++j)
                dp[j] = dp[j] || dp[j - 1];
            continue;
        }
        View chars;
        bool group = false, negate = false;
        if (token == '[') {
            const auto end = pattern.find(']');
            if (end != View::npos) {
                group = true;
                chars = pattern.substr(0, end);
                pattern.remove_prefix(end + 1);
                negate = !chars.empty() && chars.front() == '!';
                if (negate) chars.remove_prefix(1);
            }
        }
        for (std::size_t j = name.size(); j > 0; --j) {
            const char c = name[j - 1];
            const bool accepts = group ? ((chars.find(c) != View::npos) != negate)
                                       : (token == '?' || token == c);
            dp[j] = dp[j - 1] && accepts;
        }
        dp[0] = false;
    }
    return dp.back();
}
}

Args expandWildcards(const FileSystem& fs, const Args& args) {
    Args result;
    for (const auto& arg : args) {
        const auto slash = arg.rfind('/');
        const auto start = slash == std::string::npos ? 0 : slash + 1;
        const auto prefix = arg.substr(0, start);
        const auto pattern = View(arg).substr(start);
        const auto before = result.size();
        if (pattern.find_first_of("*?[") != View::npos &&
            prefix.find_first_of("*?[") == std::string::npos) {
            try {
                const auto dir = fs.directory(prefix.empty() ? "." : prefix);
                // The directory's std::map already supplies ASCII order.
                for (const auto& entry : dir->children())
                    if (matches(pattern, entry.first)) result.push_back(prefix + entry.first);
            } catch (const PathError&) {
                // Leave path diagnostics to the receiving command.
            }
        }
        if (result.size() == before) result.push_back(arg);
    }
    return result;
}
}
