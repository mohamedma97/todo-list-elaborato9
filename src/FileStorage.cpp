
#include "FileStorage.hpp"
#include <fstream>
#include <sstream>

namespace {
std::string escape(const std::string& s){
    std::string out; out.reserve(s.size());
    for(char c: s){ if(c=='\\' || c==';' || c=='\n') out.push_back('\\'); out.push_back(c); }
    return out;
}
std::string unescape(const std::string& s){
    std::string out; out.reserve(s.size()); bool esc=false;
    for(char c: s){ if(esc){ out.push_back(c); esc=false; } else if(c=='\\'){ esc=true; } else out.push_back(c); }
    return out;
}
std::vector<std::string> splitSemi(const std::string& line){
    std::vector<std::string> f; std::string cur; bool esc=false;
    for(char c: line){
        if(esc){ cur.push_back(c); esc=false; }
        else if(c=='\\'){ esc=true; }
        else if(c==';'){ f.push_back(cur); cur.clear(); }
        else cur.push_back(c);
    }
    f.push_back(cur); return f;
}
}

std::vector<TodoItem> FileStorage::load(const std::string& path, int& nextId){
    std::vector<TodoItem> v; nextId = 1;
    std::ifstream in(path); if(!in.good()) return v;
    std::string line;
    while(std::getline(in,line)){
        if(line.empty()) continue;
        auto f = splitSemi(line);
        if(f.size()<5) continue;
        TodoItem t;
        t.id = std::stoi(f[0]);
        t.done = (f[1]=="1"||f[1]=="true");
        t.title = unescape(f[2]);
        t.category = unescape(f[3]);
        if(!f[4].empty()) t.dueDate = unescape(f[4]);
        v.push_back(t);
        if(t.id>=nextId) nextId=t.id+1;
    }
    return v;
}
void FileStorage::save(const std::string& path, const std::vector<TodoItem>& items){
    std::ofstream out(path, std::ios::trunc);
    for(const auto& t: items){
        out<<t.id<<';'<<(t.done?1:0)<<';'
           <<escape(t.title)<<';'<<escape(t.category)<<';'
           <<(t.dueDate?escape(*t.dueDate):std::string{})<<"\n";
    }
}
