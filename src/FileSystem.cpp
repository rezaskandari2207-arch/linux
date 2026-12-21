#include "FileSystem.hpp"
#include "Error.hpp"

#include <algorithm>
#include <sstream>
#include <vector>

namespace sim {
namespace {
DirPtr asDirectory(const NodePtr& node) {
    auto dir = std::dynamic_pointer_cast<Directory>(node);
    if (!dir) throw PathError("Not a directory");
    return dir;
}
} // namespace

std::string trimSlashes(const std::string& path) {
    const auto end = path.find_last_not_of('/');
    return end == std::string::npos ? "" : path.substr(0, end + 1);
}

NodePtr Location::require() const {
    auto item = node();
    if (!item) throw PathError("No such file or directory");
    return item;
}

FileSystem::FileSystem() {
    seed();
    cd(home);
}

Location FileSystem::locate(const std::string& path) const {
    if (path.empty()) throw PathError("No such file or directory");
    auto dir = path.front() == '/' ? root_ : cwd_;
    std::istringstream parts(trimSlashes(path));
    std::string part;
    while (std::getline(parts, part, '/')) {
        if (part.empty() || part == ".") continue;
        if (part == "..") {
            if (dir != root_) dir = dir->parent();
            continue;
        }
        Location entry(dir, part);
        if (parts.eof()) return entry;
        // Resolve intermediates even before '..': missing/../x is invalid.
        dir = asDirectory(entry.require());
    }
    return Location(dir, "");
}

DirPtr FileSystem::directory(const std::string& path) const {
    return asDirectory(resolve(path));
}

std::string FileSystem::pwd() const {
    std::vector<std::string> components;
    for (auto dir = cwd_; dir != root_; dir = dir->parent()) {
        const auto& entries = dir->parent()->children();
        const auto found = std::find_if(entries.begin(), entries.end(),
            [&dir](const auto& item) { return item.second == dir; });
        if (found == entries.end()) throw ShellError("Detached directory");
        components.push_back(found->first);
    }
    std::string result;
    for (auto it = components.rbegin(); it != components.rend(); ++it)
        result += '/' + *it;
    return result.empty() ? "/" : result;
}

void FileSystem::attach(const Location& dest, const NodePtr& node) {
    if (dest.key().empty()) throw PathError("Is a directory");
    dest.parent()->children_.insert_or_assign(dest.key(), node);
    node->parent_ = dest.parent();
}

void FileSystem::append(const Location& dest, const std::string& text) {
    if (auto item = dest.node()) {
        auto file = std::dynamic_pointer_cast<File>(item);
        if (!file) throw PathError("Is a directory");
        file->append(text);
    } else {
        attach(dest, std::make_shared<File>(text));
    }
}

bool FileSystem::contains(const NodePtr& ancestor, DirPtr dir) {
    for (; dir; dir = dir->parent())
        if (dir == ancestor) return true;
    return false;
}

void FileSystem::relocate(const Location& from, const Location& to) {
    auto item = from.require();
    auto old = to.node();
    if (from.key().empty() || old == item || (old && old->isDirectory()) ||
        (old && item->isDirectory()) || contains(item, to.parent()))
        throw ShellError("Invalid relocation");
    // Insert first: allocation failure must not erase the source.
    attach(to, item);
    from.parent()->children_.erase(from.key());
    if (old) old->parent_.reset();
}

} // namespace sim
