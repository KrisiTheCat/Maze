#pragma once

#include "../../config.h"

class Player;

class Triggerable {
    CallbackPtr callback;
public:
    virtual ~Triggerable() = default;
    virtual bool shouldTrigger() const;
    void onTrigger() const;
    void setCallback(const Callback& c);
};
