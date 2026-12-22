# План pykd4

Обновлено: 2026-12-06.

## 1. Цель и границы

**Цель:** Python-API pykd4 совместим с pykd 0.3.4.15 — те же имена функций, классов,
методов, аргументы, возвращаемые типы и исключения.

**В границах:**

* Python 3.14 и 3.15 (x64).
* pykd4 — **только CPython-расширение** `pykd.pyd`; интеграцию с WinDbg выполняет
  pykd-ext, который поднимает интерпретатор и делает `import pykd`.
  WinDbg-экспортов (`DebugExtensionInitialize` и т.п.) в pykd4 нет.
* Python-SDK берётся из vcpkg-портов `python314` (3.14.3) и `python315` (3.15.2):
  заголовки + import-библиотеки официальных сборок python.org, без интерпретатора.
* Сборка через CMake + `CMakePresets.json` + vcpkg (реестр cpprepo),
  триплет `x64-windows` (динамический CRT).

**Вне границ:** Python 2.x и 3.5–3.13, x86, free-threaded (3.14t), стабильный ABI
(`Py_LIMITED_API`), собственные WinDbg-экспорты.

## 2. Стек

| Компонент | Выбор |
|---|---|
| Биндинги | pybind11 3.1.0 (header-only, `PYBIND11_NOPYTHON=ON`) |
| Отладчик | kdlibcpp 1.3.2 (vcpkg-порт `kdlibcpp`, реестр cpprepo) |
| Python | SDK-порты `python314` / `python315` |
| Сборка | CMake ≥ 3.30, VS 18 2026, пресеты `py314` / `py315` |
| Тесты | pytest в CTest (`ctest --preset py314/py315`), venv на пресет |
| Фикстура | `tests/targetapp` (exe + PDB + заголовки) |

Почему pybind11, а не nanobind: перенос Boost.Python-кода ближе, лучше поддержаны
`__getattr__`/`__setattr__`, итераторы, кастомные caster'ы и переинициализация
интерпретатора. Оба порта есть в cpprepo, переход возможен позже.

## 3. Приёмка: что считается истиной

1. **Инвентарь API** — `docs/api.json`, снят с реального `pykd 0.3.4.15`
   (`py -3.9`, `tools/dump_api.py`): 211 функций, 49 классов. Тест паритета
   проверяет наличие всех имён и членов.
2. **Поведение реализованного** — pytest-тесты (`tests/*_test.py`); для каждой
   порции API пишем тесты сразу, а не после.
3. **Дифференциальные проверки** — там, где эталон стабилен: enum-значения,
   строки ошибок, коды возврата.
4. **`tests/legacy` — справочный корпус, не CI-gate.** 279 тестов старого pykd
   используются как подсказка о сценариях и как источник регрессий, но часть из
   них устарела (ссылается на несуществующие символы/имена API). Запуск —
   вручную: `tools/run_legacy.py`, сравнение с baseline — `tools/legacy_baseline.py`.

## 4. Текущий статус

**Сделано:**

* git-репозиторий и upstream на GitFlic; рабочее соглашение (`AGENTS.md`).
* Каркас сборки: vcpkg-манифест (cpprepo), пресеты `py314`/`py315`,
  сборка `pykd.pyd` против SDK-портов; импорт в CPython 3.14.3 и 3.15.2.
* Инвентарь API (`docs/api.json`, `docs/API.md`) и генератор стабов
  (`tools/gen_stubs.py`): все 211 функций и 49 классов зарегистрированы,
  вызов даёт `NotImplementedError`.
* Реальные реализации: иерархия исключений (`DbgException` и подклассы,
  транслятор kdlib → Python), `startProcess`, `loadDump`, `initialize`,
  `deinitialize`, `go`, `killProcess`/`killAllProcesses`, `detach*`,
  `isDumpAnalyzing`, `getDumpType`, `getDumpFormat`.
* Тесты: 67 pytest (импорт, линковка kdlib, паритет имён, исключения,
  жизненный цикл, фикстура).
* Фикстура `tests/targetapp`: exe + PDB + `include/test/*.h`; собирается рядом
  с `pykd.pyd`; символы проверены через `dbghelp` (`helloStr`, `g_classChild`, …).
* Legacy-инструменты: `tools/run_legacy.py` (`--reference`, `--target-mode`),
  `tools/legacy_baseline.py`.

**Известные факты по legacy (эталон 0.3.4.15):**

* baseline на C++20-фикстуре: 192 из 244 тестов проходят;
* после перевода фикстуры на C++14: `stacktest` 10/10, `typedvar` 61/63,
  `typeinfo` 48/50, `dbgcmd` 1/2 (полный baseline нужно переснять);
