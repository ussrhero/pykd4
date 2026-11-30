# API pykd

Сгенерировано `tools/dump_api.py` из установленного **pykd 0.3.4.15** на CPython 3.9.11.

Источник: `pip install pykd` (колесо `cp39-none-win_amd64`), эталонный C++ — `pykd/pymod.cpp`.

* модульных функций: **211**
* классов: **49**
* прочих объектов (константы/enum-значения): **3**

## Функции

| Имя | Сигнатура | Описание |
|---|---|---|
| `addSyntheticModule` | `addSyntheticModule( (int)base, (int)size, (str)name [, (str)path]) -> None` | The addSyntheticModule function adds a synthetic module to the module list the debugger maintains for the current process |
| `addSyntheticSymbol` | `addSyntheticSymbol( (int)arg1, (int)arg2, (str)arg3) -> syntheticSymbol` | The addSyntheticSymbol function adds a synthetic symbol to a module in the current process Note: reloading the symbols for the module deletes all synthetic symbols associated with that module. |
| `addr64` | `addr64( (int)arg1) -> int` | Extend address to 64 bits formats |
| `appendSrcPath` | `appendSrcPath( (str)arg1) -> None` | Append current source path |
| `appendSymbolPath` | `appendSymbolPath( (str)arg1) -> None` | Append current symbol path |
| `attachKernel` | `attachKernel([  (str)connectOptions]) -> None` | Connect the debugger engine to a kernel target. If connectOptions is not specified - attach to the local kernel |
| `attachProcess` | `attachProcess( (int)pid [, (int)debugOptions]) -> int` | Attach debugger to a existing process |
| `breakin` | `breakin() -> None` | Break into debugger |
| `bugCheckData` | `bugCheckData() -> tuple` | Function reads the kernel bug check code and related parameters And return tuple: (code, arg1, arg2, arg3, arg4) |
| `callExt` | `callExt( (int)arg1, (str)arg2, (str)arg3) -> str` | Call a WinDBG extension's routine. Parameters: handle returned by loadExt; string command line |
| `callFunctionByAddr` | `` | object callFunctionByAddr(tuple args, dict kwds) : |
| `callFunctionByPtr` | `` | object callFunctionByPtr(tuple args, dict kwds) : |
| `callFunctionRaw` | `` | object callFunctionRaw(tuple args, dict kwds) : |
| `changeDebugOptions` | `changeDebugOptions( (int)arg1, (int)arg2) -> None` | Change debug options |
| `closeDump` | `closeDump([  (int)id]) -> None` | Close crash dump |
| `compareMemory` | `compareMemory( (int)offset1, (int)offset2, (int)length [, (bool)phyAddr]) -> bool` | Compare two memory buffers by virtual or physical addresses |
| `containingRecord` | `containingRecord( (int)arg1, (str)arg2, (str)arg3) -> typedVar` | Return instance of the typedVar class. It's value are loaded from the target memory.The start address is calculated by the same method as the standard macro CONTAINING_RECORD does |
| `createStruct` | `createStruct( (str)name [, (int)align]) -> typeInfo` | Create custom struct |
| `createUnion` | `createUnion( (str)name [, (int)align]) -> typeInfo` | Create custom union |
| `currentTime` | `currentTime() -> int` | Return the number of seconds since the beginning of 1970 |
| `dbgCommand` | `dbgCommand( (str)command [, (bool)suppressOutput [, (int)outputMask]]) -> object` | Run a debugger's command and return it's result as a string. You can set additional outputMaskif you want to get also error messages |
| `defineFunction` | `defineFunction( (typeInfo)returnType [, (callingConvention)callconv]) -> typeInfo` | Define custom function prototype |
| `deinitialize` | `deinitialize() -> None` | Deintialize debug engine, only for console mode |
| `detachAllProcesses` | `detachAllProcesses() -> None` | Detach from all process and resume all their threads |
| `detachProcess` | `detachProcess([  (int)id]) -> None` | Stop process debugging |
| `dinput` | `dinput( (str)arg1) -> None` | Provide input for debugger |
| `dprint` | `dprint( (str)str [, (bool)dml]) -> None` | Print out string. If dml = True string is printed with dml highlighting ( only for windbg ) |
| `dprintln` | `dprintln( (str)str [, (bool)dml]) -> None` | Print out string and insert end of line symbol. If dml = True string is printed with dml highlighting ( only for windbg ) |
| `enumTagged` | `enumTagged() -> list` | Return the list of secondary callback data IDs (as a strings) |
| `evalExpr` | `evalExpr( (str)expression [, (object)scope [, (typeInfoProvider)typeProvider]]) -> typedVar` | Evaluate C++ expression with typed information |
| `expr` | `expr( (str)expression [, (bool)cplusplus]) -> object` | Evaluate windbg expression |
| `findMemoryRegion` | `findMemoryRegion( (int)arg1) -> tuple` | Return address of beginning valid memory region nearest to offset |
| `findSymbol` | `findSymbol( (int)offset [, (bool)showDisplacement]) -> str` | Find symbol by the target virtual memory offset |
| `findSymbolAndDisp` | `findSymbolAndDisp( (int)arg1) -> tuple` | Return tuple (module_name, symbol_name, displacement) by virtual address |
| `getBp` | `getBp( (int)arg1) -> breakpoint` | Return breakpoint object by index |
| `getCPUMode` | `getCPUMode() -> CPUType` | Return current processor mode: CPUType |
| `getCPUType` | `getCPUType() -> CPUType` | Return type of physical processor: CPUType |
| `getCurrentProcess` | `getCurrentProcess() -> int` | Return current offset |
| `getCurrentProcessId` | `getCurrentProcessId() -> int` | Return current process ID |
| `getCurrentThread` | `getCurrentThread() -> int` | Return current thread offset |
| `getCurrentThreadId` | `getCurrentThreadId() -> int` | Return current thread ID |
| `getDebugOptions` | `getDebugOptions() -> int` | Return debug options |
| `getDumpFormat` | `getDumpFormat() -> int` | Return format the dump |
| `getDumpType` | `getDumpType() -> dumpType` | Return type of the dump |
| `getExecutionStatus` | `getExecutionStatus() -> executionStatus` | Return current execution status |
| `getExtensionSearchPath` | `getExtensionSearchPath() -> str` | Return the extension DLL search path |
| `getFP` | `getFP() -> int` | Return frame pointer |
| `getFrame` | `getFrame() -> stackFrame` | Return a current stack frame |
| `getFrameNumber` | `getFrameNumber() -> int` | Return current frame number |
| `getHostProcessPath` | `getHostProcessPath() -> str` | Return image path of the process running python interpreter with a pykd |
| `getIP` | `getIP() -> int` | Return instruction pointer |
| `getImplicitProcess` | `getImplicitProcess() -> int` | Return implicit process |
| `getImplicitThread` | `getImplicitThread() -> int` | Return implicit thread |
| `getLastEvent` | `getLastEvent() -> debugEvent` | Get last debug event information |
| `getLastException` | `getLastException() -> exceptionInfo` | Get last exception information |
| `getLocal` | `getLocal( (str)arg1) -> typedVar` | Get the fucntion's local variable by name |
| `getLocalProcesses` | `getLocalProcesses() -> list` | Return list of running processes on the host system |
| `getLocals` | `getLocals() -> list` | Get list of local variables |
| `getModulesList` | `getModulesList() -> list` | Return list of modules for the current target |
| `getNumberBreakpoints` | `getNumberBreakpoints() -> int` | Return number of breakpoints in the current process |
| `getNumberProcesses` | `getNumberProcesses() -> int` | Return number of processes on the target system |
| `getNumberRegisters` | `getNumberRegisters() -> int` | Return a number of CPU registers |
| `getNumberThreads` | `getNumberThreads() -> int` | Return number of threads on the current system |
| `getOffset` | `getOffset( (str)arg1) -> int` | Return target virtual address for specified symbol |
| `getOutputMask` | `getOutputMask() -> int` | Get output mask |
| `getParam` | `getParam( (str)arg1) -> typedVar` | Get the function argument by name |
| `getParams` | `getParams() -> list` | Get list of function arguments as list of tuple (name, value ) |
| `getProcessExeName` | `getProcessExeName([  (int)Id]) -> str` | Return name of executable file of the process |
| `getProcessId` | `getProcessId( (int)arg1) -> int` | Return process ID by index |
| `getProcessIdBySystemID` | `getProcessIdBySystemID( (int)arg1) -> int` | Return process ID by the system's process ID ( PID ) |
| `getProcessOffset` | `getProcessOffset([  (int)Id]) -> int` | Return the location in the target's memory of the process structure ( PEB ) |
| `getProcessSystemID` | `getProcessSystemID([  (int)Id]) -> int` | Return system process ID ( PID ) |
| `getProcessThreads` | `getProcessThreads() -> list` | Get all process's threads |
| `getRegisterName` | `getRegisterName( (int)arg1) -> str` | Return register name by its index |
| `getSP` | `getSP() -> int` | Return stack pointer |
| `getSourceFile` | `getSourceFile([  (int)offset]) -> str` | Return source file by the specified offset |
| `getSourceFileFromSrcSrv` | `getSourceFileFromSrcSrv([  (int)offset]) -> str` | Load and return source file from source server by the specified offset |
| `getSourceLine` | `getSourceLine([  (int)offset]) -> tuple` | Return source file name, line and displacement by the specified offset |
| `getSrcPath` | `getSrcPath() -> str` | Return current source server path |
| `getStack` | `getStack([  (bool)inlineFrames]) -> list` | Return a current stack as a list of stackFrame objects |
| `getSymbolPath` | `getSymbolPath() -> str` | Returns current symbol path |
| `getSymbolProviderFromSource` | `getSymbolProviderFromSource( (str)sourceCode [, (str)compileOptions]) -> symbolProvider` | Create symbol provider for source code |
| `getSystemVersion` | `getSystemVersion() -> systemVersion` | Return systemVersion |
| `getTargetProcesses` | `getTargetProcesses() -> list` | Get all target processes |
| `getThreadId` | `getThreadId( (int)arg1) -> int` | Return thread id by index |
| `getThreadIdByOffset` | `getThreadIdByOffset( (int)arg1) -> int` | Return thread ID by the location in the target's memory of the thread structure |
| `getThreadIdBySystemID` | `getThreadIdBySystemID([  (int)Tid]) -> int` | Return thread ID by the system's thread ID ( TID ) |
| `getThreadOffset` | `getThreadOffset([  (int)Id]) -> int` | Return the location in the target's memory of the thread structure ( TEB ) |
| `getThreadSystemID` | `getThreadSystemID([  (int)Id]) -> int` | Return system thread ID ( TID ) |
| `getTypeFromSource` | `getTypeFromSource( (str)sourceCode, (str)typeName [, (str)compileOptions]) -> typeInfo` | Create typeInfo class from C/C++ source code |
| `getTypeInfoProviderFromPdb` | `getTypeInfoProviderFromPdb( (str)filePath [, (int)baseOffset]) -> typeInfoProvider` | Create typeInfo provider from pdb file |
| `getTypeInfoProviderFromSource` | `getTypeInfoProviderFromSource( (str)sourceCode [, (str)compileOptions]) -> typeInfoProvider` | Create typeInfo provider from C/C++ source code |
| `getVaAttributes` | `getVaAttributes( (int)arg1) -> tuple` | Return memory attributes |
| `getVaProtect` | `getVaProtect( (int)arg1) -> memoryProtect` | Return memory protect |
| `getVaState` | `getVaState( (int)arg1) -> memoryState` | Return memory state |
| `getVaType` | `getVaType( (int)arg1) -> memoryType` | Return memory type |
| `go` | `go() -> executionStatus` | Go debugging |
| `initialize` | `initialize() -> None` | Initialize local debug engine, only for console mode |
| `is64bitSystem` | `is64bitSystem() -> bool` | Check if target system has 64 address space |
| `isDumpAnalyzing` | `isDumpAnalyzing() -> bool` | Check if it is a dump analyzing ( not living debuggee ) |
| `isKernelDebugging` | `isKernelDebugging() -> bool` | Check if kernel dubugging is running |
| `isLocalKernelDebuggerEnabled` | `isLocalKernelDebuggerEnabled() -> bool` | Check whether kernel debugging is enabled for the local kernel |
| `isVaRegionValid` | `isVaRegionValid( (int)arg1, (int)arg2) -> bool` | Check if the virtual addresses region is valid |
| `isValid` | `isValid( (int)arg1) -> bool` | Check if the virtual address is valid |
| `isWindbgExt` | `isWindbgExt() -> bool` | Check if script works in windbg context |
| `killAllProcesses` | `killAllProcesses() -> None` | Detach from all process then terminate them |
| `killProcess` | `killProcess([  (int)id]) -> None` | Stop debugging and terminate current process |
| `loadAnsiString` | `loadAnsiString( (int)arg1) -> str` | Return string representation of windows ANSI_STRING type |
| `loadBytes` | `loadBytes( (int)offset, (int)count [, (bool)phyAddr]) -> list` | Read the block of the target's memory and return it as list of unsigned bytes |
| `loadCStr` | `loadCStr( (int)arg1) -> str` | Load string from the target buffer containing 0-terminated ansi-string |
| `loadChars` | `loadChars( (int)address, (int)count [, (bool)phyAddr]) -> str` | Load string from target memory |
| `loadDWords` | `loadDWords( (int)offset, (int)count [, (bool)phyAddr]) -> list` | Read the block of the target's memory and return it as list of unsigned long ( double word ) |
| `loadDoubles` | `loadDoubles( (int)offset, (int)count [, (bool)phyAddr]) -> list` | Read the block of the target's memory and return it as list of doubles |
| `loadDump` | `loadDump( (str)arg1) -> int` | Load crash dump |
| `loadExt` | `loadExt( (str)arg1) -> int` | Load a WinDBG extension. Return handle of the loaded extension |
| `loadFloats` | `loadFloats( (int)offset, (int)count [, (bool)phyAddr]) -> list` | Read the block of the target's memory and return it as list of floats |
| `loadPtrList` | `loadPtrList( (int)arg1) -> list` | Return list of pointers, each points to next |
| `loadPtrs` | `loadPtrs( (int)arg1, (int)arg2) -> list` | Read the block of the target's memory and return it as a list of pointers |
| `loadQWords` | `loadQWords( (int)offset, (int)count [, (bool)phyAddr]) -> list` | Read the block of the target's memory and return it as list of unsigned long long ( quad word ) |
| `loadSignBytes` | `loadSignBytes( (int)offset, (int)count [, (bool)phyAddr]) -> list` | Read the block of the target's memory and return it as list of signed bytes |
| `loadSignDWords` | `loadSignDWords( (int)offset, (int)count [, (bool)phyAddr]) -> list` | Read the block of the target's memory and return it as list of signed longs |
| `loadSignQWords` | `loadSignQWords( (int)offset, (int)count [, (bool)phyAddr]) -> list` | Read the block of the target's memory and return it as list of signed long longs |
| `loadSignWords` | `loadSignWords( (int)offset, (int)count [, (bool)phyAddr]) -> list` | Read the block of the target's memory and return it as list of signed words |
| `loadTaggedBuffer` | `loadTaggedBuffer( (str)arg1) -> list` | Read the buffer of secondary callback data by ID |
| `loadUnicodeString` | `loadUnicodeString( (int)arg1) -> str` | Return string representation of windows UNICODE_STRING type |
| `loadWChars` | `loadWChars( (int)address, (int)count [, (bool)phyAddr]) -> str` | Load string from target memory |
| `loadWStr` | `loadWStr( (int)arg1) -> str` | Load string from the target buffer containing 0-terminated unicode-string |
| `loadWords` | `loadWords( (int)offset, (int)count [, (bool)phyAddr]) -> list` | Read the block of the target's memory and return it as list of unsigned shorts |
| `pageSize` | `pageSize() -> int` | Get the page size for the currently executing processor context |
| `popStack` | `popStack() -> object` | Pop a value from a stack |
| `ptrByte` | `ptrByte( (int)arg1) -> int` | Read an unsigned 1-byte integer from the target memory |
| `ptrDWord` | `ptrDWord( (int)arg1) -> int` | Read an unsigned 4-byte integer from the target memory |
| `ptrDouble` | `ptrDouble( (int)arg1) -> float` | Read a float with single precision from the target memory |
| `ptrFloat` | `ptrFloat( (int)arg1) -> float` | Read a float with single precision from the target memory |
| `ptrMWord` | `ptrMWord( (int)arg1) -> int` | Read an unsigned mashine's word wide integer from the target memory |
| `ptrPtr` | `ptrPtr( (int)arg1) -> int` | Read an pointer value from the target memory |
| `ptrQWord` | `ptrQWord( (int)arg1) -> int` | Read an unsigned 8-byte integer from the target memory |
| `ptrSignByte` | `ptrSignByte( (int)arg1) -> int` | Read an signed 1-byte integer from the target memory |
| `ptrSignDWord` | `ptrSignDWord( (int)arg1) -> int` | Read an signed 4-byte integer from the target memory |
| `ptrSignMWord` | `ptrSignMWord( (int)arg1) -> int` | Read an signed mashine's word wide integer from the target memory |
| `ptrSignQWord` | `ptrSignQWord( (int)arg1) -> int` | Read an signed 8-byte integer from the target memory |
| `ptrSignWord` | `ptrSignWord( (int)arg1) -> int` | Read an signed 2-byte integer from the target memory |
| `ptrSize` | `ptrSize() -> int` | Return effective pointer size |
| `ptrWord` | `ptrWord( (int)arg1) -> int` | Read an unsigned 2-byte integer from the target memory |
| `pushStack` | `pushStack( (object)arg1) -> None` | Push a value into a stack |
| `rdmsr` | `rdmsr( (int)arg1) -> int` | Return MSR value |
| `reg` | `reg( (str)arg1) -> object` | Return a CPU register value by the register's name |
| `remoteConnect` | `remoteConnect( (str)arg1) -> None` | Initialize debug engine for remoting, only for console mode |
| `removeAllBp` | `removeAllBp() -> None` | Remove all breakpoints |
| `removeBp` | `removeBp( (int)arg1) -> None` | Remove breakpoint by index |
| `removeExt` | `removeExt( (int)arg1) -> None` | Unload a WinDBG extension. Parameter: handle returned by loadExt |
| `removeSyntheticModule` | `removeSyntheticModule( (int)arg1) -> None` | The removeSyntheticModule function removes a synthetic module from the module list the debugger maintains for the current process |
| `removeSyntheticSymbol` | `removeSyntheticSymbol( (syntheticSymbol)arg1) -> None` | The removeSyntheticSymbol function removes a synthetic symbol from a module in the current process |
| `resetFrame` | `resetFrame() -> None` | Resets the current local scope to the default scope of the current thread |
| `searchMemory` | `searchMemory( (int)arg1, (int)arg2, (list)arg3) -> int` | Search in virtual memory |
| `setBp` | `setBp( (int)offset [, (object)callback]) -> breakpoint` | Set software breakpoint on execution |
| `setByte` | `setByte( (int)arg1, (int)arg2) -> None` | Write an unsigned 1-byte integer to the target memory |
| `setCPUMode` | `setCPUMode( (CPUType)arg1) -> None` | Set current processor mode (CPUType) |
| `setCurrentProcess` | `setCurrentProcess( (int)arg1) -> None` | Set current process |
| `setCurrentProcessId` | `setCurrentProcessId( (int)arg1) -> None` | Set current process by debug ID |
| `setCurrentThread` | `setCurrentThread( (int)arg1) -> None` | Set current thread |
| `setCurrentThreadId` | `setCurrentThreadId( (int)arg1) -> None` | Set current thread by debug ID |
| `setDWord` | `setDWord( (int)arg1, (int)arg2) -> None` | Write an unsigned 4-byte integer to the target memory |
| `setDouble` | `setDouble( (int)arg1, (float)arg2) -> None` | Write a float with single precision to the target memory |
| `setFP` | `setFP( (int)arg1) -> None` | Change frame pointer |
| `setFloat` | `setFloat( (int)arg1, (float)arg2) -> None` | Write a float with single precision to the target memory |
| `setFrame` | `setFrame( (stackFrame)arg1) -> None` | Change current local scope |
| `setIP` | `setIP( (int)arg1) -> None` | Change instruction pointer |
| `setImplicitProcess` | `setImplicitProcess( (int)arg1) -> None` | Set implicit process |
| `setImplicitThread` | `setImplicitThread( (int)arg1) -> None` | Set implicit thread |
| `setOutputMask` | `setOutputMask( (int)arg1) -> None` | Set output mask |
| `setPtr` | `setPtr( (int)arg1, (int)arg2) -> None` | Write an pointer value to the target memory |
| `setQWord` | `setQWord( (int)arg1, (int)arg2) -> None` | Write an unsigned 8-byte integer to the target memory |
| `setReg` | `setReg( (str)arg1, (object)arg2) -> None` | Set a CPU register value by its name |
| `setSP` | `setSP( (int)arg1) -> None` | Change stack pointer |
| `setSignByte` | `setSignByte( (int)arg1, (int)arg2) -> None` | Write an signed 1-byte integer to the target memory |
| `setSignDWord` | `setSignDWord( (int)arg1, (int)arg2) -> None` | Write an signed 4-byte integer to the target memory |
| `setSignQWord` | `setSignQWord( (int)arg1, (int)arg2) -> None` | Write an signed 8-byte integer to the target memory |
| `setSignWord` | `setSignWord( (int)arg1, (int)arg2) -> None` | Write an signed 2-byte integer to the target memory |
| `setSrcPath` | `setSrcPath( (str)arg1) -> None` | Set source path |
| `setStatusMessage` | `setStatusMessage( (str)arg1) -> None` | Set message at a windbg status bar |
| `setSymSrvDir` | `setSymSrvDir( (str)arg1) -> None` | Set directory of SYMSRV.dll library. Usually this is a directory of WinDbg |
| `setSymbolPath` | `setSymbolPath( (str)arg1) -> None` | Set current symbol path |
| `setWord` | `setWord( (int)arg1, (int)arg2) -> None` | Write an unsigned 2-byte integer to the target memory |
| `sizeof` | `sizeof( (str)arg1) -> int` | Return a size of the type or variable |
| `sourceStep` | `sourceStep() -> executionStatus` | The target is executing a single source line |
| `sourceStepOver` | `sourceStepOver() -> executionStatus` | The target is executing a single source line |
| `stackAlloc` | `stackAlloc( (int)arg1) -> int` | Allocate bytes of space in the stack in the target process |
| `stackFree` | `stackFree( (int)arg1) -> int` | Free space in the stack previously allocated by stackAlloc |
| `startProcess` | `startProcess( (str)commandline [, (int)debugOptions]) -> int` | Start process for debugging |
| `step` | `step() -> executionStatus` | The target is executing a single instruction or--if that instruction is a subroutine call--subroutine |
| `stepout` | `stepout() -> executionStatus` | The target is executing while not returned from the current subroutine |
| `switchCPUMode` | `switchCPUMode() -> None` | Switch processor mode ( X86 <-> X64 ) |
| `systemUptime` | `systemUptime() -> int` | Return the number of seconds the computer has been running |
| `trace` | `trace() -> executionStatus` | The target is executing a single instruction |
| `typedVarArray` | `typedVarArray( (int)arg1, (str)arg2, (int)arg3) -> list` | Return a list of the typedVar class instances. Each item represents an item of the counted array in the target memory |
| `typedVarList` | `typedVarList( (int)arg1, (str)arg2, (str)arg3) -> list` | Return a list of the typedVar class instances. Each item represents an item of the linked list in the target memory |
| `writeBytes` | `writeBytes( (int)offset, (list)values [, (bool)phyAddr]) -> None` | Writing a list of unsigned bytes to the target's memory |
| `writeCStr` | `writeCStr( (int)arg1, (str)arg2) -> None` | Write string as a 0 terminated ansi string to the buffer |
| `writeDWords` | `writeDWords( (int)offset, (list)values [, (bool)phyAddr]) -> None` | Writing a list of unsigned long ( double word ) to the target's memory |
| `writeDoubles` | `writeDoubles( (int)offset, (list)values [, (bool)phyAddr]) -> None` | Writing a list of doubles to the target's memory |
| `writeDump` | `writeDump( (str)arg1, (bool)arg2) -> None` | Create memory dump file |
| `writeFloats` | `writeFloats( (int)offset, (list)values [, (bool)phyAddr]) -> None` | Writing a list of floats to the target's memory |
| `writeQWords` | `writeQWords( (int)offset, (list)values [, (bool)phyAddr]) -> None` | Writing a list of unsigned long long ( quad word ) to the target's memory |
| `writeSignBytes` | `writeSignBytes( (int)offset, (list)values [, (bool)phyAddr]) -> None` | Writing a list of signed bytes to the target's memory |
| `writeSignDWords` | `writeSignDWords( (int)offset, (list)values [, (bool)phyAddr]) -> None` | Writing a list of signed longs to the target's memory |
| `writeSignQWords` | `writeSignQWords( (int)offset, (list)values [, (bool)phyAddr]) -> None` | Writing a list of signed long longs to the target's memory |
| `writeSignWords` | `writeSignWords( (int)offset, (list)count [, (bool)phyAddr]) -> None` | Writing a list of signed words to the target's memory |
| `writeWStr` | `writeWStr( (int)arg1, (str)arg2) -> None` | Write string as a 0 terminated unicode string to the buffer |
| `writeWords` | `writeWords( (int)offset, (list)values [, (bool)phyAddr]) -> None` | Writing a list of unsigned shorts to the target's memory |
| `wrmsr` | `wrmsr( (int)arg1, (int)arg2) -> None` | Set MSR value |

