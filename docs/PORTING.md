# План порта API

Обновлено: 2026-12-20. Источник истины — `docs/api.json` (pykd 0.3.4.15) и
`tools/implemented.txt` (реализовано вручную).

## Текущий прогресс

| | Всего | Готово |
|---|---|---|
| Функции модуля | 211 | **209** |
| Классы | 49 | **49** (33 вручную + 16 enum-констант) |
| Тесты | — | **197 быстрых + 5 slow**, зелёные |

API портирован, кроме намеренно исключённых методов; батчи ниже сохранены как история работ. В
рукописном коде не осталось заглушек `NotImplementedError` (кроме
сгенерированных конструкторов enum-классов — они не инстанцируются и в
эталоне). Отложенные задачи — в конце файла.

Намеренно исключены из публичной поверхности `addSyntheticModule` и
`removeSyntheticModule`: в kdlibcpp 1.3.6 они заменены на `NOT_IMPLEMENTED()`
из-за регрессии dbgeng 10.0.28000 (`E_INVALIDARG`). Синтетические символы
(`addSyntheticSymbol`, `removeSyntheticSymbol`, `syntheticSymbol`) поддерживаются.

## Батчи (порядок по зависимостям)

### Батч 1 — `typeInfo` (45 методов) + фабрики типов

- [ ] `typeInfo(name)` → `kdlib::loadType(name)`; методы: `name`, `scopeName`,
      `size`, `fields`, `field`, `fieldName`, `fieldOffset`, `staticOffset`,
      `hasField`, `isStaticField`, `isConstField`, `bitOffset`, `bitWidth`,
      `isArray/isPointer/isVoid/isBase/isUserDefined/isConstant/isEnum/isBitField/
      isFunction/isVtbl/isNoType/isTemplate`, `ptrTo`, `deref`, `arrayOf`,
      `baseClass`, `baseClassOffset`, `baseClasses`, `getNumberBaseClasses`,
      `getNumberFields`, `getNumberMethods`, `method`, `methodName`, `methods`,
      `members`, `getCallingConvention`, `getClassParent`, `getTemplateArgs`,
      `append`, `hasMethod`, `getTypedVar` (заглушка до батча 2);
- [ ] `module.type(name)` — заменить заглушку;
- [ ] `createStruct`, `createUnion`, `defineFunction` (`kdlib::defineStruct/defineUnion/defineFunction`);
- [ ] `getTypeFromSource`, `getTypeInfoProviderFromSource`, `getTypeInfoProviderFromPdb`,
      классы `typeInfoProvider`, `typeInfoProviderIterator`.

**Готово, когда:** `pykd.typeInfo(...)`/`module.type(...)` дают корректные поля/смещения
на `targetapp`, есть pytest на `classChild`; тесты legacy `typeinfo` (50) не хуже эталона.

### Батч 2 — `typedVar` (21 метод) + списки/массивы

- [ ] `typedVar(...)` (адрес/имя/тип/prototype), `getLocation`, `getAddress`,
      `getDebugStart/End`, `sizeof`, `fieldOffset`, `getNumberFields`, `field`
      (по имени/индексу), `setField`, `hasField`, `method`, `hasMethod`, `deref`,
      `rawBytes`, `type`, `castTo`, `call`, `__getattr__/__setattr__`, `__len__`;
- [ ] `module.typedVar*`, `typedVarList`, `typedVarArray`, `containingRecord`;
- [ ] `baseTypes` (16 констант-`typeInfo`), `typeInfo.getTypedVar`;
- [ ] `typedVarIterator`.

**Готово, когда:** legacy `typedvar` (63) ведёт себя как эталон.

### Батч 3 — объектная модель `targetSystem` / `targetProcess` / `targetThread`

- [ ] классы: `targetSystem` (14), `targetProcess` (22+4 свойства),
      `targetThread` (6+9 свойств), `systemVersion` (5 свойств);
- [ ] функции: `attachProcess`, `attachKernel`, `getCurrentProcess(Id)`,
      `getCurrentThread(Id)`, `setCurrentProcess(Id)`, `setCurrentThread(Id)`,
      `getProcess*` (Id/Offset/SystemID/ExeName/Threads), `getThread*`,
      `getNumberProcesses/Threads`, `getTargetProcesses`, `getLocalProcesses`,
      `getImplicitProcess/Thread`, `setImplicitProcess/Thread`, `getIP/SP/FP`,
      `setIP/SP/FP`, `getFrameNumber`, `getNumberRegisters`, `getRegisterName`,
      `getModulesList`, `getSystemVersion`, `pageSize`, `is64bitSystem`,
      `isKernelDebugging`, `currentTime`, `systemUptime`, `isWindbgExt`.

