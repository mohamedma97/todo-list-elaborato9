
#pragma once
#include "TodoItem.hpp"
#include <vector>
#include <string>
#include <optional>

class TodoList {
public:
    int add(const std::string& title,
            const std::string& category = "",
            std::optional<std::string> due = std::nullopt);
    bool removeById(int id);
    bool markDone(int id, bool value = true);
    std::vector<TodoItem> listAll() const;
    std::vector<TodoItem> findByText(const std::string& q) const;
    std::vector<TodoItem> findByCategory(const std::string& cat) const;
    size_t size() const { return items_.size(); }
    std::vector<TodoItem>& raw() { return items_; }
    const std::vector<TodoItem>& raw() const { return items_; }
    int& nextIdRef() { return nextId_; }
private:
    std::vector<TodoItem> items_;
    int nextId_{1};
};