## Классы

### `CPUException`

Базовые типы: `DbgException`

CPU exception

| Метод | Сигнатура | Описание |
|---|---|---|
| `args` | `` |  |
| `with_traceback` | `` | Exception.with_traceback(tb) -- set self.__traceback__ to tb and return self. |

### `CPUType`

Базовые типы: `enum`

type of CPU

| Метод | Сигнатура | Описание |
|---|---|---|
| `AMD64` | `` | type of CPU |
| `ARM` | `` | type of CPU |
| `ARM64` | `` | type of CPU |
| `I386` | `` | type of CPU |
| `as_integer_ratio` | `` | Return integer ratio. Return a pair of integers, whose ratio is exactly equal to the original int and with a positive denominator. >>> (10).as_integer_ratio() (10, 1) >>> (-10).as_integer_ratio() (-10, 1) >>> (0).as_integer_ratio() (0, 1) |
| `bit_length` | `` | Number of bits necessary to represent self in binary. >>> bin(37) '0b100101' >>> (37).bit_length() 6 |
| `conjugate` | `` | Returns self, the complex conjugate of any int. |
| `denominator` | `` | the denominator of a rational number in lowest terms |
| `from_bytes` | `` | Return the integer represented by the given array of bytes. bytes Holds the array of bytes to convert.  The argument must either support the buffer protocol or be an iterable object producing bytes. Bytes and bytearray are examples of built-in objects that support the buffer protocol. byteorder The byte order used to represent the integer.  If byteorder is 'big', the most significant byte is at the beginning of the byte array.  If byteorder is 'little', the most significant byte is at the end of the byte array.  To request the native byte order of the host system, use `sys.byteorder' as the byte order value. signed Indicates whether two's complement is used to represent the integer. |
| `imag` | `` | the imaginary part of a complex number |
| `name` | `` |  |
| `names` | `dict() -> new empty dictionary` | (key, value) pairs d = {} for k, v in iterable: d[k] = v in the keyword argument list.  For example:  dict(one=1, two=2) |
| `numerator` | `` | the numerator of a rational number in lowest terms |
| `real` | `` | the real part of a complex number |
| `to_bytes` | `` | Return an array of bytes representing an integer. length Length of bytes object to use.  An OverflowError is raised if the integer is not representable with the given number of bytes. byteorder The byte order used to represent the integer.  If byteorder is 'big', the most significant byte is at the beginning of the byte array.  If byteorder is 'little', the most significant byte is at the end of the byte array.  To request the native byte order of the host system, use `sys.byteorder' as the byte order value. signed Determines whether two's complement is used to represent the integer. If signed is False and a negative integer is given, an OverflowError is raised. |
| `values` | `dict() -> new empty dictionary` | (key, value) pairs d = {} for k, v in iterable: d[k] = v in the keyword argument list.  For example:  dict(one=1, two=2) |

