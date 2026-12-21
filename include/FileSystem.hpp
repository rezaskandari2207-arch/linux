#pragma once

#include "Node.hpp"

namespace sim {

// A directory entry, possibly still vacant (nano or a new mv target).
// An empty key denotes the directory itself, never a removable entry.
class Location {
public:
    Location(DirPtr parent, std::string key)
        : parent_(std::move(parent)), key_(std::move(key)) {}
    const DirPtr& parent() const { return parent_; }
    const std::string& key() const { return key_; }
    NodePtr node() const { return key_.empty() ? parent_ : parent_->child(key_); }
    NodePtr require() const;

private:
    DirPtr parent_;
    std::string key_;
};

class FileSystem {
public:
    static constexpr const char* home = "/home/ali";
    FileSystem();
    FileSystem(const FileSystem&) = delete;
    FileSystem& operator=(const FileSystem&) = delete;

    Location locate(const std::string& path) const;
    NodePtr resolve(const std::string& path) const { return locate(path).require(); }
    DirPtr directory(const std::string& path) const;
    void cd(const std::string& path) { cwd_ = directory(path); }
    std::string pwd() const;

    void append(const Location& dest, const std::string& text);
    static bool contains(const NodePtr& ancestor, DirPtr dir);
    void relocate(const Location& from, const Location& to);

private:
    DirPtr root_ = std::make_shared<Directory>();
    DirPtr cwd_ = root_;
    void attach(const Location& dest, const NodePtr& node);
    void seed();
};

std::string trimSlashes(const std::string& path);

} // namespace sim
