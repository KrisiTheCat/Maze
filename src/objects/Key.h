#pragma once
#include "Object.h"
#include "interfaces/Pickable.h"
#include "interfaces/Triggerable.h"

class Key : public Object, public Pickable, public Triggerable {
public:
    Key(): Object(SpriteID::SP_KEY) {}
    virtual ~Key() = default;
};