### `CallException`

Базовые типы: `DbgException`

Function call exception

| Метод | Сигнатура | Описание |
|---|---|---|
| `args` | `` |  |
| `with_traceback` | `` | Exception.with_traceback(tb) -- set self.__traceback__ to tb and return self. |

### `DbgException`

Базовые типы: `Exception`

Pykd base exception class

| Метод | Сигнатура | Описание |
|---|---|---|
| `args` | `` |  |
| `with_traceback` | `` | Exception.with_traceback(tb) -- set self.__traceback__ to tb and return self. |

### `FileFlag`

Базовые типы: `enum`

Attributes of the file

| Метод | Сигнатура | Описание |
|---|---|---|
| `Debug` | `` | Attributes of the file |
| `InfoInferred` | `` | Attributes of the file |
| `Patched` | `` | Attributes of the file |
| `PreRelease` | `` | Attributes of the file |
| `PrivateBuild` | `` | Attributes of the file |
| `SpecialBuild` | `` | Attributes of the file |
| `as_integer_ratio` | `` | Return integer ratio. Return a pair of integers, whose ratio is exactly equal to the original int and with a positive denominator. >>> (10).as_integer_ratio() (10, 1) >>> (-10).as_integer_ratio() (-10, 1) >>> (0).as_integer_ratio() (0, 1) |
| `bit_length` | `` | Number of bits necessary to represent self in binary. >>> bin(37) '0b100101' >>> (37).bit_length() 6 |
| `conjugate` | `` | Returns self, the complex conjugate of any int. |
| `denominator` | `` | the denominator of a rational number in lowest terms |
| `from_bytes` | `` | Return the integer represented by the given array of bytes. bytes Holds the array of bytes to convert.  The argument must either support the buffer protocol or be an iterable object producing bytes. Bytes and bytearray are examples of built-in objects that support the buffer protocol. byteorder The byte order used to represent the integer.  If byteorder is 'big', the most significant byte is at the beginning of the byte array.  If byteorder is 'little', the most significant byte is at the end of the byte array.  To request the native byte order of the host system, use `sys.byteorder' as the byte order value. signed Indicates whether two's complement is used to represent the integer. |
| `imag` | `` | the imaginary part of a complex number |
| `name` | `` |  |
| `names` | `dict() -> new empty dictionary` | (key, value) pairs d = {} for k, v in iterable: d[k] = v in the keyword argument list.  For example:  dict(one=1, two=2) |
| `numerator` | `` | the numerator of a rational number in lowest terms |
| `real` | `` | the real part of a complex number |
| `to_bytes` | `` | Return an array of bytes representing an integer. length Length of bytes object to use.  An OverflowError is raised if the integer is not representable with the given number of bytes. byteorder The byte order used to represent the integer.  If byteorder is 'big', the most significant byte is at the beginning of the byte array.  If byteorder is 'little', the most significant byte is at the end of the byte array.  To request the native byte order of the host system, use `sys.byteorder' as the byte order value. signed Determines whether two's complement is used to represent the integer. If signed is False and a negative integer is given, an OverflowError is raised. |
| `values` | `dict() -> new empty dictionary` | (key, value) pairs d = {} for k, v in iterable: d[k] = v in the keyword argument list.  For example:  dict(one=1, two=2) |

### `FixedFileInfo`

Базовые типы: `instance`

Version information for a file

| Метод | Сигнатура | Описание |
|---|---|---|
| `FileDateLS` | `` | The least significant 32 bits of the file's 64-bit binary creation date and time stamp |
| `FileDateMS` | `` | The most significant 32 bits of the file's 64-bit binary creation date and time stamp |
| `FileFlags` | `` | Contains a bitmask that specifies the Boolean attributes of the file: FileFlag |
| `FileFlagsMask` | `` | Contains a bitmask that specifies the valid bits in FileFlags |
| `FileOS` | `` | The operating system for which this file was designed |
| `FileSubtype` | `` | The function of the file. The possible values depend on the value of FileType |
| `FileType` | `` | The general type of file |
| `FileVersionLS` | `` | The least significant 32 bits of the file's binary version number |
| `FileVersionMS` | `` | The most significant 32 bits of the file's binary version number |
| `ProductVersionLS` | `` | The least significant 32 bits of the binary version number of the product with which this file was distributed |
| `ProductVersionMS` | `` | The most significant 32 bits of the binary version number of the product with which this file was distributed |
| `Signature` | `` | Contains the value 0xFEEF04BD |
| `StrucVersion` | `` | The binary version number of this structure |

### `Location`

Базовые типы: `enum`

Location of a variable

| Метод | Сигнатура | Описание |
|---|---|---|
| `Memory` | `` | Location of a variable |
| `Reg` | `` | Location of a variable |
| `as_integer_ratio` | `` | Return integer ratio. Return a pair of integers, whose ratio is exactly equal to the original int and with a positive denominator. >>> (10).as_integer_ratio() (10, 1) >>> (-10).as_integer_ratio() (-10, 1) >>> (0).as_integer_ratio() (0, 1) |
| `bit_length` | `` | Number of bits necessary to represent self in binary. >>> bin(37) '0b100101' >>> (37).bit_length() 6 |
| `conjugate` | `` | Returns self, the complex conjugate of any int. |
| `denominator` | `` | the denominator of a rational number in lowest terms |
| `from_bytes` | `` | Return the integer represented by the given array of bytes. bytes Holds the array of bytes to convert.  The argument must either support the buffer protocol or be an iterable object producing bytes. Bytes and bytearray are examples of built-in objects that support the buffer protocol. byteorder The byte order used to represent the integer.  If byteorder is 'big', the most significant byte is at the beginning of the byte array.  If byteorder is 'little', the most significant byte is at the end of the byte array.  To request the native byte order of the host system, use `sys.byteorder' as the byte order value. signed Indicates whether two's complement is used to represent the integer. |
| `imag` | `` | the imaginary part of a complex number |
| `name` | `` |  |
| `names` | `dict() -> new empty dictionary` | (key, value) pairs d = {} for k, v in iterable: d[k] = v in the keyword argument list.  For example:  dict(one=1, two=2) |
| `numerator` | `` | the numerator of a rational number in lowest terms |
| `real` | `` | the real part of a complex number |
| `to_bytes` | `` | Return an array of bytes representing an integer. length Length of bytes object to use.  An OverflowError is raised if the integer is not representable with the given number of bytes. byteorder The byte order used to represent the integer.  If byteorder is 'big', the most significant byte is at the beginning of the byte array.  If byteorder is 'little', the most significant byte is at the end of the byte array.  To request the native byte order of the host system, use `sys.byteorder' as the byte order value. signed Determines whether two's complement is used to represent the integer. If signed is False and a negative integer is given, an OverflowError is raised. |
| `values` | `dict() -> new empty dictionary` | (key, value) pairs d = {} for k, v in iterable: d[k] = v in the keyword argument list.  For example:  dict(one=1, two=2) |

### `MemoryException`

Базовые типы: `DbgException`

Target memory access exception class

| Метод | Сигнатура | Описание |
|---|---|---|
| `args` | `` |  |
| `with_traceback` | `` | Exception.with_traceback(tb) -- set self.__traceback__ to tb and return self. |

### `ProcessDebugOptions`

Базовые типы: `enum`

Process debug option

| Метод | Сигнатура | Описание |
|---|---|---|
| `BreakOnStart` | `` | Process debug option |
| `BreakOnStop` | `` | Process debug option |
| `DebugChildren` | `` | Process debug option |
| `Default` | `` | Process debug option |
| `NoDebugHeap` | `` | Process debug option |
| `as_integer_ratio` | `` | Return integer ratio. Return a pair of integers, whose ratio is exactly equal to the original int and with a positive denominator. >>> (10).as_integer_ratio() (10, 1) >>> (-10).as_integer_ratio() (-10, 1) >>> (0).as_integer_ratio() (0, 1) |
| `bit_length` | `` | Number of bits necessary to represent self in binary. >>> bin(37) '0b100101' >>> (37).bit_length() 6 |
| `conjugate` | `` | Returns self, the complex conjugate of any int. |
| `denominator` | `` | the denominator of a rational number in lowest terms |
| `from_bytes` | `` | Return the integer represented by the given array of bytes. bytes Holds the array of bytes to convert.  The argument must either support the buffer protocol or be an iterable object producing bytes. Bytes and bytearray are examples of built-in objects that support the buffer protocol. byteorder The byte order used to represent the integer.  If byteorder is 'big', the most significant byte is at the beginning of the byte array.  If byteorder is 'little', the most significant byte is at the end of the byte array.  To request the native byte order of the host system, use `sys.byteorder' as the byte order value. signed Indicates whether two's complement is used to represent the integer. |
| `imag` | `` | the imaginary part of a complex number |
| `name` | `` |  |
| `names` | `dict() -> new empty dictionary` | (key, value) pairs d = {} for k, v in iterable: d[k] = v in the keyword argument list.  For example:  dict(one=1, two=2) |
| `numerator` | `` | the numerator of a rational number in lowest terms |
| `real` | `` | the real part of a complex number |
| `to_bytes` | `` | Return an array of bytes representing an integer. length Length of bytes object to use.  An OverflowError is raised if the integer is not representable with the given number of bytes. byteorder The byte order used to represent the integer.  If byteorder is 'big', the most significant byte is at the beginning of the byte array.  If byteorder is 'little', the most significant byte is at the end of the byte array.  To request the native byte order of the host system, use `sys.byteorder' as the byte order value. signed Determines whether two's complement is used to represent the integer. If signed is False and a negative integer is given, an OverflowError is raised. |
| `values` | `dict() -> new empty dictionary` | (key, value) pairs d = {} for k, v in iterable: d[k] = v in the keyword argument list.  For example:  dict(one=1, two=2) |

