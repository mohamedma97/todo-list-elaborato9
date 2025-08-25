
#pragma once
#include "TodoItem.hpp"
#include "TodoList.hpp"
#include <string>
#include <vector>

namespace FileStorage {
    std::vector<TodoItem> load(const std::string& path, int& nextId);
    void save(const std::string& path, const std::vector<TodoItem>& items);
}
