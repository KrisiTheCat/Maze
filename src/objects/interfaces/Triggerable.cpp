#include "Triggerable.h"

bool Triggerable::shouldTrigger() const {
    return true;
}

void Triggerable::onTrigger() const {
    if (callback && shouldTrigger()) (*callback)();
}

void Triggerable::setCallback(const Callback& c) {
    callback = std::make_shared<Callback>(c);
}
