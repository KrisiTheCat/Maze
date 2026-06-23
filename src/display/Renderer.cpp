#include "Renderer.h"
#include "../GameState.h"
#include "../objects/Key.h"
#include "../objects/Enemy.h"
#include <iostream>
#include <vector>

Renderer::Renderer(const SpriteManager& manager)
    : spriteManager(manager), hConsole(GetStdHandle(STD_OUTPUT_HANDLE)) {}

void Renderer::render(const GameState& state) {
    const Level& level = state.getLevel();
    const Player& player = state.getPlayer();
    const auto& enemies = state.getEnemies();

    if (prevCells.empty()) {
        prevCells.assign(LEVEL_H, std::vector<SpriteID>(LEVEL_W, SpriteID::SP_EMPTY));
        prevDimmed.assign(LEVEL_H, std::vector<bool>(LEVEL_W, false));
    }

    std::vector<std::vector<const Object*>> viewCell(LEVEL_H, std::vector<const Object*>(LEVEL_W));
    for (int r = 0; r < LEVEL_H; ++r) {
        for (int c = 0; c < LEVEL_W; ++c) {
            viewCell[r][c] = level.get(c, r);
        }
    }
    viewCell[player.getY()][player.getX()] = &player;
    for (const auto& enemy : enemies) {
        viewCell[enemy->getY()][enemy->getX()] = enemy.get();
    }

    for (int r = 0; r < LEVEL_H; ++r) {
        for (int c = 0; c < LEVEL_W; ++c) {
            const Object* obj = viewCell[r][c];
            SpriteID id = obj ? obj->getID() : SpriteID::SP_EMPTY;
            bool dimmed = (obj && dynamic_cast<const Enemy*>(obj) && Enemy::isSmoked());

            if (id == prevCells[r][c] && dimmed == prevDimmed[r][c]) continue;

            SHORT startX = static_cast<SHORT>(c * SPRITE_COLS);
            SHORT startY = static_cast<SHORT>(HEADER_HEIGHT + 1 + r * SPRITE_ROWS);
            COORD coord{ startX, startY };

            const Sprite& s = spriteManager.getSprite(id);

            for (int pr = 0; pr < SPRITE_ROWS; ++pr) {
                coord.Y = startY + pr;
                coord.X = startX;
                SetConsoleCursorPosition(hConsole, coord);

                for (int pc = 0; pc < SPRITE_COLS; ++pc) {
                    WORD attribute = s.data[pr][pc].attribute;
                    if (dimmed) attribute = GY;
                    SetConsoleTextAttribute(hConsole, attribute);
                    DWORD written;
                    WriteConsoleA(hConsole, &s.data[pr][pc].symbol, 1, &written, NULL);
                }
            }

            prevCells[r][c] = id;
            prevDimmed[r][c] = dimmed;
        }
    }

}
