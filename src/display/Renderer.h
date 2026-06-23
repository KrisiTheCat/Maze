#pragma once

#include <windows.h>
#include "../config.h"
#include "sprites/SpriteManager.h"
#include <vector>

class GameState;

class Renderer {
    HANDLE hConsole;
    const SpriteManager& spriteManager;
    std::vector<std::vector<SpriteID>> prevCells;
    std::vector<std::vector<bool>> prevDimmed;
public:
    explicit Renderer(const SpriteManager& manager);
    void render(const GameState& state);
};
