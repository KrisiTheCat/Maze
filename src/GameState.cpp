#include "GameState.h"
#include "objects/Chaser.h"
#include "objects/Slime.h"
#include "objects/Portal.h"
#include <iostream>

#include "display/Logger.h"
#include "exceptions/UnexpectedCommand.h"
#include "objects/Key.h"
#include "objects/Smoke.h"
#include "objects/Empty.h"

using namespace std;

void GameState::win() {
    if (gameOverCallback) gameOverCallback(true);
    running = false;
}

void GameState::lose() {
    if (gameOverCallback) gameOverCallback(false);
    running = false;
}

GameState::GameState() : running(true), collectedKeys(0), totalKeys(0) {}

bool GameState::loadLevel(const string &filename) {
    vector<EntityData> entities;
    if (level.load(filename, entities)) {
        enemies.clear();
        for (const auto &entity: entities) {
            if (entity.type == 'P') player = make_unique<Player>(entity.x, entity.y);
            else if (entity.type == 'E' || entity.type == 'H' || entity.type == 'V') {
                unique_ptr<Enemy> enemy;
                if (entity.type == 'E') enemy = make_unique<Chaser>(entity.x, entity.y);
                else if (entity.type == 'H') enemy = make_unique<Slime>(entity.x, entity.y, 1, 0);
                else if (entity.type == 'V') enemy = make_unique<Slime>(entity.x, entity.y, 0, 1);

                enemy->setCallback([this]() {
                    Logger::info("Enemy triggered! Player loses.");
                    this->lose();
                });
                enemies.push_back(move(enemy));
            }
        }

        for (int r = 0; r < LEVEL_H; ++r) {
            for (int c = 0; c < LEVEL_W; ++c) {
                if (auto portal = dynamic_cast<Portal *>(level.get(c, r))) {
                    portal->setCallback([this]() {
                        Logger::info("Portal triggered! Checking keys...");
                        this->win();
                    });
                    portal->setCheckKeysCallback([this]() { return this->areKeysEnough(); });
                }
                if (auto key = dynamic_cast<Key *>(level.get(c, r))) {
                    totalKeys++;
                    key->setCallback([this]() {
                        Logger::info("Key collected! Total: " + to_string(this->collectedKeys + 1) + "/" + to_string(this->totalKeys));
                        this->collectedKeys++;
                    });
                }
                if (auto smoke = dynamic_cast<Smoke *>(level.get(c, r))) {
                    smoke->setCallback([this]() {
                        Logger::info("Smoke screen activated! Enemies will be smoked for 5 turns.");
                        Enemy::smoke(5);
                    });
                }
                if (auto pickable = dynamic_cast<Pickable *>(level.get(c, r))) {
                    pickable->setCollectedCallback([this, c, r]() {
                        Logger::info("Object collected at (" + to_string(c) + ", " + to_string(r) + ")");
                        this->level.set(c, r, make_unique<Empty>());
                    });
                }
            }
        }
        return true;
    }
    return false;
}

void GameState::tick(const Command cmd) {
    int dx = 0, dy = 0;
    switch (cmd) {
        case Command::QUIT: running = false;
            return;
        case Command::GO_LEFT: dx = -1;
            break;
        case Command::GO_RIGHT: dx = 1;
            break;
        case Command::GO_UP: dy = -1;
            break;
        case Command::GO_DOWN: dy = 1;
            break;
        default: throw UnexpectedCommand();
    }

    if (!player->playerMove(dx, dy, level)) return;

    if (Enemy::isSmoked()) Enemy::smoke(-1);

    for (auto &enemy: enemies) {
        enemy->move(player.get(), level);
        if (enemy->getX() == player->getX() && enemy->getY() == player->getY()) {
            enemy->onTrigger();
        }
    }
}

bool GameState::isRunning() const { return running; }
Level &GameState::getLevel() { return level; }
const Level &GameState::getLevel() const { return level; }
const Player &GameState::getPlayer() const { return *player; }
int GameState::getKeysCollected() const { return collectedKeys; }
int GameState::getKeysTotal() const { return totalKeys; }
bool GameState::areKeysEnough() const { return collectedKeys == totalKeys; }
const vector<unique_ptr<Enemy> > &GameState::getEnemies() const { return enemies; }
