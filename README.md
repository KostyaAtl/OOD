# OOD — Лабораторные работы по объектно-ориентированному проектированию

Репозиторий с лабораторными работами на C++17 и SFML 2 (Visual Studio 2022, x64) по программе **«на оценку 3»** (полная версия ЛР2 с паттерном Composite сохранена в ветке `grade-4`).

## Структура (`main`)
- `Lab1/` — Лабораторная работа №1: иерархия геометрических фигур (`Circle`, `Rectangle`, `Triangle`), паттерн **Adapter** (`ShapeAdapter`) над `sf::Shape`, расчёт периметра и площади, чтение/запись текстовых файлов, визуализация в SFML, модульные тесты Catch2 (`Lab1Test`) и `Lab1/test.bat`.
- `Lab2/` — Лабораторная работа №2 (программа на оценку 3): рефакторинг ЛР1 с использованием паттернов **Factory Method** (`IShapeCreator`) и **Meyers' Singleton** (`CircleCreator`, `RectangleCreator`, `TriangleCreator`). Создание фигур в `ShapeController` выполняется только через создателей-синглтонов. Включает модульные тесты Catch2 (`Lab2Test`) и `Lab2/test.bat`.

## Сборка и запуск тестов
1. Поместите SFML 2 (папки `include`, `lib`, `bin`) в `Lab1/lib/SFML` и `Lab2/lib/SFML` (исключены из репозитория в `.gitignore`).
2. Откройте `Lab1/Lab1.sln` или `Lab2/Lab2.sln` в Visual Studio 2022 (`Debug|x64` или `Release|x64`) или соберите через MSBuild:
   ```powershell
   MSBuild.exe Lab2/Lab2.sln /p:Configuration=Debug /p:Platform=x64
   ```
3. При сборке тестовых проектов (`Lab1Test` / `Lab2Test`) тесты Catch2 запускаются автоматически в Post-Build Event.
4. Интеграционные тесты запускаются через `test.bat`:
   ```powershell
   .\Lab1\test.bat .\Lab1\x64\Debug\Lab1.exe
   .\Lab2\test.bat .\Lab2\x64\Debug\Lab2.exe
   ```
