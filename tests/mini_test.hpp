
#pragma once
#include <iostream>
#include <functional>
#include <vector>
#include <string>

struct MiniTestRunner {
    int passed=0, failed=0;
    std::vector<std::pair<std::string,std::function<void()>>> tests;
    void add(const std::string& n, std::function<void()> fn){ tests.push_back({n,std::move(fn)}); }
    void expect(bool c, const char* e, const char* f, int l){
        if(c) ++passed; else { ++failed; std::cerr<<"[FAIL] "<<f<<":"<<l<<" EXPECT("<<e<<")\n"; }
    }
    int run(){ for(auto& t: tests){ try{ t.second(); }catch(...){ ++failed; } } std::cout<<"Passed: "<<passed<<" Failed: "<<failed<<"\n"; return failed?1:0; }
};
inline MiniTestRunner& runner(){ static MiniTestRunner r; return r; }
#define TEST(name) static void name(); struct name##_reg{ name##_reg(){ runner().add(#name,name);} } name##_i; static void name()
#define EXPECT(x) runner().expect((x), #x, __FILE__, __LINE__)
#define EXPECT_EQ(a,b) runner().expect(((a)==(b)), #a "==" #b, __FILE__, __LINE__)
