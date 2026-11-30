# targetapp — debuggee fixture

`targetapp.exe` — тестовая цель, против которой работают оба набора тестов
(`tests/` на pytest и `tests/legacy/` — эталонный корпус старого pykd).

## Происхождение

Скопировано из проекта [kdlibcpp](https://gitflic.ru/project/ussrhero/kdlibcpp)
(тег 1.3.2, MIT License, Copyright (c) 2017 kdlibcpp):

| Откуда | Куда |
|---|---|
| `kdlib/tests/targetapp/*.{cpp,h}` | `source/` |
| `kdlib/tests/comdate/testfunc.cpp`, `testvars.cpp` | `source/` |
| `kdlib/include/test/testfunc.h`, `testvars.h` | `include/test/` |

Логика и флаги сборки сохранены: `/Od /Zi`, `/DEBUG /OPT:NOREF`. Отличия от
исходника (только инфраструктурные, не логика):

- удалён PCH-шим `stdafx.h`/`stdafx.cpp` и `targetver.h` — pykd4 не использует
  прекомпилированные заголовки; из исходников убраны только строки
  `#include "stdafx.h"`;
- исходники перекодированы из cp1251 в UTF-8 (русские комментарии сохранены) —
  поэтому не нужен `/source-charset`, достаточно глобального `/utf-8`.

## Зачем

Тесты читают из цели известные символы: `helloStr`, `helloWStr`, `ucharArray`,
`ushortArray`, функции `CdeclFunc*`, структуры/типы для `typedvar`/`typeinfo`.
Для этого рядом с `targetapp.exe` должен лежать `targetapp.pdb` — он собирается
вместе с exe и попадает в тот же каталог, что и `pykd.pyd`
(`build/<preset>/<Config>/`).

Python-тесты получают пути через фикстуры `conftest.py`:

| Фикстура | Значение |
|---|---|
| `targetapp_exe` | `build/<preset>/<Config>/targetapp.exe` |
| `targetapp_pdb` | `build/<preset>/<Config>/targetapp.pdb` |
| `targetapp_include` | `tests/targetapp/include` — для тестов компиляции исходников |
| `targetapp_source` | `tests/targetapp/source` |

Переопределить каталог сборки можно переменной `PYKD_TARGETAPP_EXE`.

## Обновление

Фикстура заморожена: при обновлении kdlibcpp файлы нужно синхронизировать
вручную и пересобрать. Логику тестовой цели не меняем — иначе эталонный корпус
`tests/legacy` перестанет быть эталоном.