### `SymbolException`

Базовые типы: `DbgException`

Symbol exception

| Метод | Сигнатура | Описание |
|---|---|---|
| `args` | `` |  |
| `with_traceback` | `` | Exception.with_traceback(tb) -- set self.__traceback__ to tb and return self. |

### `TypeException`

Базовые типы: `SymbolException`

type exception

| Метод | Сигнатура | Описание |
|---|---|---|
| `args` | `` |  |
| `with_traceback` | `` | Exception.with_traceback(tb) -- set self.__traceback__ to tb and return self. |

### `baseTypes`

Базовые типы: `instance`

base types enumeration

| Метод | Сигнатура | Описание |
|---|---|---|
| `Bool` | `` | Class representing typeInfo |
| `Char` | `` | Class representing typeInfo |
| `Double` | `` | Class representing typeInfo |
| `Float` | `` | Class representing typeInfo |
| `Int1B` | `` | Class representing typeInfo |
| `Int2B` | `` | Class representing typeInfo |
| `Int4B` | `` | Class representing typeInfo |
| `Int8B` | `` | Class representing typeInfo |
| `Long` | `` | Class representing typeInfo |
| `UInt1B` | `` | Class representing typeInfo |
| `UInt2B` | `` | Class representing typeInfo |
| `UInt4B` | `` | Class representing typeInfo |
| `UInt8B` | `` | Class representing typeInfo |
| `ULong` | `` | Class representing typeInfo |
| `VoidPtr` | `` | Class representing typeInfo |
| `WChar` | `` | Class representing typeInfo |

### `breakpoint`

Базовые типы: `instance`

class for CPU context representation

| Метод | Сигнатура | Описание |
|---|---|---|
| `detach` | `detach( (breakpoint)arg1) -> breakpoint` | detach breakpoint |
| `getId` | `getId( (breakpoint)arg1) -> int` | Return breakpoint ID |
| `getOffset` | `getOffset( (breakpoint)arg1) -> int` | Return breakpoint's memory offset |
| `onHit` | `onHit( (breakpoint)arg1) -> eventResult` | Breakpoint hit callback |
| `remove` | `remove( (breakpoint)arg1) -> None` | Remove breakpoint |

### `breakpointAccess`

Базовые типы: `enum`

Breakpoint access types

| Метод | Сигнатура | Описание |
|---|---|---|
| `Execute` | `` | Breakpoint access types |
| `Read` | `` | Breakpoint access types |
| `Write` | `` | Breakpoint access types |
| `as_integer_ratio` | `` | Return integer ratio. Return a pair of integers, whose ratio is exactly equal to the original int and with a positive denominator. >>> (10).as_integer_ratio() (10, 1) >>> (-10).as_integer_ratio() (-10, 1) >>> (0).as_integer_ratio() (0, 1) |
| `bit_length` | `` | Number of bits necessary to represent self in binary. >>> bin(37) '0b100101' >>> (37).bit_length() 6 |
| `conjugate` | `` | Returns self, the complex conjugate of any int. |
| `denominator` | `` | the denominator of a rational number in lowest terms |
| `from_bytes` | `` | Return the integer represented by the given array of bytes. bytes Holds the array of bytes to convert.  The argument must either support the buffer protocol or be an iterable object producing bytes. Bytes and bytearray are examples of built-in objects that support the buffer protocol. byteorder The byte order used to represent the integer.  If byteorder is 'big', the most significant byte is at the beginning of the byte array.  If byteorder is 'little', the most significant byte is at the end of the byte array.  To request the native byte order of the host system, use `sys.byteorder' as the byte order value. signed Indicates whether two's complement is used to represent the integer. |
| `imag` | `` | the imaginary part of a complex number |
| `name` | `` |  |
| `names` | `dict() -> new empty dictionary` | (key, value) pairs d = {} for k, v in iterable: d[k] = v in the keyword argument list.  For example:  dict(one=1, two=2) |
| `numerator` | `` | the numerator of a rational number in lowest terms |
| `real` | `` | the real part of a complex number |
| `to_bytes` | `` | Return an array of bytes representing an integer. length Length of bytes object to use.  An OverflowError is raised if the integer is not representable with the given number of bytes. byteorder The byte order used to represent the integer.  If byteorder is 'big', the most significant byte is at the beginning of the byte array.  If byteorder is 'little', the most significant byte is at the end of the byte array.  To request the native byte order of the host system, use `sys.byteorder' as the byte order value. signed Determines whether two's complement is used to represent the integer. If signed is False and a negative integer is given, an OverflowError is raised. |
| `values` | `dict() -> new empty dictionary` | (key, value) pairs d = {} for k, v in iterable: d[k] = v in the keyword argument list.  For example:  dict(one=1, two=2) |

### `callingConvention`

Базовые типы: `enum`

Calling convention for a function

| Метод | Сигнатура | Описание |
|---|---|---|
| `AlphaCall ` | `` | Calling convention for a function |
| `Am33Call` | `` | Calling convention for a function |
| `ArmCall` | `` | Calling convention for a function |
| `ClrCall` | `` | Calling convention for a function |
| `FarC` | `` | Calling convention for a function |
| `FarFast` | `` | Calling convention for a function |
| `FarPascal` | `` | Calling convention for a function |
| `FarStd0` | `` | Calling convention for a function |
| `FarSys` | `` | Calling convention for a function |
| `Generic` | `` | Calling convention for a function |
| `Inline` | `` | Calling convention for a function |
| `M32RCall` | `` | Calling convention for a function |
| `MipsCall` | `` | Calling convention for a function |
| `NearC` | `` | Calling convention for a function |
| `NearFast` | `` | Calling convention for a function |
| `NearPascal` | `` | Calling convention for a function |
| `NearStd` | `` | Calling convention for a function |
| `NearSys` | `` | Calling convention for a function |
| `PpcCall` | `` | Calling convention for a function |
| `Sh5Call` | `` | Calling convention for a function |
| `ShCall` | `` | Calling convention for a function |
| `Skipped` | `` | Calling convention for a function |
| `ThisCall` | `` | Calling convention for a function |
| `TriCall` | `` | Calling convention for a function |
| `as_integer_ratio` | `` | Return integer ratio. Return a pair of integers, whose ratio is exactly equal to the original int and with a positive denominator. >>> (10).as_integer_ratio() (10, 1) >>> (-10).as_integer_ratio() (-10, 1) >>> (0).as_integer_ratio() (0, 1) |
| `bit_length` | `` | Number of bits necessary to represent self in binary. >>> bin(37) '0b100101' >>> (37).bit_length() 6 |
| `conjugate` | `` | Returns self, the complex conjugate of any int. |
| `denominator` | `` | the denominator of a rational number in lowest terms |
| `from_bytes` | `` | Return the integer represented by the given array of bytes. bytes Holds the array of bytes to convert.  The argument must either support the buffer protocol or be an iterable object producing bytes. Bytes and bytearray are examples of built-in objects that support the buffer protocol. byteorder The byte order used to represent the integer.  If byteorder is 'big', the most significant byte is at the beginning of the byte array.  If byteorder is 'little', the most significant byte is at the end of the byte array.  To request the native byte order of the host system, use `sys.byteorder' as the byte order value. signed Indicates whether two's complement is used to represent the integer. |
| `imag` | `` | the imaginary part of a complex number |
| `name` | `` |  |
| `names` | `dict() -> new empty dictionary` | (key, value) pairs d = {} for k, v in iterable: d[k] = v in the keyword argument list.  For example:  dict(one=1, two=2) |
| `numerator` | `` | the numerator of a rational number in lowest terms |
| `real` | `` | the real part of a complex number |
| `to_bytes` | `` | Return an array of bytes representing an integer. length Length of bytes object to use.  An OverflowError is raised if the integer is not representable with the given number of bytes. byteorder The byte order used to represent the integer.  If byteorder is 'big', the most significant byte is at the beginning of the byte array.  If byteorder is 'little', the most significant byte is at the end of the byte array.  To request the native byte order of the host system, use `sys.byteorder' as the byte order value. signed Determines whether two's complement is used to represent the integer. If signed is False and a negative integer is given, an OverflowError is raised. |
| `values` | `dict() -> new empty dictionary` | (key, value) pairs d = {} for k, v in iterable: d[k] = v in the keyword argument list.  For example:  dict(one=1, two=2) |

### `cpu`

Базовые типы: `instance`

class for CPU context representation

| Метод | Сигнатура | Описание |
|---|---|---|
| `fp` | `` |  |
| `getCPUMode` | `getCPUMode( (cpu)arg1) -> CPUType` |  |
| `getCPUType` | `getCPUType( (cpu)arg1) -> CPUType` |  |
| `ip` | `` |  |
| `sp` | `` |  |

### `debugEvent`

Базовые типы: `instance`

Debug event descriptions

| Метод | Сигнатура | Описание |
|---|---|---|
| `process` | `` |  |
| `thread` | `` |  |
| `type` | `` |  |

### `debugOptions`

Базовые типы: `enum`

Debug options

| Метод | Сигнатура | Описание |
|---|---|---|
| `AllowNetworkPaths` | `` | Debug options |
| `DisableModuleSymbolLoad` | `` | Debug options |
| `DisallowImageFileMapping` | `` | Debug options |
| `DisallowNetworkPaths` | `` | Debug options |
| `FailIncompleteInformation` | `` | Debug options |
| `FinalBreak` | `` | Debug options |
| `InitialBreak` | `` | Debug options |
| `PreferDml` | `` | Debug options |
| `as_integer_ratio` | `` | Return integer ratio. Return a pair of integers, whose ratio is exactly equal to the original int and with a positive denominator. >>> (10).as_integer_ratio() (10, 1) >>> (-10).as_integer_ratio() (-10, 1) >>> (0).as_integer_ratio() (0, 1) |
| `bit_length` | `` | Number of bits necessary to represent self in binary. >>> bin(37) '0b100101' >>> (37).bit_length() 6 |
| `conjugate` | `` | Returns self, the complex conjugate of any int. |
| `denominator` | `` | the denominator of a rational number in lowest terms |
| `from_bytes` | `` | Return the integer represented by the given array of bytes. bytes Holds the array of bytes to convert.  The argument must either support the buffer protocol or be an iterable object producing bytes. Bytes and bytearray are examples of built-in objects that support the buffer protocol. byteorder The byte order used to represent the integer.  If byteorder is 'big', the most significant byte is at the beginning of the byte array.  If byteorder is 'little', the most significant byte is at the end of the byte array.  To request the native byte order of the host system, use `sys.byteorder' as the byte order value. signed Indicates whether two's complement is used to represent the integer. |
| `imag` | `` | the imaginary part of a complex number |
| `name` | `` |  |
| `names` | `dict() -> new empty dictionary` | (key, value) pairs d = {} for k, v in iterable: d[k] = v in the keyword argument list.  For example:  dict(one=1, two=2) |
| `numerator` | `` | the numerator of a rational number in lowest terms |
| `real` | `` | the real part of a complex number |
| `to_bytes` | `` | Return an array of bytes representing an integer. length Length of bytes object to use.  An OverflowError is raised if the integer is not representable with the given number of bytes. byteorder The byte order used to represent the integer.  If byteorder is 'big', the most significant byte is at the beginning of the byte array.  If byteorder is 'little', the most significant byte is at the end of the byte array.  To request the native byte order of the host system, use `sys.byteorder' as the byte order value. signed Determines whether two's complement is used to represent the integer. If signed is False and a negative integer is given, an OverflowError is raised. |
| `values` | `dict() -> new empty dictionary` | (key, value) pairs d = {} for k, v in iterable: d[k] = v in the keyword argument list.  For example:  dict(one=1, two=2) |

### `din`

Базовые типы: `instance`

din

| Метод | Сигнатура | Описание |
|---|---|---|
| `closed` | `` |  |
| `encoding` | `` |  |
| `readline` | `readline( (din)arg1) -> str` |  |

### `disasm`

Базовые типы: `instance`

Class disassemble a processor instructions

