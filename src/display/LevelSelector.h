#pragma once
#include <string>
#include <vector>
#include "../levels/LevelManager.h"

class LevelSelector {
    LevelManager& levelManager;
    int selection;

    void setCursorPosition(int x, int y);
    void setTextColor(unsigned short color);

public:
    explicit LevelSelector(LevelManager& manager);
    std::string selectLevel();
};
