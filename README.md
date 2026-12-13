# Система бронирования мест в кинотеатре

Учебное консольное приложение на C++17 для управления кинотеатром. В приложении можно выбрать зал, посмотреть расписание сеансов, забронировать место (обычное или VIP), отменить бронь и визуализировать схему зала в терминале (ASCII).

## Сборка и запуск

Понадобятся компилятор C++17, CMake 3.14 или новее. Для сборки на Windows используется MSVC (Visual Studio 2022), на macOS/Linux — GCC или Clang.

### macOS / Linux

Выполните команды из корня проекта.

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build
./build/cinema_app
```

### Windows

1. Установите Visual Studio 2022 с компонентом «Разработка классических приложений на C++» и CMake.
2. Откройте терминал в корне проекта (или используйте Developer PowerShell).
3. Выполните сборку:

```powershell
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build
```

4. Запустите приложение (файл `.exe` будет лежать в папке `Debug`):

```powershell
.\build\Debug\cinema_app.exe
```

## Тесты

CMake использует установленный GoogleTest или автоматически загружает его через `FetchContent` при первой настройке.

```bash
cd build
ctest --output-on-failure
# или запустить тестовый бинарник напрямую:
.\tests\Debug\cinema_tests.exe
```

## Структура проекта

- `src/` — реализация логики кинотеатра и консольный интерфейс.
- `include/` — заголовочные файлы (классы залов, мест, сеансов, броней и билетов).
- `tests/` — модульные тесты GoogleTest.