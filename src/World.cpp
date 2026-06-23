#include "World.h"
#include "objects/Player.h"
#include "objects/Enemy.h"
#include "objects/ObjectFactory.h"
#include "objects/Chaser.h"
#include "objects/Slime.h"

World::World() : grid(LEVEL_H), player(nullptr) {
    for (auto &row: grid) {
        row.resize(LEVEL_W);
    }
}

World &World::getInstance() {
    static World instance;
    return instance;
}

void World::init() {
    const char *mazeLayout[LEVEL_H] = {
        "111111111111111111",
        "1P0KM10001000000E1",
        "111101010101111101",
        "100000010001000001",
        "101111111111011111",
        "101000H00000010001",
        "101011111111110101",
        "10101000V000010101",
        "101010111111010101",
        "100010100M01010101",
        "111110101101010101",
        "100000101001010001",
        "101111101111011111",
        "1K0000000E000000X1",
        "111111111111111111"
    };

    for (int r = 0; r < LEVEL_H; ++r) {
        for (int c = 0; c < LEVEL_W; ++c) {
            char tile = mazeLayout[r][c];
            switch (tile) {
                case 'P': {
                    grid[r][c] = std::make_unique<Player>(c, r);
                    player = static_cast<Player *>(grid[r][c].get());
                    break;
                }
                case 'E': {
                    grid[r][c] = std::make_unique<Chaser>(c, r);
                    enemies.push_back(static_cast<Enemy *>(grid[r][c].get()));
                    break;
                }
                case 'H': {
                    grid[r][c] = std::make_unique<Slime>(c, r, 1, 0);
                    enemies.push_back(static_cast<Enemy *>(grid[r][c].get()));
                    break;
                }
                case 'V': {
                    grid[r][c] = std::make_unique<Slime>(c, r, 0, 1);
                    enemies.push_back(static_cast<Enemy *>(grid[r][c].get()));
                    break;
                }
                default:
                    grid[r][c] = ObjectFactory::create(tile);
                    break;
            }
        }
    }
}

void World::set(int x, int y, std::unique_ptr<Object> obj) {
    if (y >= 0 && y < static_cast<int>(grid.size()) && x >= 0 && x < static_cast<int>(grid[0].size())) {
        grid[y][x] = std::move(obj);
    }
}

Object *World::get(int x, int y) const {
    if (y >= 0 && y < static_cast<int>(grid.size()) && x >= 0 && x < static_cast<int>(grid[0].size())) {
        return grid[y][x].get();
    }
    return nullptr;
}

const std::vector<std::vector<std::unique_ptr<Object> > > &World::getGrid() const {
    return grid;
}

Player *World::getPlayer() const {
    return player;
}

const std::vector<Enemy *> &World::getEnemies() const {
    return enemies;
}
