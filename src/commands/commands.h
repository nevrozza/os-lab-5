#pragma once
#include "../loader/loader.h"
#include <iosfwd>
#include <string>

// Команды 1 и 2; переключение 0 обрабатывает program2
void execute(std::istream &input, const std::string &command, const Library &library);