| Метод | Сигнатура | Описание |
|---|---|---|
| `asm` | `asm( (disasm)arg1, (str)arg2) -> str` | Insert assembled instruction to current offset |
| `begin` | `begin( (disasm)arg1) -> int` | Return begin offset |
| `current` | `current( (disasm)arg1) -> int` | Return current offset |
| `disasm` | `disasm( (disasm)arg1) -> str` | Disassemble next instruction |
| `ea` | `ea( (disasm)arg1) -> int` | Return effective address for last disassembled instruction or 0 |
| `findOffset` | `findOffset( (disasm)arg1, (int)arg2) -> int` | Return the location of a processor instruction relative to a given location |
| `instruction` | `instruction( (disasm)arg1) -> str` | Returm current disassembled instruction |
| `jump` | `jump( (disasm)arg1, (int)arg2) -> str` | Change the current instruction |
| `jumprel` | `jumprel( (disasm)arg1, (int)arg2) -> str` | Change the current instruction |
| `length` | `length( (disasm)arg1) -> int` | Return current instruction length |
| `opcode` | `opcode( (disasm)arg1) -> list` | Return list of bytes of the instruction opcode |
| `opmnemo` | `opmnemo( (disasm)arg1) -> str` | Return mnemocode of the instruction |
| `reset` | `reset( (disasm)arg1) -> str` | Reset current offset to begin |

### `dout`

Базовые типы: `instance`

dout

| Метод | Сигнатура | Описание |
|---|---|---|
| `closed` | `` |  |
| `encoding` | `` |  |
| `flush` | `flush( (dout)arg1) -> None` |  |
| `isatty` | `isatty( (dout)arg1) -> bool` |  |
| `write` | `write( (dout)arg1, (str)arg2) -> None` |  |
| `writedml` | `writedml( (dout)arg1, (str)arg2) -> None` |  |

### `dumpFormat`

Базовые типы: `enum`

Dump format

| Метод | Сигнатура | Описание |
|---|---|---|
| `UserSmallAddAvxXStateContext` | `` | Dump format |
| `UserSmallCodeSegments` | `` | Dump format |
| `UserSmallDataSegments` | `` | Dump format |
| `UserSmallFilterMemory` | `` | Dump format |
| `UserSmallFilterPaths` | `` | Dump format |
| `UserSmallFilterTriage` | `` | Dump format |
| `UserSmallFullAuxiliaryState` | `` | Dump format |
| `UserSmallFullMemory` | `` | Dump format |
| `UserSmallFullMemoryInfo` | `` | Dump format |
| `UserSmallHandleData` | `` | Dump format |
| `UserSmallIgnoreInaccessibleMem` | `` | Dump format |
| `UserSmallIndirectMemory` | `` | Dump format |
| `UserSmallIptTrace` | `` | Dump format |
| `UserSmallModuleHeaders` | `` | Dump format |
| `UserSmallNoAuxiliaryState` | `` | Dump format |
| `UserSmallNoOptionalData` | `` | Dump format |
| `UserSmallPrivateReadWriteMemory` | `` | Dump format |
| `UserSmallProcessThreadData` | `` | Dump format |
| `UserSmallThreadInfo` | `` | Dump format |
| `UserSmallUnloadedModules` | `` | Dump format |
| `as_integer_ratio` | `` | Return integer ratio. Return a pair of integers, whose ratio is exactly equal to the original int and with a positive denominator. >>> (10).as_integer_ratio() (10, 1) >>> (-10).as_integer_ratio() (-10, 1) >>> (0).as_integer_ratio() (0, 1) |
| `bit_length` | `` | Number of bits necessary to represent self in binary. >>> bin(37) '0b100101' >>> (37).bit_length() 6 |
| `conjugate` | `` | Returns self, the complex conjugate of any int. |
| `denominator` | `` | the denominator of a rational number in lowest terms |
| `from_bytes` | `` | Return the integer represented by the given array of bytes. bytes Holds the array of bytes to convert.  The argument must either support the buffer protocol or be an iterable object producing bytes. Bytes and bytearray are examples of built-in objects that support the buffer protocol. byteorder The byte order used to represent the integer.  If byteorder is 'big', the most significant byte is at the beginning of the byte array.  If byteorder is 'little', the most significant byte is at the end of the byte array.  To request the native byte order of the host system, use `sys.byteorder' as the byte order value. signed Indicates whether two's complement is used to represent the integer. |
| `imag` | `` | the imaginary part of a complex number |
| `name` | `` |  |
| `names` | `dict() -> new empty dictionary` | (key, value) pairs d = {} for k, v in iterable: d[k] = v in the keyword argument list.  For example:  dict(one=1, two=2) |
| `numerator` | `` | the numerator of a rational number in lowest terms |
| `real` | `` | the real part of a complex number |
| `to_bytes` | `` | Return an array of bytes representing an integer. length Length of bytes object to use.  An OverflowError is raised if the integer is not representable with the given number of bytes. byteorder The byte order used to represent the integer.  If byteorder is 'big', the most significant byte is at the beginning of the byte array.  If byteorder is 'little', the most significant byte is at the end of the byte array.  To request the native byte order of the host system, use `sys.byteorder' as the byte order value. signed Determines whether two's complement is used to represent the integer. If signed is False and a negative integer is given, an OverflowError is raised. |
| `values` | `dict() -> new empty dictionary` | (key, value) pairs d = {} for k, v in iterable: d[k] = v in the keyword argument list.  For example:  dict(one=1, two=2) |

### `dumpType`

Базовые типы: `enum`

Dump type

| Метод | Сигнатура | Описание |
|---|---|---|
| `Default` | `` | Dump type |
| `Full` | `` | Dump type |
| `Image` | `` | Dump type |
| `Kernel` | `` | Dump type |
| `KernelFull` | `` | Dump type |
| `KernelSmall` | `` | Dump type |
| `Small` | `` | Dump type |
| `as_integer_ratio` | `` | Return integer ratio. Return a pair of integers, whose ratio is exactly equal to the original int and with a positive denominator. >>> (10).as_integer_ratio() (10, 1) >>> (-10).as_integer_ratio() (-10, 1) >>> (0).as_integer_ratio() (0, 1) |
| `bit_length` | `` | Number of bits necessary to represent self in binary. >>> bin(37) '0b100101' >>> (37).bit_length() 6 |
| `conjugate` | `` | Returns self, the complex conjugate of any int. |
| `denominator` | `` | the denominator of a rational number in lowest terms |
| `from_bytes` | `` | Return the integer represented by the given array of bytes. bytes Holds the array of bytes to convert.  The argument must either support the buffer protocol or be an iterable object producing bytes. Bytes and bytearray are examples of built-in objects that support the buffer protocol. byteorder The byte order used to represent the integer.  If byteorder is 'big', the most significant byte is at the beginning of the byte array.  If byteorder is 'little', the most significant byte is at the end of the byte array.  To request the native byte order of the host system, use `sys.byteorder' as the byte order value. signed Indicates whether two's complement is used to represent the integer. |
| `imag` | `` | the imaginary part of a complex number |
| `name` | `` |  |
| `names` | `dict() -> new empty dictionary` | (key, value) pairs d = {} for k, v in iterable: d[k] = v in the keyword argument list.  For example:  dict(one=1, two=2) |
| `numerator` | `` | the numerator of a rational number in lowest terms |
| `real` | `` | the real part of a complex number |
| `to_bytes` | `` | Return an array of bytes representing an integer. length Length of bytes object to use.  An OverflowError is raised if the integer is not representable with the given number of bytes. byteorder The byte order used to represent the integer.  If byteorder is 'big', the most significant byte is at the beginning of the byte array.  If byteorder is 'little', the most significant byte is at the end of the byte array.  To request the native byte order of the host system, use `sys.byteorder' as the byte order value. signed Determines whether two's complement is used to represent the integer. If signed is False and a negative integer is given, an OverflowError is raised. |
| `values` | `dict() -> new empty dictionary` | (key, value) pairs d = {} for k, v in iterable: d[k] = v in the keyword argument list.  For example:  dict(one=1, two=2) |

### `eventHandler`

Базовые типы: `instance`

Base class for overriding and handling debug notifications

| Метод | Сигнатура | Описание |
|---|---|---|
| `onBreakpoint` | `onBreakpoint( (eventHandler)arg1, (int)arg2) -> eventResult` | Triggered breakpoint event. Parameter is int: ID of breakpoint For ignore event method must return eventResult.noChange |
| `onChangeBreakpoints` | `onChangeBreakpoints( (eventHandler)arg1) -> None` | Breakpoints is changed for current process |
| `onChangeLocalScope` | `onChangeLocalScope( (eventHandler)arg1) -> None` | The current local scope has been changed. There is no return value |
| `onChangeSymbolPaths` | `onChangeSymbolPaths( (eventHandler)arg1) -> None` | Symbol paths has been changed. There is no return value |
| `onCurrentThreadChange` | `onCurrentThreadChange( (eventHandler)arg1, (int)arg2) -> None` | The current thread has been changed, which implies that the current target and current process might also have changed. There is no return value |
| `onDebugOutput` | `onDebugOutput( (eventHandler)arg1, (str)arg2, (outputFlag)arg3) -> None` | Request debug output |
| `onException` | `onException( (eventHandler)arg1, (exceptionInfo)arg2) -> eventResult` | Triggered exception event. Parameter - exceptionInfo For ignore event method must return eventResult.noChange |
| `onExecutionStatusChange` | `onExecutionStatusChange( (eventHandler)arg1, (executionStatus)arg2) -> None` | Triggered execution status changed. Parameter - execution status. There is no return value |
| `onLoadModule` | `onLoadModule( (eventHandler)arg1, (int)arg2, (str)arg3) -> eventResult` | Triggered module load event. Parameter are long: module base, string: module name For ignore event method must return eventResult.noChange |
| `onStartInput` | `onStartInput( (eventHandler)arg1) -> None` | Request debug input |
| `onStopInput` | `onStopInput( (eventHandler)arg1) -> None` | Debug input is completed |
| `onThreadStart` | `onThreadStart( (eventHandler)arg1) -> eventResult` | New thread is started in the current process |
| `onThreadStop` | `onThreadStop( (eventHandler)arg1) -> eventResult` | A thread is stopped in the current thread |
| `onUnloadModule` | `onUnloadModule( (eventHandler)arg1, (int)arg2, (str)arg3) -> eventResult` | Triggered module unload event. Parameter are long: module base, string: module name For ignore event method must return eventResult.noChange |

### `eventResult`

Базовые типы: `enum`

Return value of event handler

| Метод | Сигнатура | Описание |
|---|---|---|
| `Break` | `` | Return value of event handler |
| `NoChange` | `` | Return value of event handler |
| `Proceed` | `` | Return value of event handler |
| `as_integer_ratio` | `` | Return integer ratio. Return a pair of integers, whose ratio is exactly equal to the original int and with a positive denominator. >>> (10).as_integer_ratio() (10, 1) >>> (-10).as_integer_ratio() (-10, 1) >>> (0).as_integer_ratio() (0, 1) |
| `bit_length` | `` | Number of bits necessary to represent self in binary. >>> bin(37) '0b100101' >>> (37).bit_length() 6 |
| `conjugate` | `` | Returns self, the complex conjugate of any int. |
| `denominator` | `` | the denominator of a rational number in lowest terms |
| `from_bytes` | `` | Return the integer represented by the given array of bytes. bytes Holds the array of bytes to convert.  The argument must either support the buffer protocol or be an iterable object producing bytes. Bytes and bytearray are examples of built-in objects that support the buffer protocol. byteorder The byte order used to represent the integer.  If byteorder is 'big', the most significant byte is at the beginning of the byte array.  If byteorder is 'little', the most significant byte is at the end of the byte array.  To request the native byte order of the host system, use `sys.byteorder' as the byte order value. signed Indicates whether two's complement is used to represent the integer. |
| `imag` | `` | the imaginary part of a complex number |
| `name` | `` |  |
| `names` | `dict() -> new empty dictionary` | (key, value) pairs d = {} for k, v in iterable: d[k] = v in the keyword argument list.  For example:  dict(one=1, two=2) |
| `numerator` | `` | the numerator of a rational number in lowest terms |
| `real` | `` | the real part of a complex number |
| `to_bytes` | `` | Return an array of bytes representing an integer. length Length of bytes object to use.  An OverflowError is raised if the integer is not representable with the given number of bytes. byteorder The byte order used to represent the integer.  If byteorder is 'big', the most significant byte is at the beginning of the byte array.  If byteorder is 'little', the most significant byte is at the end of the byte array.  To request the native byte order of the host system, use `sys.byteorder' as the byte order value. signed Determines whether two's complement is used to represent the integer. If signed is False and a negative integer is given, an OverflowError is raised. |
| `values` | `dict() -> new empty dictionary` | (key, value) pairs d = {} for k, v in iterable: d[k] = v in the keyword argument list.  For example:  dict(one=1, two=2) |

### `eventType`

Базовые типы: `enum`

Type of debug event

