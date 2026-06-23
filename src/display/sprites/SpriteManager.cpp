#include "SpriteManager.h"

const char* SpriteManager::filePath = "resources/sprites/";

inline std::string getSpritePath(SpriteID id) {
    switch (id) {
        case SpriteID::SP_EMPTY:  return "empty.txt";
        case SpriteID::SP_WALL:   return "wall.txt";
        case SpriteID::SP_PLAYER: return "player.txt";
        case SpriteID::SP_ENEMY:  return "enemy.txt";
        case SpriteID::SP_SLIME:  return "slime.txt";
        case SpriteID::SP_PORTAL: return "portal.txt";
        case SpriteID::SP_KEY:    return "key.txt";
        case SpriteID::SP_SMOKE:  return "smoke.txt";
        default:                  return "empty.txt";
    }
}

void SpriteManager::loadAllSprites() {
    for (int i = 0; i < static_cast<int>(SpriteID::SP_COUNT); ++i) {
        SpriteID id = static_cast<SpriteID>(i);
        Sprite sprite;
        sprite.loadFromFile(filePath+getSpritePath(id));
        sprites[id] = sprite;
    }
}

const Sprite& SpriteManager::getSprite(SpriteID id) const {
    return sprites.at(id);
}