* «лживые» тесты подтверждены: `basetest` (API 0.0.x), `intbase`
  (`numVariant` не инстанцируется), `clienttest` (`getPageSize` вместо
  `pageSize`), `dbgcmd` (`targetapp!g_ulonglongValue` нет в исходниках kdlibcpp);
* `moduletest` и `pykdtest` зависают без summary — требуют отдельного разбора.

## 5. Этапы

* **M0 — каркас сборки.** Готово.
* **M1 — инвентарь API и тесты паритета.** Готово.
* **M2 — ядро (в работе).** Готово: исключения, запуск/загрузка дампа,
  жизненный цикл. Дальше: `module` + `load*` (memtest-сценарии), затем
  `numVariant`, `dout`/`din`.
* **M3 — объектная модель:** `targetSystem`, `targetProcess`, `targetThread`,
  `typeInfo`, `typedVar`, `targetHeap`, `stack`, `disasm`, `cpu`, `breakpoint`.
* **M4 — события и отладка:** `debugEvent`, обработчики, `step*`, `evalExpr`,
  символы/исходники, `writeDump`/`closeDump`.
* **M5 — упаковка:** артефакты, исключение applocal-копий `python314.dll`,
  инструкция установки, проверка в WinDbg/pykd-ext.

## 6. Риски

| Риск | Смягчение |
|---|---|
| `/std:c++20` ломает PDB фикстуры (пропадают символы анонимных структур и тела функций) | `targetapp` собирается с `CXX_STANDARD 14`, `/Od /Ob0 /Zi`, `/OPT:NOREF` |
| vcpkg-порт `pybind11` тянет приватный `python3` (openssl, sqlite3, bzip2) | принять как издержки; предложение в cpprepo — сделать зависимость опциональной |
| applocal кладёт `python314.dll` рядом с `pykd.pyd` | отключить applocal/исключить python-DLL на этапе упаковки |
| venv на 3.9 не грузит дампы (`OpenDumpFileWide` → 0x80004002), глобальный 3.9 грузит | для эталона использовать глобальный Python 3.9 |
| Долгая сборка LLVM | бинарный кэш vcpkg (`C:\b\vcpkg-modern`) |

## 7. Открытые вопросы

1. CI (GitFlic) с `ctest --preset py314/py315` и кэшем vcpkg.
2. Нужна ли публикация в PyPI (по аналогии с `pip install pykd`).
3. Нужна ли поддержка x86.
4. Разбирать ли зависания `moduletest`/`pykdtest` (может быть реальное отличие
   в `module.__getitem__`/`go`).

## 8. Известные проблемы

* **`removeExt`/`callExt` не проверяют handle.** Обе функции принимают
  произвольное число без валидации диапазона/существования и передают его
  в dbgeng (`removeExtension`/`callExtension`). Неверный handle приводит
  к падению/terminate процесса-хоста (WinDbg, cdb, Python). Это архитектурно
  небезопасное API: нужна проверка handle в pykd4 до вызова dbgeng и/или
  безопасная обработка ошибок без аварийного завершения процесса.
* **Старый dbgeng (10.0.15063.x) не подключается по KDNET к Windows 11 24H2
  (26100).** Проверено старым `kd.exe` 10.0.15063.468 из официального Windows
  SDK 15063.468: команда `kd.exe -k net:port=50001,key=1.1.1.1` в цикле пишет
  `KDNET protocol version unsupported. You need to upgrade your debugger.` и
  `Bad packet sent from 169.254.212.64.` (лог:
  `C:\Users\ALEX\source\repos\pykd-mcp\.scratch\old-windbg\kd-old.out`). Это не
  баг `attachKernel`: в legacy pykd 0.3.4.15 и pykd4 обёртка идентична —
  `kdlib::attachKernel` вызывает `AttachKernelWide`, затем
  `WaitForEvent(INFINITE)`. kdlib не показывает вывод движка, поэтому
  `pykd.attachKernel` просто зависает. Исходный `dbgeng.dll` в пакете pykd4 —
  10.0.15063.400. Рабочее решение: в venv pykd заменить `dbgeng.dll` на
  10.0.26100.6584 из Windows SDK x64, а также `dbghelp.dll` на 26100.7705,
  `DbgModel.dll` на 26100.6584, `symsrv.dll` и `srcsrv.dll` на 26100.7705.
  После замены и перезагрузки цели `attachKernel` в pykd4 4.0.1 сработал:
  target kernel, execution Break, `nt!DbgBreakPointWithStatus`, Kernel Version
  26100 MP (1 procs) Free x64, 1 CPU. Новый `kd.exe` 26100 подключается,
  старый — нет.
