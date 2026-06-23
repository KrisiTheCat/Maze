#include "Portal.h"

void Portal::setCheckKeysCallback(ConditionCallback callback) {
    checkKeys = std::make_shared<ConditionCallback>(std::move(callback));
}

bool Portal::blocksPlayer() const {
    if (checkKeys && *checkKeys) {
        return !(*checkKeys)();
    }
    return true;
}

bool Portal::shouldTrigger() const {
    if (checkKeys && *checkKeys) {
        return (*checkKeys)();
    }
    return true;
}