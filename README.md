# Система проката спортивного инвентаря

Курсовая работа по дисциплине «Объектно-ориентированное программирование».

Учёт инвентаря, клиентов, договоров проката, возвратов, просрочек и штрафов.

## Сборка

Нужен Qt 6 (компоненты Widgets и Charts). Путь к Qt передаётся через `CMAKE_PREFIX_PATH`:

```
cmake -S . -B build-ninja -G Ninja -DCMAKE_BUILD_TYPE=Debug -DCMAKE_PREFIX_PATH=C:/Qt/6.8.0/msvc2022_64
cmake --build build-ninja
.\build-ninja\bin\rental_app.exe
ctest --test-dir build-ninja --output-on-failure
```

Без Qt можно собрать только библиотеку и тесты: `-DBUILD_GUI=OFF`.

Требования: CMake 3.16+, компилятор с поддержкой C++17, Qt 6.
GoogleTest скачивается автоматически через FetchContent.
