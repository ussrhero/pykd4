# План pykd4

## 1. Цель и границы

**Цель:** Python-API pykd4 должен быть совместим с pykd 0.3.4.x (последняя ветка старого проекта) — те же имена модулей, функций, классов, аргументы, возвращаемые типы и исключения.

**В границах:**

* Python 3.14 x64.
* Загрузка в WinDbg: pykd4 — одновременно WinDbg-расширение (`DebugExtensionInitialize`, `DebugExtensionUninitialize`, команда `py`) и встроенный Python-модуль `pykd` (`PyInit_pykd`, регистрация через `PyImport_AppendInittab`), как в старом pykd.
* Совместимость с pykd-ext как альтернативным хостом (он сам поднимает нужный интерпретатор).
* Сборка только из vcpkg-зависимостей (никаких vendored-исходников LLVM/Boost).

**Вне границ (пока):**

* Python 2.x и 3.5–3.13.
* x86-триплет.
* Free-threaded сборка Python (3.14t).
* Стабильный ABI (`Py_LIMITED_API`).

## 2. Проверенные факты (разведка 2026-11-29)

| Факт | Значение |
|---|---|
| Старый pykd | 37 файлов, ~7 125 строк C++; Boost.Python 1.67 |
| Классы API | 19+ (`targetSystem`, `targetProcess`, `targetThread`, `module`, `typedVar`, `typeInfo`, `breakpoint`, `cpu`, `disasm`, `debugEvent`, `targetHeap`, `numVariant`, `dout`, `din`, …) |
| Модульные функции | ~48+ (точная инвентаризация — M1, включая перегрузки по типам аргументов) |
| Экспорты pykd.dll | `DebugExtensionInitialize`, `DebugExtensionUninitialize`, `py` (`pykd.def`) |
| Инициализация Python | Внутри `windbgext.cpp`: `PyImport_AppendInittab("pykd", PyInit_pykd)` → `Py_Initialize()` → `import pykd` |
| kdlibcpp | CMake-порт 1.3.2, install/export (`kdlib::kdlib`), порт опубликован в cpprepo |
| Реестр cpprepo | `kdlibcpp` 1.3.2, `pybind11` 3.1.0, `nanobind` 3.1.0, `python3` 3.14.8 |
| Окружение | Python 3.14.3, CMake 4.4.1, VS 18 2026 (v145), vcpkg 2026-03-04, Windows SDK 10.0.26100 |
| Кэш vcpkg | ~24 ГБ бинарного кэша (LLVM/Boost не придётся собирать с нуля) |

## 3. Решения

### 3.1. pybind11, а не nanobind

| Критерий | pybind11 3.1.0 | nanobind 3.1.0 |
|---|---|---|
| Совместимость с Boost.Python-паттернами (перенос ~7k строк) | Высокая: `class_`, `return_value_policy`, `arg`, `make_constructor`, `raw_function` имеют прямые аналоги | Ниже: другая модель lifetime, нет части паттернов |
| Поддержка Python 3.14 | Да (3.0+) | Да |
| Кастомные type caster'ы под kdlib | Гибко (`type_caster<T>`) | Гибко, но строже |
| `__getattr__`/`__setattr__`, итераторы, операторы, наследование | Полная | Ограниченнее |
| Переинициализация/выгрузка интерпретатора (сценарий WinDbg `.unload`) | Больше документации и практики | Статическое состояние, меньше сценариев |
| Скорость сборки / размер | Хуже | Лучше |
| Экосистема и примеры | Эталон де-факто | Моложе |

**Вывод:** для задачи «сохранить API 1:1 при переносе 7k строк Boost.Python» pybind11 даёт меньший риск. nanobind выигрывает в производительности и размере, но это не критично для pykd (узкое место — DbgEng и LLVM, не биндинги). Оба порта есть в cpprepo, переход на nanobind позже возможен, но дорог.

### 3.2. Остальные решения

* **kdlibcpp** — только через vcpkg-порт `kdlibcpp` из cpprepo (submodule не используем).
* **Триплет** — `x64-windows-static` (как в kdlibcpp), CRT `/MT`.
* **Python для сборки** — порт `python3` 3.14.8 из cpprepo: детерминированные заголовки и `python314.lib`. На рантайме совместим с любым CPython 3.14 x64 (стабильность ABI внутри минорной версии).
* **Структура репозитория**:

