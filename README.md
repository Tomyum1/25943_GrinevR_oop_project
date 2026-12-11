# Система проката спортивного инвентаря

Курсовая работа по дисциплине «Объектно-ориентированное программирование».

Учёт инвентаря, клиентов, договоров проката, броней, возвратов, просрочек и штрафов.
C++17, Qt 6 Widgets, Qt Charts.

## Возможности

- инвентарь: велосипеды, лыжи, сноуборды, коньки
- клиенты: обычный, постоянный (скидка 5%), VIP (скидка 15%)
- выдача и возврат, штрафы за просрочку и повреждение
- бронирование на даты
- сезонные цены, скидка за долгую аренду
- поиск и фильтры
- статистика по выручке и загрузке

## Классы

| Группа | Классы |
|---|---|
| Инвентарь | `Equipment`, `Bicycle`, `Skis`, `Snowboard`, `Skates`, `EquipmentFactory` |
| Клиенты и договоры | `Client`, `Date`, `RentalContract`, `Booking`, `RentalError` |
| Цены и штрафы | `PriceCalculator`, `BasePrice`, `PriceDecorator`, `SeasonalPrice`, `ClientLevelDiscount`, `FinePolicy`, `LateFinePolicy`, `DamageFinePolicy` |
| Логика и данные | `RentalService`, `Repository`, `RentalStatistics` |
| Интерфейс | `MainWindow`, `RentDialog`, `ReturnDialog`, `EquipmentDialog`, `ClientDialog`, `StatisticsDialog` |

Паттерны: Simple Factory, Strategy, Decorator, Repository.

## Данные

Файл данных: `%APPDATA%\SportRental\rental_data.txt`, сохраняется после каждого изменения.
При первом запуске загружается `demo/rental_demo.txt`.

## Сборка

```
cmake -S . -B build-ninja -G Ninja -DCMAKE_BUILD_TYPE=Debug -DCMAKE_PREFIX_PATH=C:/Qt/6.12.1/msvc2022_64
cmake --build build-ninja
.\build-ninja\bin\rental_app.exe
```

Без Qt: `-DBUILD_GUI=OFF` (только библиотека и тесты).

Требования: CMake 3.16+, C++17, Qt 6.

## Тесты

GoogleTest, 72 теста.

```
ctest --test-dir build-ninja --output-on-failure
```

## Документация

```
doxygen Doxyfile
```

Результат в `docs/html/index.html`.
