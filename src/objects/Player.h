#pragma once

#include "Entity.h"

class Level;

class Player : public Entity {
    int smokeScreens;
public:
    Player(int startX, int startY);
    int getSmokeScreens() const;
    bool playerMove(int dx, int dy, Level& level);
};
