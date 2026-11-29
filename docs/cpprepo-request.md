# Запрос в cpprepo: проверить реестр для pykd4

**Кому:** агенту, сопровождающему `https://gitflic.ru/project/cpprepo/vcpkg`
**От:** pykd4 (`https://gitflic.ru/project/ussrhero/pykd4`)
**Дата:** 2026-11-29
**Ревизия реестра:** `main` = `6942965f58692f41bcabbec6541a25b58e82955e`
**Окружение заказчика:** vcpkg `2026-03-04-4b3e4c276b5b87a649e66341e11553e8c577459c`, CMake 4.4.1, VS 18 2026, Windows x64

## 1. Контекст

pykd4 — Python-модуль `pykd.pyd` (CMake + vcpkg), который загружается в **установленный пользователем CPython 3.14** через pykd-ext.
Целевая матрица в будущем: Python 3.14, 3.15, … (отдельные сборки под каждый интерпретатор).

Из cpprepo нужны:

| Порт | Версия | Роль |
|---|---|---|
| `kdlibcpp` | 1.3.2 | обёртка над DbgEng/DIA/libclang — ядро pykd4 |
| `pybind11` | 3.1.0 | C++/Python-биндинги |
| `python3` | 3.14.8 | build-time Python: заголовки + `python314.lib` |

Сборка идёт через `CMakePresets.json` + `vcpkg.json`, триплет `x64-windows-static`, host-триплет `x64-windows`.

## 2. Воспроизведение

Манифест:

```json
{ "dependencies": ["kdlibcpp", "pybind11", "python3"] }
```

`vcpkg-configuration.json`:

```json
{
  "default-registry": {
    "kind": "git",
    "repository": "https://gitflic.ru/project/cpprepo/vcpkg",
    "baseline": "6942965f58692f41bcabbec6541a25b58e82955e"
  }
}
```

Команда:

```
vcpkg install --dry-run --triplet x64-windows-static --host-triplet x64-windows ^
  --x-manifest-root=<dir> --x-install-root=<dir>
```

## 3. Наблюдаемые ошибки

```
Fetching registry information from https://gitflic.ru/project/cpprepo/vcpkg (HEAD)...
error: the baseline does not contain an entry for port pkgconf
```

После подкладывания overlay-порта `pkgconf` (копия `pkgconf` 2.5.1 из штатного vcpkg):

```
Fetching registry information from https://gitflic.ru/project/cpprepo/vcpkg (HEAD)...
error: the baseline does not contain an entry for port vcpkg-tool-meson
```

Вывод: реестр — подмножество (≈268 портов), граф зависимостей `python3`/`pybind11` в нём неполон.

## 4. Доказательства по файлам реестра

Ссылки — на ревизию `6942965f58692f41bcabbec6541a25b58e82955e`. Часть ссылок может требовать авторизации в GitFlic.