```
pykd4/
  CMakeLists.txt
  CMakePresets.json
  vcpkg.json
  vcpkg-configuration.json
  docs/           # план, инвентаризация API, руководство по сборке
  src/            # C++ биндинги pykd4
  tests/          # python-тесты паритета API
  tools/          # генератор инвентаризации API из старого pykd
```

* **CMake-пресеты**: `x64-debug`, `x64-release` (VS 18 2026), `x64-release-ninja` для CI; toolchain — `$env{VCPKG_ROOT}/scripts/buildsystems/vcpkg.cmake`.

## 4. Этапы

### M0. Bootstrap — текущий

* [x] Репозиторий, `.gitignore`, MIT LICENSE.
* [x] Зафиксированы стек и решения (этот документ).
* [ ] `vcpkg.json` + `vcpkg-configuration.json` (cpprepo baseline).
* [ ] `CMakeLists.txt`, `CMakePresets.json`; smoke-цель `pykd` (pybind11) с экспортом `PyInit_pykd`.
* [ ] CI-заготовка (опционально).

**Критерий готовности:** `cmake --preset x64-release` + `cmake --build --preset x64-release` собирают `pykd.dll`, который импортируется в Python 3.14 как модуль `pykd`.

### M1. Инвентаризация API и тесты паритета

* [ ] `tools/extract_api.py`: вытащить из старого `pykd/*.cpp` список модульных функций, классов, методов, сигнатур и docstring'ов → `docs/API.md` (машиночитаемый JSON + человекочитаемая таблица).
* [ ] `tests/` — тесты, запускаемые **в старом pykd** и затем в pykd4 (эталон — реальный дамп/отлаживаемая цель).
* [ ] Матрица паритета: «есть в pykd 0.3.4» → «есть в pykd4» → «расхождение».

**Критерий:** ни одного непокрытого публичного имени.

### M2. Ядро модуля

* [ ] `PyInit_pykd` + регистрация в `PyImport_AppendInittab`, имя модуля `pykd`.
* [ ] Трансляция исключений kdlib → классы Python (`DbgException` и производные).
* [ ] `numVariant`/`variant` (арифметика, деление, сравнения).
* [ ] `dout`/`din`, буферизация вывода в WinDbg.

### M3. Объектная модель

`targetSystem`, `targetProcess`, `targetThread`, `module`, `typeInfoProvider`, `typedVar`, `targetHeap`, `stackFrame`, `disasm`, `cpu`.

Порядок: от `targetSystem` вниз, каждый класс — с тестами на реальном дампе.

### M4. События и отладка

`debugEvent`, обработчики событий, breakpoints, `step*`, `setIP/SP/FP`, `evalExpr`, символы (`findSymbol`, `enumSymbols`), исходники/SrcSrv.

### M5. Упаковка и документация

* [ ] Артефакты: `pykd.dll` (+ `.pdb`), инструкция установки в `winext`.
* [ ] Проверка сценариев: классический WinDbg, WinDbg Preview, pykd-ext.
* [ ] Документация API и changelog.

## 5. Риски

| Риск | Влияние | Смягчение |
|---|---|---|
| LLVM/Clang из порта `llvm` долго собирается | Блокирует первую сборку | Бинарный кэш vcpkg (24 ГБ), пресет с `VCPKG_BINARY_SOURCES` |
| Несовпадение ABI с системным Python 3.14.x | Модуль не грузится | Сборка против vcpkg `python3` 3.14.8; тест на 3.14.3 и 3.14.8 |
| `Py_Finalize`/повторная инициализация при `.unload` | Падения WinDbg | Отдельный сценарий тестов, GIL-политика как в старом pykd |
| Колбэки из потока DbgEng в Python | Дедлоки GIL | Явные `py::gil_scoped_acquire` в обработчиках |
| Расхождение семантики Boost.Python → pybind11 (`__getattr__`, наследование, GC) | Тихие несовместимости | Тесты паритета на старом pykd (M1) |

## 6. Открытые вопросы

1. Нужна ли публикация pykd4 в PyPI (по аналогии с `pip install pykd`), или достаточно DLL + релизов на GitFlic?
2. Нужна ли поддержка x86 (сейчас x64-only)?
3. Кто создаёт проект `pykd4` на GitFlic и выдаёт доступ (сейчас репозиторий отвечает 401 — приватный или ещё не создан)?
