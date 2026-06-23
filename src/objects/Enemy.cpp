#include "Enemy.h"
#include "../display/Logger.h"

int Enemy::smokedFor = 0;

Enemy::Enemy(SpriteID id, int startX, int startY) : Entity(id, startX, startY) {}

Enemy::Enemy(int startX, int startY) : Entity(SpriteID::SP_ENEMY, startX, startY) {}

void Enemy::smoke(int time) {
    smokedFor += time;
}

bool Enemy::isSmoked() {
    return smokedFor > 0;
}