**Готово, когда:** legacy `targetprocess` (5) зелёный, есть pytest на
`targetSystem.currentProcess()`, `process.threads`, `thread.systemID`.

### Батч 4 — символы, пути, провайдеры

- [ ] `getSymbolPath/setSymbolPath/appendSymbolPath`, `getSrcPath/setSrcPath/appendSrcPath`,
      `getSourceFile`, `getSourceFileFromSrcSrv`, `getSourceLine`,
      `findSymbol`, `findSymbolAndDisp`, `getOffset`;
- [ ] `addSyntheticSymbol`, `addSyntheticModule`, `removeSyntheticSymbol`,
      `removeSyntheticModule`, `syntheticSymbol`;
- [ ] `symbolProvider`, `symbolIterator`, `typeInfoProvider` (уже в батче 1);
- [ ] `getExtensionSearchPath`, `setSymSrvDir`, `loadExt`, `removeExt`, `callExt`.

**Готово, когда:** `moduletest`/`synsymtest` (23+3) не хуже эталона.

### Батч 5 — стек и локальные переменные

- [ ] `stackFrame` (8+10), `getStack`, `getFrame`, `resetFrame`, `setFrame`,
      `getLocals`, `getLocal`, `getParams`, `getParam`, `pushStack/popStack`,
      `stackAlloc/stackFree`, `isLocalKernelDebuggerEnabled`.

**Готово, когда:** legacy `stacktest` (10) не хуже эталона (часть тестов требует дампов).

### Батч 6 — события, исключения, вывод

- [ ] `debugEvent`, `exceptionInfo`, `eventHandler` (14), `getLastEvent`,
      `getLastException`; `eventType/eventResult/enum` (константы уже есть);
- [ ] `dbgCommand/expr/evalExpr/callExt`, `dprint/dprintln/dinput`,
      `getOutputMask/setOutputMask`, `setStatusMessage`; классы `dout` (4+2), `din` (1+2).

**Готово, когда:** legacy `eventtest` (2), `dbgcmd` (2), `ehloadtest` (1) не хуже эталона.

### Батч 7 — брейкпоинты

- [ ] `breakpoint` (5), `getBp`, `setBp`, `removeBp`, `removeAllBp`,
      `getNumberBreakpoints`, `breakpointAccess` (константы есть).

**Готово, когда:** legacy `breakpoint` (19) не хуже эталона.

### Батч 8 — дизассемблер и CPU

- [ ] `disasm` (13), `cpu` (2+3), `getCPUType/getCPUMode/setCPUMode/switchCPUMode`,
      `getRegisterName`, `reg/setReg`, `rdmsr/wrmsr`, `callFunctionByAddr/Ptr/Raw`,
      `step/stepin/stepout/trace`, `sourceStep/sourceStepOver`.

### Батч 9 — heap и tagged

- [ ] `targetHeap`, `targetHeapIterator`, `enumTagged`, `loadTaggedBuffer`.

### Батч 10 — память: запись, указатели, Va-атрибуты

- [ ] `writeBytes/Words/DWords/QWords`, `writeSign*`, `writeFloats/Doubles`,
      `writeCStr/writeWStr`, `setByte/Word/DWord/QWord`, `setSign*`,
      `setFloat/Double`, `setPtr`;
- [ ] `ptrByte/Word/DWord/QWord/MWord`, `ptrSign*`, `ptrFloat/Double`, `ptrPtr`,
      `ptrSize`, `sizeof`;
- [ ] `searchMemory`, `findMemoryRegion`, `getVaProtect/State/Type/Attributes`,
      `isVaRegionValid`, `isValid`;
- [ ] `bugCheckData`, `FixedFileInfo` + `module.getFixedFileInfo`, `writeDump`,
      `closeDump`, `remoteConnect`, `loadExt/removeExt/callExt`.

## Порядок работы

1. Один батч = один шаг: реализация + pytest, затем остановка и отчёт.
2. После каждого батча — прогон `ctest --preset py314` и (по возможности)
   соответствующего legacy-модуля против эталона.
3. Батч считается закрытым, когда его pytest-тесты зелёные и legacy-модуль
   не хуже baseline.

## Отложено до конца работ

- [x] Проверка `dprint`/`dprintln` под отладчиком (`cdb` + pykd-ext).
      Причина была не в хост-клиенте: эталонный `pykd.dprint` пишет в
      Python-`sys.stdout` (`write`, а при `dml` — `writedml`), а не вызывает
      `kdlib::dprint`. Исправлено; под cdb с pykd-ext вывод виден.
      pykd-ext под Python 3.14 починен отдельным коммитом в его репозитории:
      fallback на `fopen` вместо удалённого `_Py_fopen` и запуск файла скрипта
      через `PyRun_String`.
