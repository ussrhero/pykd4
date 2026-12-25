// Hand-written registration of the reference pykd enum classes.
//
// The original pykd enums are int subclasses with one distinct object per
// named constant (including aliases of the same numeric value), a writable
// `name` attribute on the named objects, and `names`/`values` dictionaries.
// Python's enum.IntEnum canonicalises aliases, so the enums are built from a
// small int subclass helper instead.

#include <pybind11/pybind11.h>
#include <pybind11/eval.h>

#include <cstddef>

#include "enum_result.h"

namespace py = pybind11;

namespace {

struct EnumEntry
{
    const char* name;
    long long value;
};

struct EnumDef
{
    const char* name;
    const EnumEntry* values;
    size_t valueCount;
};

template <size_t N>
constexpr size_t countOf(const EnumEntry (&)[N])
{
    return N;
}

const EnumEntry CPUType_values[] = {
    {"I386", 0}, {"AMD64", 1}, {"ARM64", 2}, {"ARM", 3},
};

const EnumEntry FileFlag_values[] = {
    {"Debug", 1}, {"PreRelease", 2}, {"Patched", 4},
    {"PrivateBuild", 8}, {"InfoInferred", 16}, {"SpecialBuild", 32},
};

const EnumEntry Location_values[] = {
    {"Reg", 2}, {"Memory", 1},
};

const EnumEntry ProcessDebugOptions_values[] = {
    {"BreakOnStart", 1}, {"BreakOnStop", 2}, {"DebugChildren", 4},
    {"NoDebugHeap", 8}, {"Default", 1},
};

const EnumEntry breakpointAccess_values[] = {
    {"Read", 1}, {"Write", 2}, {"Execute", 4},
};

const EnumEntry callingConvention_values[] = {
    {"NearC", 0}, {"FarC", 1}, {"NearPascal", 2}, {"FarPascal", 3},
    {"NearFast", 4}, {"FarFast", 5}, {"Skipped", 6}, {"NearStd", 7},
    {"FarStd0", 8}, {"NearSys", 9}, {"FarSys", 10}, {"ThisCall", 11},
    {"MipsCall", 12}, {"Generic", 13}, {"AlphaCall ", 14}, {"PpcCall", 15},
    {"ShCall", 16}, {"ArmCall", 17}, {"Am33Call", 18}, {"TriCall", 19},
    {"Sh5Call", 20}, {"M32RCall", 21}, {"ClrCall", 22}, {"Inline", 23},
};

const EnumEntry debugOptions_values[] = {
    {"AllowNetworkPaths", 4}, {"DisallowNetworkPaths", 8}, {"InitialBreak", 32},
    {"FinalBreak", 64}, {"FailIncompleteInformation", 512},
    {"DisableModuleSymbolLoad", 32768}, {"DisallowImageFileMapping", 131072},
    {"PreferDml", 262144},
};

const EnumEntry dumpFormat_values[] = {
    {"UserSmallFullMemory", 1}, {"UserSmallHandleData", 2},
    {"UserSmallUnloadedModules", 4}, {"UserSmallIndirectMemory", 8},
    {"UserSmallDataSegments", 16}, {"UserSmallFilterMemory", 32},
    {"UserSmallFilterPaths", 64}, {"UserSmallProcessThreadData", 128},
    {"UserSmallPrivateReadWriteMemory", 256}, {"UserSmallNoOptionalData", 512},
    {"UserSmallFullMemoryInfo", 1024}, {"UserSmallThreadInfo", 2048},
    {"UserSmallCodeSegments", 4096}, {"UserSmallNoAuxiliaryState", 8192},
    {"UserSmallFullAuxiliaryState", 16384}, {"UserSmallModuleHeaders", 32768},
    {"UserSmallFilterTriage", 65536}, {"UserSmallAddAvxXStateContext", 131072},
    {"UserSmallIptTrace", 262144}, {"UserSmallIgnoreInaccessibleMem", 134217728},
};

const EnumEntry dumpType_values[] = {
    {"Small", 1024}, {"Default", 1025}, {"Full", 1026}, {"Image", 1027},
    {"KernelSmall", 1024}, {"Kernel", 1025}, {"KernelFull", 1026},
};

const EnumEntry eventResult_values[] = {
    {"Proceed", 0}, {"NoChange", 1}, {"Break", 2},
};

const EnumEntry eventType_values[] = {
    {"Breakpoint", 1}, {"Exception", 2}, {"CreateThread", 3},
    {"ExitThread", 4}, {"CreateProcess", 5}, {"ExitProcess", 6},
    {"LoadModule", 7}, {"UnloadModule", 8}, {"SystemError", 9},
    {"SessionStatus", 10}, {"ChangeDebuggeeState", 11},
    {"ChangeEngineState", 12}, {"ChangeSymbolState", 13},
};

const EnumEntry executionStatus_values[] = {
    {"NoChange", 0}, {"Go", 1}, {"Break", 2}, {"NoDebuggee", 3},
};

const EnumEntry memoryProtect_values[] = {
    {"PageNoAccess", 1}, {"PageReadOnly", 2}, {"PageReadWrite", 4},
    {"PageWriteCopy", 2}, {"PageExecute", 16}, {"PageExecuteRead", 32},
    {"PageExecuteReadWrite", 64}, {"PageExecuteWriteCopy", 128},
};

const EnumEntry memoryState_values[] = {
    {"Commit", 4096}, {"Reserve", 8192}, {"Free", 65536},
};

const EnumEntry memoryType_values[] = {
    {"Mapped", 262144}, {"Image", 16777216}, {"Private", 131072},
};

const EnumEntry outputFlag_values[] = {
    {"Normal", 1}, {"Error", 2}, {"Warning", 4}, {"Verbose", 8},
    {"Prompt", 16}, {"PromptRegister", 32}, {"ExtensionWarning", 64},
    {"Debuggee", 128}, {"DebuggeePrompt", 256}, {"Symbols", 512},
    {"Status", 1024}, {"All", 2047},
};

const EnumDef kEnums[] = {
    {"CPUType", CPUType_values, countOf(CPUType_values)},
    {"FileFlag", FileFlag_values, countOf(FileFlag_values)},
    {"Location", Location_values, countOf(Location_values)},
    {"ProcessDebugOptions", ProcessDebugOptions_values, countOf(ProcessDebugOptions_values)},
    {"breakpointAccess", breakpointAccess_values, countOf(breakpointAccess_values)},
    {"callingConvention", callingConvention_values, countOf(callingConvention_values)},
    {"debugOptions", debugOptions_values, countOf(debugOptions_values)},
    {"dumpFormat", dumpFormat_values, countOf(dumpFormat_values)},
    {"dumpType", dumpType_values, countOf(dumpType_values)},
    {"eventResult", eventResult_values, countOf(eventResult_values)},
    {"eventType", eventType_values, countOf(eventType_values)},
    {"executionStatus", executionStatus_values, countOf(executionStatus_values)},
    {"memoryProtect", memoryProtect_values, countOf(memoryProtect_values)},
    {"memoryState", memoryState_values, countOf(memoryState_values)},
    {"memoryType", memoryType_values, countOf(memoryType_values)},
    {"outputFlag", outputFlag_values, countOf(outputFlag_values)},
};

const char* kEnumHelper = R"PY(
class enum(int):
    def __new__(cls, value=0):
        return int.__new__(cls, value)

