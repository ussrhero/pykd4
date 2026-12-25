// Hand-written implementation of pykd.typeInfo (batch 1 of docs/PORTING.md).
//
// Wraps kdlib::TypeInfoPtr. Members that need typedVar (getTypedVar) or are not
// available in kdlib raise NotImplementedError; everything else maps 1:1.

#include <pybind11/pybind11.h>

#include "enum_result.h"
#include "gil.h"

#include <kdlib/kdlib.h>

#include "numvariant.h"

#include <string>
#include <utility>

namespace py = pybind11;

namespace {

[[noreturn]] void notImplemented(const char* what)
{
    PyErr_Format(PyExc_NotImplementedError, "%s is not implemented yet", what);
    throw py::error_already_set();
}

struct PyTypeInfo : pykd4::PyNumVariant
{
    kdlib::TypeInfoPtr type;

    explicit PyTypeInfo(kdlib::TypeInfoPtr type_) : type(std::move(type_)) {}

    kdlib::NumVariant getValue() const override { return type->getValue(); }
};

struct BaseTypesTag
{
};

PyTypeInfo wrap(const kdlib::TypeInfoPtr& type)
{
    return PyTypeInfo{type};
}

}  // namespace

// Used by module.type() in src/module_impl.cpp.
py::object makeTypeInfoObject(const kdlib::TypeInfoPtr& type)
{
    return py::cast(wrap(type));
}

// Used by callFunctionByAddr() in src/call_impl.cpp.
kdlib::TypeInfoPtr getTypeInfoPtr(py::handle object)
{
    return py::cast<PyTypeInfo&>(object).type;
}

// Implemented in src/typedvar_impl.cpp.
py::object makeTypedVarObject(const kdlib::TypedVarPtr& var);
kdlib::TypedVarPtr loadTypedVarFromStorage(const kdlib::TypeInfoPtr& type, py::handle storage);

