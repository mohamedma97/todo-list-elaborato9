
# To-Do List (C++17, CMake)

Progetto *Elaborato 9 (To-Do List)* — CLI + salvataggio su file + unit test.

## Build rapido
```bash
mkdir build && cd build
cmake ..
cmake --build .
```

## Esecuzione
```bash
./todo   # Linux/Mac
todo.exe # Windows
```

## Test
```bash
ctest --output-on-failure
# oppure ./unit_tests
```

## File
- `src/` classi (`TodoItem`, `TodoList`, `FileStorage`, `main.cpp`)
- `tests/` mini framework + test
- `data/todos.txt`
