#include "loader.h"
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <iostream>

namespace {
    void report(const char *operation);
}

bool unload_library(Library &library) {
    if (library.handle && !FreeLibrary(static_cast<HMODULE>(library.handle))) {
        report("FreeLibrary");
        return false;
    }
    library = {};
    return true;
}

bool load_library(int number, Library &library) {
    const char *path = number == 1 ? ".\\implementation1.dll" : ".\\implementation2.dll";

    const HMODULE handle = LoadLibraryA(path);
    if (!handle) {
        report("LoadLibraryA");
        return false;
    }
    library.handle = handle;

    library.integral = reinterpret_cast<decltype(library.integral)>(GetProcAddress(handle, "SinIntegral"));
    if (!library.integral) {
        report("GetProcAddress SinIntegral");
        return false;
    }
    library.translate = reinterpret_cast<decltype(library.translate)>(GetProcAddress(handle, "translation"));
    if (!library.translate) {
        report("GetProcAddress translation");
        return false;
    }
    return true;
}

namespace {
    void report(const char *operation) {
        const DWORD error = GetLastError();
        std::cerr << operation << ": " << error << '\n';
    }
}
