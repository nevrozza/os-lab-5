#include "loader.h"
#include <dlfcn.h>
#include <iostream>

namespace {
    bool check_dlsym_error();
    void report_dlerror(const char *operation);
}

bool unload_library(Library &library) {
    if (library.handle && dlclose(library.handle) != 0) {
        report_dlerror("dlclose");
        return false;
    }
    library = {};
    return true;
}

bool load_library(int number, Library &library) {
    const char *path = number == 1 ? "./libimplementation1.so" : "./libimplementation2.so";

    library.handle = dlopen(path, RTLD_NOW);
    if (!library.handle) {
        report_dlerror("dlopen");
        return false;
    }
    // dlerror сбрасывает старую ошибку; после dlsym проверяем новую
    dlerror();
    library.integral = reinterpret_cast<decltype(library.integral)>(dlsym(library.handle, "SinIntegral"));
    if (!check_dlsym_error()) return false;
    dlerror();
    library.translate = reinterpret_cast<decltype(library.translate)>(dlsym(library.handle, "translation"));
    if (!check_dlsym_error()) return false;
    if (!library.integral || !library.translate) {
        std::cerr << "Error: null function address\n";
        return false;
    }
    return true;
}

namespace {
    bool check_dlsym_error() {
        const char *error = dlerror();
        if (!error) return true;
        std::cerr << "dlsym: " << error << '\n';
        return false;
    }

    void report_dlerror(const char *operation) {
        const char *error = dlerror();
        if (!error) error = "unknown error";
        std::cerr << operation << ": " << error << '\n';
    }
}
