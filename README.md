# OOD — Лабораторные работы по объектно-ориентированному проектированию

Репозиторий с лабораторными работами на C++17 и SFML 2 (Visual Studio 2022, x64) по программе **«на оценку 3»** (полная версия ЛР2 с паттерном Composite сохранена в ветке `grade-4`).

## Структура (`main`)
Во всех трёх работах `main.cpp` не зависит от SFML (7 строк): разбор аргументов и сценарий запуска вынесены в `Application`, работа с окном SFML — в `ShapeWindow`, для координат используется независимая от SFML структура `Point` (`Point.h`), а подключение `<SFML/Graphics.hpp>` полностью изолировано внутри реализаций адаптеров (`ShapeAdapter.cpp`, `Circle.cpp`, `Rectangle.cpp`, `Triangle.cpp`) и `ShapeWindow.cpp` (создатели, контроллер, посетитель, `Application`, `main.cpp` и тесты от SFML не зависят). Все методы и функции оформлены в `PascalCase`.

- `Lab1/` — Лабораторная работа №1: иерархия геометрических фигур (`Circle`, `Rectangle`, `Triangle`), паттерн **Adapter** (`ShapeAdapter`) над `sf::Shape`, расчёт периметра и площади, чтение/запись текстовых файлов, визуализация в `ShapeWindow` (SFML), `Application`, модульные тесты Catch2 (`Lab1Test`) и `Lab1/test.bat`.
- `Lab2/` — Лабораторная работа №2 (программа на оценку 3): рефакторинг ЛР1 с использованием паттернов **Factory Method** (`IShapeCreator`) и **Meyers' Singleton** (`CircleCreator`, `RectangleCreator`, `TriangleCreator`). Создание фигур в `ShapeController` выполняется только через создателей-синглтонов. Включает `Application`, `ShapeWindow`, модульные тесты Catch2 (`Lab2Test`) и `Lab2/test.bat`.
- `Lab3/` — Лабораторная работа №3 (программа на оценку 3): рефакторинг ЛР2 с использованием паттерна **Visitor** (`IShapeVisitor`, `ShapePrintVisitor`) и двойной диспетчеризации (`IShape::Accept`) для печати периметра и площади геометрических фигур с сохранением создателей-синглтонов (`IShapeCreator`, `CircleCreator`, `RectangleCreator`, `TriangleCreator`). Включает `Application`, `ShapeWindow`, модульные тесты Catch2 (`Lab3Test`) и `Lab3/test.bat`.

## Сборка и запуск тестов
1. Поместите SFML 2 (папки `include`, `lib`, `bin`) в `Lab1/lib/SFML`, `Lab2/lib/SFML` и `Lab3/lib/SFML` (исключены из репозитория в `.gitignore`).
2. Откройте `Lab1/Lab1.sln`, `Lab2/Lab2.sln` или `Lab3/Lab3.sln` в Visual Studio 2022 (`Debug|x64` или `Release|x64`) или соберите через MSBuild:
   ```powershell
   MSBuild.exe Lab3/Lab3.sln /p:Configuration=Debug /p:Platform=x64
   ```
3. При сборке тестовых проектов (`Lab1Test` / `Lab2Test` / `Lab3Test`) тесты Catch2 запускаются автоматически в Post-Build Event.
4. Интеграционные тесты запускаются через `test.bat`:
   ```powershell
   .\Lab1\test.bat .\Lab1\x64\Debug\Lab1.exe
   .\Lab2\test.bat .\Lab2\x64\Debug\Lab2.exe
   .\Lab3\test.bat .\Lab3\x64\Debug\Lab3.exe
   ```
