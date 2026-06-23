#include "Pickable.h"

void Pickable::setCollectedCallback(const Callback& c) {
    collectedCallback = std::make_shared<Callback>(c);
}

void Pickable::onPick() const {
    if (collectedCallback) (*collectedCallback)();
}