| Метод | Сигнатура | Описание |
|---|---|---|
| `Breakpoint` | `` | Type of debug event |
| `ChangeDebuggeeState` | `` | Type of debug event |
| `ChangeEngineState` | `` | Type of debug event |
| `ChangeSymbolState` | `` | Type of debug event |
| `CreateProcess` | `` | Type of debug event |
| `CreateThread` | `` | Type of debug event |
| `Exception` | `` | Type of debug event |
| `ExitProcess` | `` | Type of debug event |
| `ExitThread` | `` | Type of debug event |
| `LoadModule` | `` | Type of debug event |
| `SessionStatus` | `` | Type of debug event |
| `SystemError` | `` | Type of debug event |
| `UnloadModule` | `` | Type of debug event |
| `as_integer_ratio` | `` | Return integer ratio. Return a pair of integers, whose ratio is exactly equal to the original int and with a positive denominator. >>> (10).as_integer_ratio() (10, 1) >>> (-10).as_integer_ratio() (-10, 1) >>> (0).as_integer_ratio() (0, 1) |
| `bit_length` | `` | Number of bits necessary to represent self in binary. >>> bin(37) '0b100101' >>> (37).bit_length() 6 |
| `conjugate` | `` | Returns self, the complex conjugate of any int. |
| `denominator` | `` | the denominator of a rational number in lowest terms |
| `from_bytes` | `` | Return the integer represented by the given array of bytes. bytes Holds the array of bytes to convert.  The argument must either support the buffer protocol or be an iterable object producing bytes. Bytes and bytearray are examples of built-in objects that support the buffer protocol. byteorder The byte order used to represent the integer.  If byteorder is 'big', the most significant byte is at the beginning of the byte array.  If byteorder is 'little', the most significant byte is at the end of the byte array.  To request the native byte order of the host system, use `sys.byteorder' as the byte order value. signed Indicates whether two's complement is used to represent the integer. |
| `imag` | `` | the imaginary part of a complex number |
| `name` | `` |  |
| `names` | `dict() -> new empty dictionary` | (key, value) pairs d = {} for k, v in iterable: d[k] = v in the keyword argument list.  For example:  dict(one=1, two=2) |
| `numerator` | `` | the numerator of a rational number in lowest terms |
| `real` | `` | the real part of a complex number |
| `to_bytes` | `` | Return an array of bytes representing an integer. length Length of bytes object to use.  An OverflowError is raised if the integer is not representable with the given number of bytes. byteorder The byte order used to represent the integer.  If byteorder is 'big', the most significant byte is at the beginning of the byte array.  If byteorder is 'little', the most significant byte is at the end of the byte array.  To request the native byte order of the host system, use `sys.byteorder' as the byte order value. signed Determines whether two's complement is used to represent the integer. If signed is False and a negative integer is given, an OverflowError is raised. |
| `values` | `dict() -> new empty dictionary` | (key, value) pairs d = {} for k, v in iterable: d[k] = v in the keyword argument list.  For example:  dict(one=1, two=2) |

### `exceptionInfo`

Базовые типы: `instance`

Exception information

| Метод | Сигнатура | Описание |
|---|---|---|
| `exceptionAddress` | `` | The address where the exception occurred |
| `exceptionCode` | `` | The reason the exception occurred |
| `exceptionFlags` | `` | The exception flags |
| `exceptionRecord` | `` | A pointer to an associated EXCEPTION_RECORD structure |
| `firstChance` | `` | Specifies whether this exception has been previously encountered |
| `parameters` | `` | An array of additional arguments that describe the exception |

### `executionStatus`

Базовые типы: `enum`

Execution Status

| Метод | Сигнатура | Описание |
|---|---|---|
| `Break` | `` | Execution Status |
| `Go` | `` | Execution Status |
| `NoChange` | `` | Execution Status |
| `NoDebuggee` | `` | Execution Status |
| `as_integer_ratio` | `` | Return integer ratio. Return a pair of integers, whose ratio is exactly equal to the original int and with a positive denominator. >>> (10).as_integer_ratio() (10, 1) >>> (-10).as_integer_ratio() (-10, 1) >>> (0).as_integer_ratio() (0, 1) |
| `bit_length` | `` | Number of bits necessary to represent self in binary. >>> bin(37) '0b100101' >>> (37).bit_length() 6 |
| `conjugate` | `` | Returns self, the complex conjugate of any int. |
| `denominator` | `` | the denominator of a rational number in lowest terms |
| `from_bytes` | `` | Return the integer represented by the given array of bytes. bytes Holds the array of bytes to convert.  The argument must either support the buffer protocol or be an iterable object producing bytes. Bytes and bytearray are examples of built-in objects that support the buffer protocol. byteorder The byte order used to represent the integer.  If byteorder is 'big', the most significant byte is at the beginning of the byte array.  If byteorder is 'little', the most significant byte is at the end of the byte array.  To request the native byte order of the host system, use `sys.byteorder' as the byte order value. signed Indicates whether two's complement is used to represent the integer. |
| `imag` | `` | the imaginary part of a complex number |
| `name` | `` |  |
| `names` | `dict() -> new empty dictionary` | (key, value) pairs d = {} for k, v in iterable: d[k] = v in the keyword argument list.  For example:  dict(one=1, two=2) |
| `numerator` | `` | the numerator of a rational number in lowest terms |
| `real` | `` | the real part of a complex number |
| `to_bytes` | `` | Return an array of bytes representing an integer. length Length of bytes object to use.  An OverflowError is raised if the integer is not representable with the given number of bytes. byteorder The byte order used to represent the integer.  If byteorder is 'big', the most significant byte is at the beginning of the byte array.  If byteorder is 'little', the most significant byte is at the end of the byte array.  To request the native byte order of the host system, use `sys.byteorder' as the byte order value. signed Determines whether two's complement is used to represent the integer. If signed is False and a negative integer is given, an OverflowError is raised. |
| `values` | `dict() -> new empty dictionary` | (key, value) pairs d = {} for k, v in iterable: d[k] = v in the keyword argument list.  For example:  dict(one=1, two=2) |

### `memoryProtect`

Базовые типы: `enum`

Memory protection attributes

| Метод | Сигнатура | Описание |
|---|---|---|
| `PageExecute` | `` | Memory protection attributes |
| `PageExecuteRead` | `` | Memory protection attributes |
| `PageExecuteReadWrite` | `` | Memory protection attributes |
| `PageExecuteWriteCopy` | `` | Memory protection attributes |
| `PageNoAccess` | `` | Memory protection attributes |
| `PageReadOnly` | `` | Memory protection attributes |
| `PageReadWrite` | `` | Memory protection attributes |
| `PageWriteCopy` | `` | Memory protection attributes |
| `as_integer_ratio` | `` | Return integer ratio. Return a pair of integers, whose ratio is exactly equal to the original int and with a positive denominator. >>> (10).as_integer_ratio() (10, 1) >>> (-10).as_integer_ratio() (-10, 1) >>> (0).as_integer_ratio() (0, 1) |
| `bit_length` | `` | Number of bits necessary to represent self in binary. >>> bin(37) '0b100101' >>> (37).bit_length() 6 |
| `conjugate` | `` | Returns self, the complex conjugate of any int. |
| `denominator` | `` | the denominator of a rational number in lowest terms |
| `from_bytes` | `` | Return the integer represented by the given array of bytes. bytes Holds the array of bytes to convert.  The argument must either support the buffer protocol or be an iterable object producing bytes. Bytes and bytearray are examples of built-in objects that support the buffer protocol. byteorder The byte order used to represent the integer.  If byteorder is 'big', the most significant byte is at the beginning of the byte array.  If byteorder is 'little', the most significant byte is at the end of the byte array.  To request the native byte order of the host system, use `sys.byteorder' as the byte order value. signed Indicates whether two's complement is used to represent the integer. |
| `imag` | `` | the imaginary part of a complex number |
| `name` | `` |  |
| `names` | `dict() -> new empty dictionary` | (key, value) pairs d = {} for k, v in iterable: d[k] = v in the keyword argument list.  For example:  dict(one=1, two=2) |
| `numerator` | `` | the numerator of a rational number in lowest terms |
| `real` | `` | the real part of a complex number |
| `to_bytes` | `` | Return an array of bytes representing an integer. length Length of bytes object to use.  An OverflowError is raised if the integer is not representable with the given number of bytes. byteorder The byte order used to represent the integer.  If byteorder is 'big', the most significant byte is at the beginning of the byte array.  If byteorder is 'little', the most significant byte is at the end of the byte array.  To request the native byte order of the host system, use `sys.byteorder' as the byte order value. signed Determines whether two's complement is used to represent the integer. If signed is False and a negative integer is given, an OverflowError is raised. |
| `values` | `dict() -> new empty dictionary` | (key, value) pairs d = {} for k, v in iterable: d[k] = v in the keyword argument list.  For example:  dict(one=1, two=2) |

### `memoryState`

Базовые типы: `enum`

Memory state

| Метод | Сигнатура | Описание |
|---|---|---|
| `Commit` | `` | Memory state |
| `Free` | `` | Memory state |
| `Reserve` | `` | Memory state |
| `as_integer_ratio` | `` | Return integer ratio. Return a pair of integers, whose ratio is exactly equal to the original int and with a positive denominator. >>> (10).as_integer_ratio() (10, 1) >>> (-10).as_integer_ratio() (-10, 1) >>> (0).as_integer_ratio() (0, 1) |
| `bit_length` | `` | Number of bits necessary to represent self in binary. >>> bin(37) '0b100101' >>> (37).bit_length() 6 |
| `conjugate` | `` | Returns self, the complex conjugate of any int. |
| `denominator` | `` | the denominator of a rational number in lowest terms |
| `from_bytes` | `` | Return the integer represented by the given array of bytes. bytes Holds the array of bytes to convert.  The argument must either support the buffer protocol or be an iterable object producing bytes. Bytes and bytearray are examples of built-in objects that support the buffer protocol. byteorder The byte order used to represent the integer.  If byteorder is 'big', the most significant byte is at the beginning of the byte array.  If byteorder is 'little', the most significant byte is at the end of the byte array.  To request the native byte order of the host system, use `sys.byteorder' as the byte order value. signed Indicates whether two's complement is used to represent the integer. |
| `imag` | `` | the imaginary part of a complex number |
| `name` | `` |  |
| `names` | `dict() -> new empty dictionary` | (key, value) pairs d = {} for k, v in iterable: d[k] = v in the keyword argument list.  For example:  dict(one=1, two=2) |
| `numerator` | `` | the numerator of a rational number in lowest terms |
| `real` | `` | the real part of a complex number |
| `to_bytes` | `` | Return an array of bytes representing an integer. length Length of bytes object to use.  An OverflowError is raised if the integer is not representable with the given number of bytes. byteorder The byte order used to represent the integer.  If byteorder is 'big', the most significant byte is at the beginning of the byte array.  If byteorder is 'little', the most significant byte is at the end of the byte array.  To request the native byte order of the host system, use `sys.byteorder' as the byte order value. signed Determines whether two's complement is used to represent the integer. If signed is False and a negative integer is given, an OverflowError is raised. |
| `values` | `dict() -> new empty dictionary` | (key, value) pairs d = {} for k, v in iterable: d[k] = v in the keyword argument list.  For example:  dict(one=1, two=2) |

### `memoryType`

Базовые типы: `enum`

Memory type

| Метод | Сигнатура | Описание |
|---|---|---|
| `Image` | `` | Memory type |
| `Mapped` | `` | Memory type |
| `Private` | `` | Memory type |
| `as_integer_ratio` | `` | Return integer ratio. Return a pair of integers, whose ratio is exactly equal to the original int and with a positive denominator. >>> (10).as_integer_ratio() (10, 1) >>> (-10).as_integer_ratio() (-10, 1) >>> (0).as_integer_ratio() (0, 1) |
| `bit_length` | `` | Number of bits necessary to represent self in binary. >>> bin(37) '0b100101' >>> (37).bit_length() 6 |
| `conjugate` | `` | Returns self, the complex conjugate of any int. |
| `denominator` | `` | the denominator of a rational number in lowest terms |
| `from_bytes` | `` | Return the integer represented by the given array of bytes. bytes Holds the array of bytes to convert.  The argument must either support the buffer protocol or be an iterable object producing bytes. Bytes and bytearray are examples of built-in objects that support the buffer protocol. byteorder The byte order used to represent the integer.  If byteorder is 'big', the most significant byte is at the beginning of the byte array.  If byteorder is 'little', the most significant byte is at the end of the byte array.  To request the native byte order of the host system, use `sys.byteorder' as the byte order value. signed Indicates whether two's complement is used to represent the integer. |
| `imag` | `` | the imaginary part of a complex number |
| `name` | `` |  |
| `names` | `dict() -> new empty dictionary` | (key, value) pairs d = {} for k, v in iterable: d[k] = v in the keyword argument list.  For example:  dict(one=1, two=2) |
| `numerator` | `` | the numerator of a rational number in lowest terms |
| `real` | `` | the real part of a complex number |
| `to_bytes` | `` | Return an array of bytes representing an integer. length Length of bytes object to use.  An OverflowError is raised if the integer is not representable with the given number of bytes. byteorder The byte order used to represent the integer.  If byteorder is 'big', the most significant byte is at the beginning of the byte array.  If byteorder is 'little', the most significant byte is at the end of the byte array.  To request the native byte order of the host system, use `sys.byteorder' as the byte order value. signed Determines whether two's complement is used to represent the integer. If signed is False and a negative integer is given, an OverflowError is raised. |
| `values` | `dict() -> new empty dictionary` | (key, value) pairs d = {} for k, v in iterable: d[k] = v in the keyword argument list.  For example:  dict(one=1, two=2) |

