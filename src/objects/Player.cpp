#include "Player.h"
#include "Empty.h"
#include "../levels/Level.h"
#include "interfaces/Pickable.h"
#include "interfaces/Triggerable.h"

Player::Player(int startX, int startY) : Entity(SpriteID::SP_PLAYER, startX, startY), smokeScreens(0) {}

int Player::getSmokeScreens() const { return smokeScreens; }

bool Player::playerMove(int dx, int dy, Level& level) {
    if (!checkMove(dx, dy, level)) return false;

    Object* target = level.get(x + dx, y + dy);

    if (auto triggerable = dynamic_cast<Triggerable*>(target)) {
        triggerable->onTrigger();
    }

    if (auto pickable = dynamic_cast<Pickable*>(target)) {
        pickable->onPick();
    }

    Entity::move(dx, dy);
    return true;
}
