#pragma once

#include <map>
#include <memory>
#include <string>
#include <utility>

namespace sim {

class Node;
class Directory;
using NodePtr = std::shared_ptr<Node>;
using DirPtr = std::shared_ptr<Directory>;

class Node {
public:
    virtual ~Node() = default;
    virtual bool isDirectory() const = 0;
    virtual std::size_t size() const = 0;
    DirPtr parent() const { return parent_.lock(); }

    Node(const Node&) = delete;
    Node& operator=(const Node&) = delete;

protected:
    Node() = default;

private:
    friend class FileSystem;
    std::weak_ptr<Directory> parent_;
};

class File final : public Node {
public:
    explicit File(std::string text = {}) : text_(std::move(text)) {}
    bool isDirectory() const override { return false; }
    std::size_t size() const override { return text_.size(); }
    const std::string& text() const { return text_; }
    void append(const std::string& text) { text_ += text; }

private:
    std::string text_;
};

class Directory final : public Node {
public:
    using Children = std::map<std::string, NodePtr>;
    bool isDirectory() const override { return true; }
    std::size_t size() const override { return 4096; }
    const Children& children() const { return children_; }
    NodePtr child(const std::string& name) const {
        auto it = children_.find(name);
        return it == children_.end() ? nullptr : it->second;
    }

private:
    friend class FileSystem;
    Children children_;
};

} // namespace sim