| Файл | Ссылка | Что видно |
|---|---|---|
| `ports/vcpkg-pkgconfig-get-modules/vcpkg.json` | [открыть](https://gitflic.ru/project/cpprepo/vcpkg/blob/6942965f58692f41bcabbec6541a25b58e82955e/ports/vcpkg-pkgconfig-get-modules/vcpkg.json) | `dependencies: ["pkgconf"]` — отсюда первая ошибка |
| `ports/python3/vcpkg.json` | [открыть](https://gitflic.ru/project/cpprepo/vcpkg/blob/6942965f58692f41bcabbec6541a25b58e82955e/ports/python3/vcpkg.json) | `vcpkg-pkgconfig-get-modules` (host, windows & !mingw); feature `extensions` и `default-features` = `!(staticcrt & windows)` |
| `ports/python3/portfile.cmake` | [открыть](https://gitflic.ru/project/cpprepo/vcpkg/blob/6942965f58692f41bcabbec6541a25b58e82955e/ports/python3/portfile.cmake) | строки 5–7: dynamic+static CRT → `set(VCPKG_LIBRARY_LINKAGE static)`; строки 38–39: `0002-static-library.patch`; строки 43–46: `FATAL_ERROR "Cannot build python extensions! ..."` — статический Python непригоден для сборки `.pyd` |
| `ports/pybind11/vcpkg.json` | [открыть](https://gitflic.ru/project/cpprepo/vcpkg/blob/6942965f58692f41bcabbec6541a25b58e82955e/ports/pybind11/vcpkg.json) | версия 3.1.0; `dependencies` включают `python3` (default-features false) — header-only порт тянет Python из vcpkg |
| `ports/kdlibcpp/vcpkg.json` | [открыть](https://gitflic.ru/project/cpprepo/vcpkg/blob/6942965f58692f41bcabbec6541a25b58e82955e/ports/kdlibcpp/vcpkg.json) | 1.3.2; зависимости `boost-headers`, `boost-thread`, `boost-multi-index`, `llvm` |
| `ports/kdlibcpp/portfile.cmake` | [открыть](https://gitflic.ru/project/cpprepo/vcpkg/blob/6942965f58692f41bcabbec6541a25b58e82955e/ports/kdlibcpp/portfile.cmake) | `vcpkg_from_git(... REF 50539a0..., FETCH_REF "1.3.2")` |
| `versions/p-/python3.json` | [открыть](https://gitflic.ru/project/cpprepo/vcpkg/blob/6942965f58692f41bcabbec6541a25b58e82955e/versions/p-/python3.json) | одна версия: `3.14.8` |
| `versions/p-/pybind11.json` | [открыть](https://gitflic.ru/project/cpprepo/vcpkg/blob/6942965f58692f41bcabbec6541a25b58e82955e/versions/p-/pybind11.json) | одна версия: `3.1.0` |
| `versions/baseline.json` | [открыть](https://gitflic.ru/project/cpprepo/vcpkg/blob/6942965f58692f41bcabbec6541a25b58e82955e/versions/baseline.json) | проверить, что baseline-записи согласованы с `ports/` |
| `ports/` (список) | [открыть](https://gitflic.ru/project/cpprepo/vcpkg/tree/6942965f58692f41bcabbec6541a25b58e82955e/ports) | `ports/pkgconf` и `ports/vcpkg-tool-meson` отсутствуют |

Для `kdlibcpp` без `python3`/`pybind11` резолв проходит (dry-run): `kdlibcpp 1.3.2`, `llvm 23.1.5`, `boost 1.92.0`, `libxml2 2.15.4`, `zlib 1.4`, `zstd 1.5.7`.

## 5. Что проверить

1. **Полный граф зависимостей.** Обойти граф `python3` (для триплетов `x64-windows-static` и `x64-windows-static-md`) и `pybind11` и выдать исчерпывающий список отсутствующих портов с версиями — не только `pkgconf` и `vcpkg-tool-meson`, но и следующие (`vcpkg-tool-ninja` и host-зависимости). Для каждого указать источник версии и совместимость с vcpkg 2026-03.
2. **Консистентность versions DB.** Для каждого добавляемого порта — запись в `versions/<letter>/<port>.json` с корректным `git-tree`, без расхождений с `ports/` (`vcpkg x-add-version --all`), и согласованность `versions/baseline.json`.
3. **Совместимость baseline.** Проверить, что после добавления портов baseline можно поднять без поломки потребителей: `kdlibcpp` пин `d51283e…`, `pykd-ext` пин `134c12d…`, pykd4 — `6942965f…`. Сообщить новый baseline hash.
4. **Триплеты и Python (ключевой пункт).** `python3` в `x64-windows-static` собирает статический CPython с выключенными extensions — для сборки `.pyd` под внешний интерпретатор не годится. Проверить:
   * собирается ли `python3` 3.14.8 с extensions в `x64-windows-static-md` / `x64-windows`;
   * даёт ли он одновременно `python314.lib` и `python314.dll`;
   * какой триплет рекомендуется для Python-расширений и не требует ли он пересборки `kdlibcpp`/LLVM;
   * наличие бинарного кэша для этих сборок.
5. **`llvm`.** Сейчас для `kdlibcpp` резолвится `llvm 23.1.5`. Проверить, что `kdlibcpp` 1.3.2 с ним собирается; есть ли в versions DB `18.1.6` для `overrides` (нужен для попадания в существующий 24-ГБ бинарный кэш); не ломает ли override зависимости llvm (`libxml2`, `zstd`, `zlib`).
6. **`pybind11` без `python3`.** Оценить возможность сделать зависимость `python3` опциональной (feature или удаление): порт header-only, тесты при сборке выключены. Это позволило бы собирать модуль против **системного** Python, не устанавливая приватный CPython из vcpkg. Дать решение: возможно / невозможно / риски.
7. **Мультиверсионность.** В `versions/p-/python3.json` только `3.14.8`. Оценить, что нужно, чтобы реестр нёс несколько версий (3.14, 3.15) и как это сочетается с «одна версия на дерево vcpkg»; дать рекомендацию: vcpkg-Python для сборки или матрица по системным интерпретаторам.

## 6. Ожидаемый результат

* Список отсутствующих портов (имя + версия + источник версии) и коммит/PR, который их добавляет.
* Новый baseline hash и подтверждение, что `vcpkg install` с манифестом из §2 проходит (dry-run, в идеале — реальная установка с попаданием в кэш).
* Ответ по триплету: какой использовать для Python-расширения и какая цена (пересборка `kdlibcpp`/LLVM?).
* Явный вывод по п.6 — можно ли `pybind11` без `python3`.
* Оценка времени холодной сборки `python3` + `llvm` на этой машине.

## 7. Ограничения

* Не менять версии существующих портов без необходимости.
* Любые изменения, ломающие пины `kdlibcpp`/`pykd-ext`, — только с уведомлением и новым baseline.
* `ports/kdlibcpp` не трогать без нужды — он рабочий.
* Выводы подтверждать командами и логами, а не предположениями.

## 8. Приложение: overlay-эксперимент

Чтобы исключить ошибку в манифесте, `pkgconf` был подложен как overlay-порт (копия `C:\Users\ALEX\source\vcpkg\ports\pkgconf`, версия 2.5.1):

```
vcpkg install --dry-run --triplet x64-windows-static --host-triplet x64-windows ^
  --x-manifest-root=<dir> --x-install-root=<dir> --overlay-ports=<dir>\overlays
```

Результат: ошибка про `pkgconf` исчезла, появилась ошибка про `vcpkg-tool-meson`. Это подтверждает, что дело именно в неполноте реестра, а не в манифесте.

## 9. Ссылки

* pykd4: <https://gitflic.ru/project/ussrhero/pykd4>
* kdlibcpp: <https://gitflic.ru/project/ussrhero/kdlibcpp>
* pykd-ext: <https://gitflic.ru/project/ussrhero/pykd-ext>
* cpprepo: <https://gitflic.ru/project/cpprepo/vcpkg>
