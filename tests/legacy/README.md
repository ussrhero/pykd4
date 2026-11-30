# Legacy pykd tests (acceptance corpus)

Эти файлы скопированы **без изменений** из старого проекта pykd:

```
C:\Users\ALEX\source\repos\pykd\test\scripts   (pykd 0.3.4.x, MIT)
```

## Зачем они здесь

Это эталонное поведение pykd: **279 тестов** в 25 модулях (`unittest`). Пока порт не
готов, запускать их нельзя. Когда весь корпус станет зелёным на pykd4 — перенос
функциональности считается завершённым, и каталог `tests/legacy` удаляется.

Новые тесты пишутся параллельно на pytest в `tests/` и не смешиваются с этим
каталогом: `pytest.ini` исключает `tests/legacy` из обычного прогона.

## Как корпус устроен

* `pykdtest.py` — раннер: `pykd.initialize()` → `startProcess(targetapp.exe)` →
  `pykd.go()` → наборы `unittest` → `killProcess`.
* `target.py` — глобальные координаты цели (`appPath`, `module`, `moduleName`,
  `processId`).
* `testutils.py` — вспомогательные контекст-менеджеры.
* Остальные файлы — сами наборы (`memtest`, `moduletest`, `typedvar`, …).

## Что нужно, чтобы запустить

1. `targetapp.exe` + PDB из `kdlibcpp` (`kdlib/tests/targetapp`) — цель с известными
   символами (`helloStr`, `ucharArray`, …).
2. Реализованный API, которого касаются модули: `initialize`, `go`,
   `killProcess`/`killAllProcesses`, `module(...)`, `load*`, `typedVar`,
   `typeInfo`, `targetProcess`/`targetThread`, `stack`, breakpoints и т.д.
3. Для dump-тестов (`arm*`) — соответствующие дампы; в репозитории их нет.

## Правила работы с каталогом

* Логику тестов не менять — это эталон.
* Допустимы только минимальные адаптации путей/окружения, если без них тест
  нельзя запустить; каждая такая правка должна быть отмечена в истории.
* Пока API не готов, модуль просто не запускается; «зелёный legacy» — критерий
  завершения порта, а не текущий статус.