void register_typeinfo(py::module_& m)
{
    auto typeInfoClass = py::class_<PyTypeInfo, pykd4::PyNumVariant>(
        m, "typeInfo", "Class representing typeInfo")
        .def(py::init([](const std::wstring& name) { return wrap(kdlib::loadType(name)); }),
             py::arg("arg2"))

        .def("name", [](PyTypeInfo& self) { return self.type->getName(); }, "Return type name")
        .def("scopeName", [](PyTypeInfo& self) { return self.type->getScopeName(); },
             "Return name of type scope ( module name )")
        .def("size", [](PyTypeInfo& self) { return self.type->getSize(); }, "Return type size")

        .def("fields", [](PyTypeInfo& self) {
                py::list result;
                for (size_t i = 0; i < self.type->getElementCount(); ++i)
                    result.append(py::make_tuple(self.type->getElementName(i),
                                                 wrap(self.type->getElement(i))));
                return result;
             },
             "Return list of (field_name, typeInfo)")
        .def("field", [](PyTypeInfo& self, const std::wstring& name) {
                return wrap(self.type->getElement(name));
             }, py::arg("arg2"), "Return field typeInfo by name")
        .def("field", [](PyTypeInfo& self, size_t index) {
                return wrap(self.type->getElement(index));
             }, py::arg("arg2"), "Return field typeInfo by index")
        .def("fieldName", [](PyTypeInfo& self, size_t index) {
                return self.type->getElementName(index);
             }, py::arg("arg2"), "Return field name by index")
        .def("fieldOffset", [](PyTypeInfo& self, const std::wstring& name) {
                return static_cast<long long>(self.type->getElementOffset(name));
             }, py::arg("arg2"), "Return offset of the nonstatic field")
        .def("fieldOffset", [](PyTypeInfo& self, size_t index) {
                return static_cast<long long>(self.type->getElementOffset(index));
             }, py::arg("arg2"), "Return offset of the nonstatic field by index")
        .def("staticOffset", [](PyTypeInfo& self, const std::wstring& name) {
                return static_cast<unsigned long long>(self.type->getElementVa(name));
             }, py::arg("arg2"), "Return offset of the static field")
        .def("getNumberFields", [](PyTypeInfo& self) { return self.type->getElementCount(); },
             "Return number of fields")
        .def("hasField", [](PyTypeInfo& self, const std::wstring& name) {
                try {
                    return self.type->getElement(name) != nullptr;
                } catch (const kdlib::DbgException&) {
                    return false;
                }
             }, py::arg("arg2"), "Check if the type has a field")
        .def("isStaticField", [](PyTypeInfo& self, const std::wstring& name) {
                return self.type->isStaticMember(name);
             }, py::arg("arg2"), "Return True if a field is a static field")
        .def("isStaticField", [](PyTypeInfo& self, size_t index) {
                return self.type->isStaticMember(index);
             }, py::arg("arg2"), "Return True if a field is a static field by index")
        .def("isConstField", [](PyTypeInfo& self, const std::wstring& name) {
                return self.type->isConstMember(name);
             }, py::arg("arg2"), "Return True if a field is const")
        .def("isConstField", [](PyTypeInfo& self, size_t index) {
                return self.type->isConstMember(index);
             }, py::arg("arg2"), "Return True if a field is const by index")

        .def("bitOffset", [](PyTypeInfo& self) { return self.type->getBitOffset(); },
             "Return bit offset of the bit field")
        .def("bitWidth", [](PyTypeInfo& self) { return self.type->getBitWidth(); },
             "Return bit width of the bit field")

        .def("isArray", [](PyTypeInfo& self) { return self.type->isArray(); })
        .def("isPointer", [](PyTypeInfo& self) { return self.type->isPointer(); })
        .def("isVoid", [](PyTypeInfo& self) { return self.type->isVoid(); })
        .def("isBase", [](PyTypeInfo& self) { return self.type->isBase(); })
        .def("isUserDefined", [](PyTypeInfo& self) { return self.type->isUserDefined(); })
        .def("isConstant", [](PyTypeInfo& self) { return self.type->isConstant(); })
        .def("isEnum", [](PyTypeInfo& self) { return self.type->isEnum(); })
        .def("isBitField", [](PyTypeInfo& self) { return self.type->isBitField(); })
        .def("isFunction", [](PyTypeInfo& self) { return self.type->isFunction(); })
        .def("isVtbl", [](PyTypeInfo& self) { return self.type->isVtbl(); })
        .def("isNoType", [](PyTypeInfo& self) { return self.type->isNoType(); })
        .def("isTemplate", [](PyTypeInfo& self) { return self.type->isTemplate(); })

        .def("ptrTo", [](PyTypeInfo& self, size_t ptrSize) {
                return wrap(self.type->ptrTo(ptrSize));
             }, py::arg("ptrSize") = 0, "Return pointer type to this type")
        .def("deref", [](PyTypeInfo& self) { return wrap(self.type->deref()); },
             "Return type the pointer points to")
        .def("arrayOf", [](PyTypeInfo& self, size_t count) {
                return wrap(self.type->arrayOf(count));
             }, py::arg("arg2"), "Return array type")

        .def("baseClass", [](PyTypeInfo& self, const std::wstring& name) {
                return wrap(self.type->getBaseClass(name));
             }, py::arg("arg2"), "Return base class typeInfo")
        .def("baseClass", [](PyTypeInfo& self, size_t index) {
                return wrap(self.type->getBaseClass(index));
             }, py::arg("arg2"), "Return base class typeInfo by index")
        .def("baseClassOffset", [](PyTypeInfo& self, const std::wstring& name) {
                return static_cast<long long>(self.type->getBaseClassOffset(name));
             }, py::arg("arg2"), "Return offset of the base class")
        .def("baseClassOffset", [](PyTypeInfo& self, size_t index) {
                return static_cast<long long>(self.type->getBaseClassOffset(index));
             }, py::arg("arg2"), "Return offset of the base class by index")
        .def("baseClasses", [](PyTypeInfo& self) {
                py::list result;
                for (size_t i = 0; i < self.type->getBaseClassesCount(); ++i) {
                    const auto base = self.type->getBaseClass(i);
                    result.append(py::make_tuple(
                        base->getName(),
                        static_cast<long long>(self.type->getBaseClassOffset(i)), wrap(base)));
                }
                return result;
             },
             "Return list of (name, offset, typeInfo) for base classes")
        .def("getNumberBaseClasses", [](PyTypeInfo& self) {
                return self.type->getBaseClassesCount();
             })

        .def("method", [](PyTypeInfo& self, const std::wstring& name) {
                return wrap(self.type->getMethod(name));
             }, py::arg("arg2"), "Return method typeInfo by name")
        .def("method", [](PyTypeInfo& self, size_t index) {
                return wrap(self.type->getMethod(index));
             }, py::arg("arg2"), "Return method typeInfo by index")
        .def("methodName", [](PyTypeInfo& self, size_t index) {
                return self.type->getMethodName(index);
             }, py::arg("arg2"), "Return method name by index")
        .def("methods", [](PyTypeInfo& self) {
                py::list result;
                for (size_t i = 0; i < self.type->getMethodsCount(); ++i)
                    result.append(wrap(self.type->getMethod(i)));
                return result;
             },
             "Return list of methods")
        .def("members", [](PyTypeInfo& self) {
                py::list result;
                for (size_t i = 0; i < self.type->getElementCount(); ++i) {
                    if (!self.type->isInheritedMember(i))
                        result.append(py::make_tuple(self.type->getElementName(i),
                                                     wrap(self.type->getElement(i))));
                }
                return result;
             },
             "Return list of (member_name, typeInfo) for fields and methods")
        .def("getNumberMethods", [](PyTypeInfo& self) { return self.type->getMethodsCount(); })
        .def("hasMethod", [](PyTypeInfo& self, const std::wstring& name) {
                try {
                    return self.type->getMethod(name) != nullptr;
                } catch (const kdlib::DbgException&) {
                    return false;
                }
             }, py::arg("arg2"), "Check if the type has a method")
        .def("getCallingConvention", [](PyTypeInfo& self) {
                return pykd4::enumFromValue(
                    "callingConvention",
                    static_cast<long long>(self.type->getCallingConvention()));
             })
        .def("getClassParent", [](PyTypeInfo& self) { return wrap(self.type->getClassParent()); })
        .def("getTemplateArgs", [](PyTypeInfo& self) {
                py::list result;
                for (size_t i = 0; i < self.type->getTemplateArgsCount(); ++i)
                    result.append(self.type->getTemplateArg(i));
                return result;
             })
        .def("append", [](PyTypeInfo& self, const std::wstring& name, PyTypeInfo& fieldType) {
                self.type->appendField(name, fieldType.type);
             },
             py::arg("arg2"), py::arg("arg3"), "Append a field to a synthetic struct/union")

        // Needs typedVar (batch 2).
        .def("getTypedVar", [](PyTypeInfo& self, const py::object& storage) {
                return makeTypedVarObject(loadTypedVarFromStorage(self.type, storage));
             },
             py::arg("arg2"),
             "Load a typedVar of this type from an address or a data buffer")
        .def("__str__", [](PyTypeInfo& self) { return self.type->str(); });

    const auto fieldOrMethod = [](PyTypeInfo& self, const std::wstring& name) -> py::object {
        try {
            if (auto field = self.type->getElement(name))
                return makeTypeInfoObject(field);
        } catch (const kdlib::DbgException&) {
        }
        try {
            if (auto method = self.type->getMethod(name))
                return makeTypeInfoObject(method);
        } catch (const kdlib::DbgException&) {
        }
        return py::object();
    };

    typeInfoClass
        .def("__len__", [](PyTypeInfo& self) { return self.type->getElementCount(); })
        .def("__getitem__", [](PyTypeInfo& self, size_t index) -> py::object {
                try {
                    return makeTypeInfoObject(self.type->getElement(index));
                } catch (const kdlib::DbgException&) {
                    throw py::index_error("index out of range");
                }
             }, py::arg("index"))
        .def("__getitem__", [fieldOrMethod](PyTypeInfo& self, const std::wstring& name) -> py::object {
                py::object value = fieldOrMethod(self, name);
                if (!value)
                    throw py::key_error("no such field or method");
                return value;
             }, py::arg("name"))
        .def("__getattr__", [fieldOrMethod](PyTypeInfo& self, const std::wstring& name) -> py::object {
                py::object value = fieldOrMethod(self, name);
                if (!value)
                    throw py::attribute_error("no such field or method");
                return value;
             })
        .def("__dir__", [](PyTypeInfo& self) {
                py::list names;
                for (size_t i = 0; i < self.type->getElementCount(); ++i)
                    names.append(self.type->getElementName(i));
                for (size_t i = 0; i < self.type->getMethodsCount(); ++i)
                    names.append(self.type->getMethodName(i));
                return names;
             })
        .def("__contains__", [](PyTypeInfo& self, const std::wstring& name) {
                try {
                    if (self.type->getElement(name))
                        return true;
                } catch (const kdlib::DbgException&) {
                }
                try {
                    if (self.type->getMethod(name))
                        return true;
                } catch (const kdlib::DbgException&) {
                }
                return false;
             })
        .def("__bool__", [](PyTypeInfo&) { return true; });

    // Type factories available in the reference API.
    m.def(
        "createStruct",
        [](const std::wstring& name, size_t align) {
            return wrap(kdlib::defineStruct(name, align));
        },
        py::arg("name"), py::arg("align") = 0, "Create a synthetic struct type");
    m.def(
        "createUnion",
        [](const std::wstring& name, size_t align) {
            return wrap(kdlib::defineUnion(name, align));
        },
        py::arg("name"), py::arg("align") = 0, "Create a synthetic union type");
    m.def(
        "defineFunction",
        [](PyTypeInfo& returnType, int callingConvention) {
            return wrap(kdlib::defineFunction(
                returnType.type, static_cast<kdlib::CallingConventionType>(callingConvention)));
        },
        py::arg("returnType"),
        py::arg("callconv") = static_cast<int>(kdlib::CallConv_NearC),
        "Create a synthetic function type");

    m.def(
        "getTypeFromSource",
        [](const std::wstring& sourceCode, const std::wstring& typeName,
           const std::wstring& compileOptions) {
            kdlib::TypeInfoPtr type;
            {
                pykd4::AutoRestorePyState release;
                type = kdlib::compileType(sourceCode, typeName, compileOptions);
            }
            return wrap(type);
        },
        py::arg("sourceCode"), py::arg("typeName"), py::arg("compileOptions") = L"",
        "Create a typeInfo from C/C++ source code");

    // Base type constants: baseTypes.Int4B is a typeInfo for kdlib::loadType("Int4B").
    auto baseTypes = py::class_<BaseTypesTag>(m, "baseTypes", "base types enumeration");
    baseTypes.def_property_readonly_static("UInt1B", [](py::object) {
        return makeTypeInfoObject(kdlib::loadType(L"UInt1B"));
    });
    baseTypes.def_property_readonly_static("UInt2B", [](py::object) {
        return makeTypeInfoObject(kdlib::loadType(L"UInt2B"));
    });
    baseTypes.def_property_readonly_static("UInt4B", [](py::object) {
        return makeTypeInfoObject(kdlib::loadType(L"UInt4B"));
    });
    baseTypes.def_property_readonly_static("UInt8B", [](py::object) {
        return makeTypeInfoObject(kdlib::loadType(L"UInt8B"));
    });
    baseTypes.def_property_readonly_static("Int1B", [](py::object) {
        return makeTypeInfoObject(kdlib::loadType(L"Int1B"));
    });
    baseTypes.def_property_readonly_static("Int2B", [](py::object) {
        return makeTypeInfoObject(kdlib::loadType(L"Int2B"));
    });
    baseTypes.def_property_readonly_static("Int4B", [](py::object) {
        return makeTypeInfoObject(kdlib::loadType(L"Int4B"));
    });
    baseTypes.def_property_readonly_static("Int8B", [](py::object) {
        return makeTypeInfoObject(kdlib::loadType(L"Int8B"));
    });
    baseTypes.def_property_readonly_static("Long", [](py::object) {
        return makeTypeInfoObject(kdlib::loadType(L"Long"));
    });
    baseTypes.def_property_readonly_static("ULong", [](py::object) {
        return makeTypeInfoObject(kdlib::loadType(L"ULong"));
    });
    baseTypes.def_property_readonly_static("Bool", [](py::object) {
        return makeTypeInfoObject(kdlib::loadType(L"Bool"));
    });
    baseTypes.def_property_readonly_static("Char", [](py::object) {
        return makeTypeInfoObject(kdlib::loadType(L"Char"));
    });
    baseTypes.def_property_readonly_static("WChar", [](py::object) {
        return makeTypeInfoObject(kdlib::loadType(L"WChar"));
    });
    baseTypes.def_property_readonly_static("VoidPtr", [](py::object) {
        return makeTypeInfoObject(kdlib::loadType(L"Void*"));
    });
    baseTypes.def_property_readonly_static("Float", [](py::object) {
        return makeTypeInfoObject(kdlib::loadType(L"Float"));
    });
    baseTypes.def_property_readonly_static("Double", [](py::object) {
        return makeTypeInfoObject(kdlib::loadType(L"Double"));
    });
}