### `module`

Базовые типы: `numVariant`

Class representing executable module

| Метод | Сигнатура | Описание |
|---|---|---|
| `begin` | `begin( (module)arg1) -> int` | Return start address of the module |
| `checksum` | `checksum( (module)arg1) -> int` | Return a image file checksum: IMAGE_OPTIONAL_HEADER.CheckSum |
| `containingRecord` | `containingRecord( (module)arg1, (int)arg2, (str)arg3, (str)arg4) -> typedVar` | Return instance of the typedVar class. It's value are loaded from the target memory.The start address is calculated by the same method as the standard macro CONTAINING_RECORD does |
| `end` | `end( (module)arg1) -> int` | Return end address of the module |
| `enumSymbols` | `enumSymbols( (module)arg1 [, (str)mask]) -> list` | Return list of tuple ( symbolname, offset ) |
| `enumTypes` | `enumTypes( (module)arg1 [, (str)mask]) -> list` | Return list of types name |
| `findSymbol` | `findSymbol( (module)arg1, (int)offset [, (bool)showDisplacement]) -> str` | Return symbol name by virtual address |
| `findSymbolAndDisp` | `findSymbolAndDisp( (module)arg1, (int)arg2) -> tuple` | Return tuple(symbol_name, displacement) by virtual address |
| `getFixedFileInfo` | `getFixedFileInfo( (module)arg1) -> FixedFileInfo` | Return FixedFileInfo |
| `getVersion` | `getVersion( (module)arg1) -> tuple` | Return tuple of the module's file version |
| `hasSymbol` | `hasSymbol( (module)arg1, (str)arg2) -> bool` | Check if a module has the specified symbol |
| `image` | `image( (module)arg1) -> str` | Return name of the image of the module |
| `isInteger` | `isInteger( (numVariant)arg1) -> bool` |  |
| `name` | `name( (module)arg1) -> str` | Return name of the module |
| `offset` | `offset( (module)arg1, (str)arg2) -> int` | Return offset of the symbol |
| `queryVersion` | `queryVersion( (module)arg1, (str)arg2) -> str` | Return string from the module's version resources |
| `reload` | `reload( (module)arg1) -> None` | (Re)load symbols for the module |
| `rva` | `rva( (module)arg1, (str)arg2) -> int` | Return rva of the symbol |
| `size` | `size( (module)arg1) -> int` | Return size of the module |
| `sizeof` | `sizeof( (module)arg1, (str)arg2) -> int` | Return a size of the type or variable |
| `symfile` | `symfile( (module)arg1) -> str` | Return the full path to the module's symbol information |
| `timestamp` | `timestamp( (module)arg1) -> int` | Return a low 32 bits of the time stamp of the image: IMAGE_FILE_HEADER.TimeDateStamp |
| `type` | `type( (module)arg1, (str)arg2) -> typeInfo` | Return typeInfo class by type name |
| `typedVar` | `typedVar( (module)arg1, (int)arg2) -> typedVar` | Return a typedVar class instance |
| `typedVarArray` | `typedVarArray( (module)arg1, (int)arg2, (str)arg3, (int)arg4) -> list` | Return a list of the typedVar class instances. Each item represents an item of the counted array in the target memory |
| `typedVarList` | `typedVarList( (module)arg1, (int)arg2, (str)arg3, (str)arg4) -> list` | Return a list of the typedVar class instances. Each item represents an item of the linked list in the target memory |
| `um` | `um( (module)arg1) -> bool` | Returns a flag that the module is a user-mode module |
| `unloaded` | `unloaded( (module)arg1) -> bool` | Returns a flag that the module was unloaded |

### `numVariant`

Базовые типы: `instance`

numVariant

| Метод | Сигнатура | Описание |
|---|---|---|
| `isInteger` | `isInteger( (numVariant)arg1) -> bool` |  |

### `outputFlag`

Базовые типы: `enum`

Set of output mask

| Метод | Сигнатура | Описание |
|---|---|---|
| `All` | `` | Set of output mask |
| `Debuggee` | `` | Set of output mask |
| `DebuggeePrompt` | `` | Set of output mask |
| `Error` | `` | Set of output mask |
| `ExtensionWarning` | `` | Set of output mask |
| `Normal` | `` | Set of output mask |
| `Prompt` | `` | Set of output mask |
| `PromptRegister` | `` | Set of output mask |
| `Status` | `` | Set of output mask |
| `Symbols` | `` | Set of output mask |
| `Verbose` | `` | Set of output mask |
| `Warning` | `` | Set of output mask |
| `as_integer_ratio` | `` | Return integer ratio. Return a pair of integers, whose ratio is exactly equal to the original int and with a positive denominator. >>> (10).as_integer_ratio() (10, 1) >>> (-10).as_integer_ratio() (-10, 1) >>> (0).as_integer_ratio() (0, 1) |
| `bit_length` | `` | Number of bits necessary to represent self in binary. >>> bin(37) '0b100101' >>> (37).bit_length() 6 |
| `conjugate` | `` | Returns self, the complex conjugate of any int. |
| `denominator` | `` | the denominator of a rational number in lowest terms |
| `from_bytes` | `` | Return the integer represented by the given array of bytes. bytes Holds the array of bytes to convert.  The argument must either support the buffer protocol or be an iterable object producing bytes. Bytes and bytearray are examples of built-in objects that support the buffer protocol. byteorder The byte order used to represent the integer.  If byteorder is 'big', the most significant byte is at the beginning of the byte array.  If byteorder is 'little', the most significant byte is at the end of the byte array.  To request the native byte order of the host system, use `sys.byteorder' as the byte order value. signed Indicates whether two's complement is used to represent the integer. |
| `imag` | `` | the imaginary part of a complex number |
| `name` | `` |  |
| `names` | `dict() -> new empty dictionary` | (key, value) pairs d = {} for k, v in iterable: d[k] = v in the keyword argument list.  For example:  dict(one=1, two=2) |
| `numerator` | `` | the numerator of a rational number in lowest terms |
| `real` | `` | the real part of a complex number |
| `to_bytes` | `` | Return an array of bytes representing an integer. length Length of bytes object to use.  An OverflowError is raised if the integer is not representable with the given number of bytes. byteorder The byte order used to represent the integer.  If byteorder is 'big', the most significant byte is at the beginning of the byte array.  If byteorder is 'little', the most significant byte is at the end of the byte array.  To request the native byte order of the host system, use `sys.byteorder' as the byte order value. signed Determines whether two's complement is used to represent the integer. If signed is False and a negative integer is given, an OverflowError is raised. |
| `values` | `dict() -> new empty dictionary` | (key, value) pairs d = {} for k, v in iterable: d[k] = v in the keyword argument list.  For example:  dict(one=1, two=2) |

### `stackFrame`

Базовые типы: `instance`

class for stack's frame representation

| Метод | Сигнатура | Описание |
|---|---|---|
| `findSymbol` | `findSymbol( (stackFrame)arg1) -> tuple` | return symbol for frame's instruction pointer |
| `fp` | `` | frame pointer |
| `frameOffset` | `` | Return a frame's offset |
| `getLocal` | `getLocal( (stackFrame)arg1, (str)arg2) -> typedVar` | return the function's local variable by it's name |
| `getLocals` | `getLocals( (stackFrame)arg1) -> list` | return set of function's local variables as a list of tuple (name, value) |
| `getParam` | `getParam( (stackFrame)arg1, (str)arg2) -> typedVar` | return function param by it's name |
| `getParams` | `getParams( (stackFrame)arg1) -> list` | return set of function's parameters as a list of tuple (name, value) |
| `getSourceLine` | `getSourceLine( (stackFrame)arg1) -> tuple` | return source line for stack frame's function |
| `instructionOffset` | `` | Return a frame's instruction offset |
| `ip` | `` | instruction pointer |
| `isInline` | `isInline( (stackFrame)arg1) -> bool` | this virtual frame of inlined function |
| `locals` | `` | return a set of function's local variables as a dict (name : value) |
| `params` | `` | return set of function's parameters as a dict (name : value) |
| `ret` | `` | return pointer |
| `returnOffset` | `` | Return a frame's return offset |
| `sp` | `` | stack pointer |
| `stackOffset` | `` | Return a frame's stack offset |
| `switchTo` | `switchTo( (stackFrame)arg1) -> None` | Make this frame a current |

### `symbolIterator`

Базовые типы: `instance`

Iterator for symbols

| Метод | Сигнатура | Описание |
|---|---|---|

### `symbolProvider`

Базовые типы: `instance`

Get abstract access to different type info sources

| Метод | Сигнатура | Описание |
|---|---|---|
| `iter` | `iter( (symbolProvider)arg1, (str)arg2) -> symbolIterator` | Return type iterator with specified mask |

### `syntheticSymbol`

Базовые типы: `instance`

Structure describes a synthetic symbol within a module

| Метод | Сигнатура | Описание |
|---|---|---|
| `moduleBase` | `` | The location in the target's virtual address space of the module's base address |
| `symbolId` | `` | The symbol ID of the symbol within the module |

### `systemVersion`

Базовые типы: `instance`

Operation system version

| Метод | Сигнатура | Описание |
|---|---|---|
| `buildNumber` | `` | Build number for the target's operating system |
| `buildString` | `` | String that identifies the build of the system |
| `servicePack` | `` | Service Pack Number |
| `win32Major` | `` | Major version number of the target's operating system |
| `win32Minor` | `` | Minor version number of the target's operating system |

### `targetHeap`

Базовые типы: `instance`

Class representing heap in the target process

| Метод | Сигнатура | Описание |
|---|---|---|
| `entries` | `entries( (targetHeap)arg1 [, (str)typeName [, (int)minSize [, (int)maxSize]]]) -> targetHeapIterator` | Return heap's entries iterator object |

### `targetHeapIterator`

Базовые типы: `instance`

iterator for typedVar array

| Метод | Сигнатура | Описание |
|---|---|---|

### `targetProcess`

Базовые типы: `instance`

Class representing process in the target system

| Метод | Сигнатура | Описание |
|---|---|---|
| `breakpoints` | `breakpoints( (targetProcess)arg1) -> list` | Return list of breakpoints for the target process |
| `currentThread` | `currentThread( (targetProcess)arg1) -> targetThread` | Return current thread |
| `exeName` | `` | Return the process executable file name |
| `getBreakpoint` | `getBreakpoint( (targetProcess)arg1, (int)arg2) -> breakpoint` | Return a breakpoint by it's index |
| `getCurrent` | `getCurrent() -> targetProcess` | Return a current process |
| `getManagedHeap` | `getManagedHeap( (targetProcess)arg1) -> targetHeap` | Return object representing a managed heap |
| `getManagedVar` | `getManagedVar( (targetProcess)arg1, (int)arg2) -> typedVar` | Return object representing a managed object in the target managed process |
| `getModule` | `getModule( (targetProcess)arg1, (int)arg2) -> module` | Return a module object by it's index |
| `getModuleByName` | `getModuleByName( (targetProcess)arg1, (str)arg2) -> module` | Return a module object by it's name |
| `getModuleByOffset` | `getModuleByOffset( (targetProcess)arg1, (int)arg2) -> module` | Return a module object by it's offset |
| `getNumber` | `getNumber() -> int` | Return number of processes |
| `getNumberBreakpoints` | `getNumberBreakpoints( (targetProcess)arg1) -> int` | Return number of breakpoints for this process |
| `getNumberModules` | `getNumberModules( (targetProcess)arg1) -> int` | Return number of modules for this process |
| `getNumberThreads` | `getNumberThreads( (targetProcess)arg1) -> int` | Return number of threads for this process |
| `getProcessById` | `getProcessById( (int)arg1) -> targetProcess` | Return process by id |
| `getThread` | `getThread( (targetProcess)arg1, (int)arg2) -> targetThread` | Return thread by its index |
| `getThreadById` | `getThreadById( (targetProcess)arg1, (int)arg2) -> targetThread` | Return thread by its index |
| `getThreadBySystemId` | `getThreadBySystemId( (targetProcess)arg1, (int)arg2) -> targetThread` | Return thread by tid |
| `id` | `` | Return process id |
| `isCurrent` | `isCurrent( (targetProcess)arg1) -> bool` | Check if the target is current |
| `isManaged` | `isManaged( (targetProcess)arg1) -> bool` | Check if the target process is managed |
| `modules` | `modules( (targetProcess)arg1) -> list` | Return list of modules for the target process |
| `peb` | `` | Return PEB address |
| `setCurrent` | `setCurrent( (targetProcess)arg1) -> None` | Set this process as a current |
| `systemID` | `` | Return system process ID ( PID ) |
| `threads` | `threads( (targetProcess)arg1) -> list` | Return list of threads for the target process |

