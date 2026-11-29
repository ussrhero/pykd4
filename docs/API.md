# API pykd4

Статус: **WIP (M1)**. Файл заполняется генератором `tools/extract_api.py` из исходников эталонного pykd
(`C:\Users\ALEX\source\repos\pykd\pykd\*.cpp`), чтобы гарантировать паритет имён.

## Как читать

* «Эталон» — pykd 0.3.4.x.
* «pykd4» — статус в новой реализации: `—` не начато, `WIP`, `OK`, `N/A`.

## Классы (инвентаризация из эталона)

`baseTypes`, `breakpoint`, `cpu`, `debugEvent`, `din`, `disasm`, `dout`, `numVariant`,
`stackFrame`, `symbolIterator`, `symbolProvider`, `targetHeap`, `targetHeapIterator`,
`targetProcess`, `targetSystem`, `targetThread`, `typedVarIterator`, `typeInfoProvider`,
`typeInfoProviderIterator`, а также регистрируемые отдельно `module`, `typedVar`, `typeInfo`.

## Модульные функции

Полный список (≈48+ имён, с перегрузками — больше) будет получен автоматически на M1.
Ключевые группы:

* процесс/поток: `attachProcess`, `setCurrentThread`, `getIP/setIP`, `getSP/setSP`, `getFP/setFP`;
* символы: `findSymbolAndDisp`, `getSymbolPath/setSymbolPath/appendSymbolPath`, `addSyntheticSymbol`;
* типы: `typedVar`, `typedVarList`, `typedVarArray`, `containingRecord`, `enumTagged`;
* дампы: `closeDump`, `getDumpType`, `getDumpFormat`;
* отладка: `stepout`, `sourceStep`, `sourceStepOver`, `getLastEvent`, `getLastException`;
* вывод: `dinput`, `setStatusMessage`, `getOutputMask`, `setOutputMask`.

## Таблица паритета

| Имя | Эталон | pykd4 | Примечание |
|---|---|---|---|
| — | — | — | заполняется на M1 |
