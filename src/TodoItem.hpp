
#pragma once
#include <string>
#include <optional>

struct TodoItem {
    int id{};
    std::string title;
    std::string category;
    std::optional<std::string> dueDate;
    bool done{false};
};
