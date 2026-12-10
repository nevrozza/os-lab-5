#pragma once
#include "../libraries/contracts.h"

struct Library {
    void *handle = nullptr;
    decltype(&SinIntegral) integral = nullptr;
    decltype(&translation) translate = nullptr;
};

bool load_library(int number, Library &library);
bool unload_library(Library &library);
