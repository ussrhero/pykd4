# pykd4

PyKD 4 — новая реализация [pykd](https://gitflic.ru/project/ussrhero/pykd) для WinDbg.

Цель проекта — **тот же Python API**, что у pykd 0.3.4.x, но на современном стеке:

| Компонент | Выбор |
|---|---|
| Python | 3.14 (x64) |
| Язык | C++20, MSVC v145 (VS 18 2026) |
| Сборка | CMake ≥ 3.30 + `CMakePresets.json` |
| Зависимости | vcpkg (manifest mode), реестр [cpprepo](https://gitflic.ru/project/cpprepo/vcpkg) |
| Отладчик | [kdlibcpp](https://gitflic.ru/project/ussrhero/kdlibcpp) 1.3.4 (vcpkg-порт `kdlibcpp`) |
| Биндинги | [pybind11](https://github.com/pybind/pybind11) 3.1.0 (порт `pybind11-nopython`) |

Старый pykd остаётся в `C:\Users\ALEX\source\repos\pykd` как эталон API и **не изменяется**.

## Статус

Bootstrap: заложены репозиторий, план и решения по стеку. Код биндингов и сборка — по этапам из [docs/PLAN.md](docs/PLAN.md).

## Документация

* [docs/PLAN.md](docs/PLAN.md) — план, этапы, риски.
* [docs/API.md](docs/API.md) — инвентаризация публичного API (заполняется на M1).

## Сборка wheel

pykd-ext подключён как git submodule в `external/pykd-ext`. Клонируйте репозиторий
с `--recurse-submodules` (или выполните `git submodule update --init --recursive`),
затем соберите модуль и bootstrapper вместе:

```powershell
cmake --preset py314
cmake --build build\py314 --config Release
```

`cmake --build` собирает `pykd.pyd` и `pykd.dll` (bootstrapper pykd-ext) в один
каталог `build/<preset>/Release`. Сборку bootstrapper можно отключить опцией
`-DPYKD_BUILD_WINDBG_EXT=OFF`.

Колёса:

```powershell
py -3.14 tools\build_wheel.py --build-dir build\py314\Release --python-tag cp314
py -3.15 tools\build_wheel.py --build-dir build\py315\Release --python-tag cp315
```

Колёса кладутся в `build/dist/`. Внутри — пакет `pykd` с `pykd.pyd`, DLL отладчика
(`msdia140`, `dbgeng`, `dbghelp`, `DbgModel`, `symsrv`, `srcsrv`),
bootstrapper `pykd.dll` и модуль установки `pykd.windbg`.
Дистрибутив называется `pykd4`, версия берётся из `CMakeLists.txt`.

Debugger/DIA-DLL (`dbgeng`, `dbghelp`, `DbgModel`, `symsrv`, `srcsrv`, `msdia140`)
берутся из `bin` пакета `kdlibcpp` vcpkg (`build/<preset>/vcpkg_installed/x64-windows/bin`),
как и при запуске тестов. Путь можно переопределить опцией `--debuggers`.

### Установка в WinDbg

```powershell
python -m pykd.windbg install
```

Команда находит x64-каталоги расширений WinDbg (`...\Debuggers\x64\winext` и
`%LocalAppData%\Dbg\EngineExtensions`), копирует туда `pykd.dll` и печатает
команды для WinDbg (`.load pykd`, `!pykd.info`, `!pykd.py -3.14 ...`).
Если каталогов нет или нет прав на запись, DLL кладётся в
`%LocalAppData%\pykd4\windbg` и печатается `.load` с полным путём. Опции:
`--extension-dir DIR` (свой каталог), `--dry-run`, `--dll PATH`.

Важно: pykd-ext ищет Python в реестре (`SOFTWARE\Python\PythonCore`), поэтому
`pykd4` должен быть установлен в зарегистрированный системный интерпретатор
(не venv); команда выводит список найденных интерпретаторов и предупреждение,
если текущий Python не подходит. В WinDbg версия выбирается через
`!pykd.py -3.14 ...` или `!pykd.info`.

`pykd.dll` берётся из того же build-каталога (`build/<preset>/Release/pykd.dll`)
и собирается из submodule `external/pykd-ext`; путь переопределяется `--pykd-ext`.
MIT-лицензия pykd-ext включается в пакет из `external/pykd-ext/LICENSE`.

## Тесты

CMake запрашивает список тестов у pytest (`pytest --collect-only`) и регистрирует
каждый тест отдельным CTest-тестом, поэтому CMake Tools в VS Code показывает их в
Testing-панели и запускает по одному с полным выводом.

```powershell
ctest --preset py314
ctest --preset py315
```

Тесты запускаются параллельно (`execution.jobs = 8` в test-пресетах). В VS Code
CMake Tools по умолчанию выполняет их последовательно — включите параллельный
запуск в настройках: `"cmake.ctest.allowParallelJobs": true` и
`"cmake.ctest.parallelJobs": 0` (0 — по числу ядер).

Интерпретатор и venv выбираются по пресету (`py -3.14`/`py -3.15`,
`build/<preset>/test-venv`). Медленные тесты (компиляция clang/DIA) помечены
`slow` и по умолчанию исключены; полный набор: `pytest -m slow`.

## Ссылки

* pykd (эталон API): <https://gitflic.ru/project/ussrhero/pykd>
* kdlibcpp: <https://gitflic.ru/project/ussrhero/kdlibcpp>
* pykd-ext (bootstrap-хост для WinDbg): <https://gitflic.ru/project/ussrhero/pykd-ext>
