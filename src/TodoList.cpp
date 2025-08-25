
#include "TodoList.hpp"
#include <algorithm>

int TodoList::add(const std::string& title, const std::string& category, std::optional<std::string> due) {
    if (title.empty()) return -1;
    TodoItem t{nextId_++, title, category, due, false};
    items_.push_back(t);
    return t.id;
}
bool TodoList::removeById(int id) {
    auto it = std::remove_if(items_.begin(), items_.end(), [&](const TodoItem& t){ return t.id == id; });
    if (it == items_.end()) return false;
    items_.erase(it, items_.end());
    return true;
}
bool TodoList::markDone(int id, bool value) {
    for (auto& t : items_) if (t.id == id) { t.done = value; return true; }
    return false;
}
std::vector<TodoItem> TodoList::listAll() const { return items_; }
std::vector<TodoItem> TodoList::findByText(const std::string& q) const {
    std::vector<TodoItem> out;
    for (const auto& t : items_)
        if (t.title.find(q)!=std::string::npos || t.category.find(q)!=std::string::npos) out.push_back(t);
    return out;
}
std::vector<TodoItem> TodoList::findByCategory(const std::string& cat) const {
    std::vector<TodoItem> out;
    for (const auto& t : items_) if (t.category == cat) out.push_back(t);
    return out;
}