    def _enum_repr(self):
        name = getattr(self, "name", None)
        cls = type(self)
        if name is None:
            return "{}.{}({})".format(cls.__module__, cls.__name__, int.__int__(self))
        return "{}.{}.{}".format(cls.__module__, cls.__name__, name)

    def __str__(self):
        name = getattr(self, "name", None)
        if name is not None:
            return name
        return self._enum_repr()

    def __repr__(self):
        return self._enum_repr()


def make_enum(module_name, name, members):
    cls = type(name, (enum,), {"__module__": module_name})
    names = {}
    values = {}
    for member_name, value in members:
        member = cls(value)
        member.name = member_name
        setattr(cls, member_name, member)
        names[member_name] = member
        values[int(member)] = member
    cls.names = names
    cls.values = values
    return cls
)PY";

}  // namespace

py::object pykd4::enumFromValue(const char* enumName, long long value)
{
    py::object enumClass = py::module_::import("pykd").attr(enumName);
    py::object named = enumClass.attr("values").attr("get")(py::int_(value));
    if (!named.is_none())
        return named;
    return enumClass(py::int_(value));
}

void register_enums(py::module_& m)
{
    py::dict helper;
    py::exec(kEnumHelper, helper, helper);
    py::object makeEnum = helper["make_enum"];
    const py::str moduleName = py::str(m.attr("__name__"));

    for (const auto& def : kEnums) {
        py::list members;
        for (size_t i = 0; i < def.valueCount; ++i)
            members.append(py::make_tuple(def.values[i].name, def.values[i].value));
        m.attr(def.name) = makeEnum(moduleName, def.name, members);
    }
}
