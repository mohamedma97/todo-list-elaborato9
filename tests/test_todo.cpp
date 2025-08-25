
#include "../src/TodoList.hpp"
#include "../src/FileStorage.hpp"
#include "mini_test.hpp"
#include <cstdio>

TEST(AddDone){
    TodoList t; int id = t.add("Study C++","study"); EXPECT(id>0); EXPECT_EQ(t.size(),1u); EXPECT(t.markDone(id)); }
TEST(RemoveFind){
    TodoList t; int a=t.add("Pay bills","home"); int b=t.add("Gym","health"); EXPECT(t.removeById(a)); EXPECT_EQ(t.size(),1u); auto v=t.findByCategory("health"); EXPECT_EQ(v.size(),1u); }
TEST(SaveLoad){
    TodoList t; t.add("Alpha","a","2025-09-05"); t.add("Bravo","b"); const char* p="test_todos.txt"; FileStorage::save(p,t.raw()); int next=1; auto v=FileStorage::load(p,next); std::remove(p); EXPECT_EQ(v.size(),2u); EXPECT(next==3); }

int main(){ return runner().run(); }
