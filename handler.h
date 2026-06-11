#pragma once
#include <string>
#include "store.h"

class Handler {
public:
    Handler(Store& store) : store_(store) {}
    std::string handle(const std::string& command);

private:
    Store& store_;
};
