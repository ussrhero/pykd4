# pykd4

PyKD 4 — новая реализация [pykd](https://gitflic.ru/project/ussrhero/pykd) для WinDbg.

Цель проекта — **тот же Python API**, что у pykd 0.3.4.x, но на современном стеке:

| Компонент | Выбор |
|---|---|
| Python | 3.14 (x64) |
| Язык | C++20, MSVC v145 (VS 18 2026) |
| Сборка | CMake ≥ 3.30 + `CMakePresets.json` |
| Зависимости | vcpkg (manifest mode), реестр [cpprepo](https://gitflic.ru/project/cpprepo/vcpkg) |
| Отладчик | [kdlibcpp](https://gitflic.ru/project/ussrhero/kdlibcpp) 1.3.2 (vcpkg-порт `kdlibcpp`) |
| Биндинги | [pybind11](https://github.com/pybind/pybind11) 3.1.0 (порт `pybind11`) |

Старый pykd остаётся в `C:\Users\ALEX\source\repos\pykd` как эталон API и **не изменяется**.

## Статус

Bootstrap: заложены репозиторий, план и решения по стеку. Код биндингов и сборка — по этапам из [docs/PLAN.md](docs/PLAN.md).

## Документация

* [docs/PLAN.md](docs/PLAN.md) — план, этапы, риски.
* [docs/API.md](docs/API.md) — инвентаризация публичного API (заполняется на M1).

## Ссылки

* pykd (эталон API): <https://gitflic.ru/project/ussrhero/pykd>
* kdlibcpp: <https://gitflic.ru/project/ussrhero/kdlibcpp>
* pykd-ext (bootstrap-хост для WinDbg): <https://gitflic.ru/project/ussrhero/pykd-ext>
