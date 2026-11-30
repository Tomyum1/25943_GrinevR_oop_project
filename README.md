# Система проката спортивного инвентаря

Курсовая работа по дисциплине «Объектно-ориентированное программирование».

Учёт инвентаря, клиентов, договоров проката, возвратов, просрочек и штрафов.

## Сборка

```
cmake -S . -B build-ninja -G Ninja -DCMAKE_BUILD_TYPE=Debug
cmake --build build-ninja
.\build-ninja\bin\rental_app.exe
ctest --test-dir build-ninja --output-on-failure
```

Требования: CMake 3.14+, компилятор с поддержкой C++17.
GoogleTest скачивается автоматически через FetchContent.