### `targetSystem`

Базовые типы: `instance`

Class representing target system

| Метод | Сигнатура | Описание |
|---|---|---|
| `currentProcess` | `currentProcess( (targetSystem)arg1) -> targetProcess` | Return current process |
| `desc` | `` | Retunr target system description |
| `getCurrent` | `getCurrent() -> targetSystem` | Return current target system |
| `getNumber` | `getNumber() -> int` | Return number of systems |
| `getNumberProcesses` | `getNumberProcesses( (targetSystem)arg1) -> int` | Return processed number of the target system |
| `getProcess` | `getProcess( (targetSystem)arg1, (int)arg2) -> targetProcess` | Return process by index |
| `getProcessById` | `getProcessById( (targetSystem)arg1, (int)arg2) -> targetProcess` | Return process by id |
| `getProcessBySystemId` | `getProcessBySystemId( (targetSystem)arg1, (int)arg2) -> targetProcess` | Return process by PID |
| `getSystemById` | `getSystemById( (int)arg1) -> targetSystem` | Return target system by id |
| `id` | `` | Return id of the target system |
| `is64bitSystem` | `is64bitSystem( (targetSystem)arg1) -> bool` | Check if 64 bit system running |
| `isCurrent` | `isCurrent( (targetSystem)arg1) -> bool` | Check if the target is current |
| `isDumpAnalyzing` | `isDumpAnalyzing( (targetSystem)arg1) -> bool` | Check if it is a dump analyzing ( not living debuggee ) |
| `isKernelDebugging` | `isKernelDebugging( (targetSystem)arg1) -> bool` | Check if kernel debugging is running |
| `processes` | `processes( (targetSystem)arg1) -> list` | get list of processes for the target system |
| `setCurrent` | `setCurrent( (targetSystem)arg1) -> None` | set system as a current |

### `targetThread`

Базовые типы: `instance`

Class representing thread in the target process

| Метод | Сигнатура | Описание |
|---|---|---|
| `fp` | `` | frame pointer |
| `frameOffset` | `` | Return a frame's offset |
| `getCurrent` | `getCurrent() -> targetThread` | Return a current thread |
| `getNumber` | `getNumber() -> int` | Return number of threads |
| `getThreadById` | `getThreadById( (int)arg1) -> targetThread` | Return thread by id |
| `id` | `` | Return thread's id |
| `instructionOffset` | `` | Return an instruction offset |
| `ip` | `` | instruction pointer |
| `isCurrent` | `isCurrent( (targetThread)arg1) -> bool` | Check if this thread is current |
| `setCurrent` | `setCurrent( (targetThread)arg1) -> None` | Set this thread current |
| `sp` | `` | stack pointer |
| `stack` | `stack( (targetThread)arg1) -> list` | Get thread's stack trace |
| `stackOffset` | `` | Return a stack pointer |
| `systemID` | `` | Return system thread ID ( TID ) |
| `teb` | `` | Return TEB address |

### `typeInfo`

Базовые типы: `numVariant`

Class representing typeInfo

| Метод | Сигнатура | Описание |
|---|---|---|
| `append` | `append( (typeInfo)arg1, (str)arg2, (typeInfo)arg3) -> None` | Add a new field to custom defined struct |
| `arrayOf` | `arrayOf( (typeInfo)arg1, (int)arg2) -> typeInfo` | Return array of the type |
| `baseClass` | `baseClass( (typeInfo)arg1, (str)arg2) -> typeInfo` | Return a base class's type by name |
| `baseClassOffset` | `baseClassOffset( (typeInfo)arg1, (str)arg2) -> int` | Return a base class offset by name |
| `baseClasses` | `baseClasses( (typeInfo)arg1) -> list` | Return list of tuples ( baseClassName, baseClassOffset, baseClassType) |
| `bitOffset` | `bitOffset( (typeInfo)arg1) -> int` | Return bit field's offset |
| `bitWidth` | `bitWidth( (typeInfo)arg1) -> int` | Return bit field's length |
| `deref` | `deref( (typeInfo)arg1) -> typeInfo` | Return type of pointer |
| `field` | `field( (typeInfo)arg1, (int)arg2) -> typeInfo` | Return field's type by index |
| `fieldName` | `fieldName( (typeInfo)arg1, (int)arg2) -> str` | Return name of struct field by index |
| `fieldOffset` | `fieldOffset( (typeInfo)arg1, (str)arg2) -> int` | Return offset of the nonstatic field |
| `fields` | `fields( (typeInfo)arg1) -> list` | Return list of tuple ( filedName, fieldType ) |
| `getCallingConvention` | `getCallingConvention( (typeInfo)arg1) -> callingConvention` | Returns an indicator of a methods calling convention: callingConvention |
| `getClassParent` | `getClassParent( (typeInfo)arg1) -> typeInfo` | Return class parent |
| `getNumberBaseClasses` | `getNumberBaseClasses( (typeInfo)arg1) -> int` | Return number of base classes |
| `getNumberFields` | `getNumberFields( (typeInfo)arg1) -> int` | Return number of fields |
| `getNumberMethods` | `getNumberMethods( (typeInfo)arg1) -> int` | Return number of methods |
| `getTemplateArgs` | `getTemplateArgs( (typeInfo)arg1) -> list` | Return list if template arguments |
| `getTypedVar` | `getTypedVar( (typeInfo)arg1, (object)arg2) -> typedVar` | return typedVar instance |
| `hasField` | `hasField( (typeInfo)arg1, (str)arg2) -> bool` | Return True if type has a field with the specified name |
| `hasMethod` | `hasMethod( (typeInfo)arg1, (str)arg2) -> bool` | Return True if type has a method with the specified name |
| `isArray` | `isArray( (typeInfo)arg1) -> bool` | Return flag: type is array |
| `isBase` | `isBase( (typeInfo)arg1) -> bool` | Return flag: type is base |
| `isBitField` | `isBitField( (typeInfo)arg1) -> bool` | Return flag: type is bit field |
| `isConstField` | `isConstField( (typeInfo)arg1, (str)arg2) -> bool` | Return True if a field is a const field by field name |
| `isConstant` | `isConstant( (typeInfo)arg1) -> bool` | Return flag: type is constant |
| `isEnum` | `isEnum( (typeInfo)arg1) -> bool` | Return flag: type is enum |
| `isFunction` | `isFunction( (typeInfo)arg1) -> bool` | Return flag: type is function |
| `isInteger` | `isInteger( (numVariant)arg1) -> bool` |  |
| `isNoType` | `isNoType( (typeInfo)arg1) -> bool` | Return true if type is virtual table |
| `isPointer` | `isPointer( (typeInfo)arg1) -> bool` | Return flag: type is pointer |
| `isStaticField` | `isStaticField( (typeInfo)arg1, (str)arg2) -> bool` | Return True if a field is a static field by field name |
| `isTemplate` | `isTemplate( (typeInfo)arg1) -> bool` | Return true if type is template |
| `isUserDefined` | `isUserDefined( (typeInfo)arg1) -> bool` | Return flag: type is UDT |
| `isVoid` | `isVoid( (typeInfo)arg1) -> bool` | Return flag: type is void |
| `isVtbl` | `isVtbl( (typeInfo)arg1) -> bool` | Return true if no type is specified |
| `members` | `members( (typeInfo)arg1) -> list` | Return list of tuple ( memberName, fieldType ). Only defined member, not inherited from base class |
| `method` | `method( (typeInfo)arg1, (str)arg2) -> typeInfo` | Return method's type by name |
| `methodName` | `methodName( (typeInfo)arg1, (int)arg2) -> str` | Return method's name |
| `methods` | `methods( (typeInfo)arg1) -> list` | Return list of tuples ( methodName, methodPrototype ) |
| `name` | `name( (typeInfo)arg1) -> str` | Return type name |
| `ptrTo` | `ptrTo( (typeInfo)arg1 [, (int)ptrSize]) -> typeInfo` | Return pointer to the type |
| `scopeName` | `scopeName( (typeInfo)arg1) -> str` | Return name of type scope ( module name ) |
| `size` | `size( (typeInfo)arg1) -> int` | Return type size |
| `staticOffset` | `staticOffset( (typeInfo)arg1, (str)arg2) -> int` | Return offset of the static field |

### `typeInfoProvider`

Базовые типы: `instance`

Get abstract access to different type info sources

| Метод | Сигнатура | Описание |
|---|---|---|
| `getTypeByName` | `getTypeByName( (typeInfoProvider)arg1, (str)arg2) -> typeInfo` | Get type info by it's name |
| `typeIterator` | `typeIterator( (typeInfoProvider)arg1, (str)arg2) -> typeInfoProviderIterator` | Return type iterator with specified mask |

### `typeInfoProviderIterator`

Базовые типы: `instance`

iterator for type provider

| Метод | Сигнатура | Описание |
|---|---|---|

### `typedVar`

Базовые типы: `numVariant`

Class of non-primitive type object, child class of typeClass. Data from target is copied into object instance

| Метод | Сигнатура | Описание |
|---|---|---|
| `call` | `` | object call(tuple args, dict kwds) : |
| `castTo` | `castTo( (typedVar)arg1, (str)arg2) -> typedVar` | Cast variable to the type and return new typedVar instance |
| `deref` | `deref( (typedVar)arg1) -> typedVar` | Return value by pointer |
| `field` | `field( (typedVar)arg1, (str)arg2) -> typedVar` | Return field of structure |
| `fieldName` | `fieldName( (typedVar)arg1, (int)arg2) -> str` | Return name of struct field by index |
| `fieldOffset` | `fieldOffset( (typedVar)arg1, (str)arg2) -> int` | Return target field offset |
| `fields` | `fields( (typedVar)arg1) -> list` | Return list of tuple ( filedName, fieldOffset, fieldValue ) |
| `getAddress` | `getAddress( (typedVar)arg1) -> int` | Return virtual address |
| `getDebugEnd` | `getDebugEnd( (typedVar)arg1) -> int` | Return beginning location of the function's epilogue code (virtual address) |
| `getDebugStart` | `getDebugStart( (typedVar)arg1) -> int` | Return end location of the function's prologue code (virtual address) |
| `getLocation` | `getLocation( (typedVar)arg1) -> tuple` | Return location of the variable |
| `getNumberFields` | `getNumberFields( (typedVar)arg1) -> int` | Return number of fields |
| `hasField` | `hasField( (typedVar)arg1, (str)arg2) -> bool` | Check if a typedVar object has the specified field |
| `hasMethod` | `hasMethod( (typedVar)arg1, (str)arg2) -> bool` | Check if a typedVar object has the specified method |
| `isInteger` | `isInteger( (numVariant)arg1) -> bool` |  |
| `members` | `members( (typedVar)arg1) -> list` | Return list of tuple ( filedName, fieldOffset, fieldValue ) |
| `method` | `method( (typedVar)arg1, (str)name [, (str)prototype='']) -> typedVar` | Return method of class as an object attribute |
| `rawBytes` | `rawBytes( (typedVar)arg1) -> list` | Return list of bytes |
| `setField` | `setField( (typedVar)arg1, (str)arg2, (object)arg3) -> None` | Set field of structure |
| `sizeof` | `sizeof( (typedVar)arg1) -> int` | Return size of a variable in the target memory |
| `type` | `type( (typedVar)arg1) -> typeInfo` | Return typeInfo instance |

### `typedVarIterator`

Базовые типы: `instance`

iterator for typedVar array

| Метод | Сигнатура | Описание |
|---|---|---|

## Прочие объекты

| Имя | Тип | Значение |
|---|---|---|
| `pykd` | `module` | `<module 'pykd.pykd' from 'C:\\Users\\ALEX\\AppData\\Local\\Programs\\Python\\Python39\\lib\\site-packages\\pykd\\pykd.pyd'>` |
| `sys` | `module` | `<module 'sys' (built-in)>` |
| `version` | `str` | `'0.3.4.15'` |
