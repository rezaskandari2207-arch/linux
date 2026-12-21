#pragma once
#include "FileSystem.hpp"
#include <istream>
#include <ostream>
#include <vector>

namespace sim {
using Args = std::vector<std::string>;

class Context {
    FileSystem& fs_;
    std::istream& in_;
    std::ostream& out_;
    std::vector<std::string> history_;
    bool running_ = true;
public:
    Context(FileSystem& fs, std::istream& in, std::ostream& out)
        : fs_(fs), in_(in), out_(out) {}
    FileSystem& fs() { return fs_; }
    std::istream& in() { return in_; }
    std::ostream& out() { return out_; }
    bool running() const { return running_; }
    const std::vector<std::string>& history() const { return history_; }
    void record(const std::string& line) { history_.push_back(line); }
    void clearHistory() { history_.clear(); }
    void stop() { running_ = false; }
};

class Command {
public:
    virtual ~Command() = default;
    virtual void execute(Context& ctx, const Args& args) = 0;
};
}
