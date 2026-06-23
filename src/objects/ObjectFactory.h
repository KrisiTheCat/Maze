#pragma once

#include <memory>
#include "../config.h"
#include "Object.h"

class ObjectFactory {
public:
    static std::unique_ptr<Object> create(char tile);
};
