#include <iostream>
#include <conio.h>
#include <string>
#include <windows.h>
#include "config.h"
#include "display/sprites/SpriteManager.h"
#include "display/Renderer.h"
#include "GameState.h"
#include "levels/LevelManager.h"
#include "display/Header.h"
#include "display/LevelSelector.h"
#include "exceptions/UnexpectedCommand.h"
#include "display/Logger.h"
#include "exceptions/LevelValidationExceptions.h"

void waitForExit(const std::string& message = "Press any key to exit...") {
    std::cout << "\n" << message;
    _getch();
}

int main() {
    Logger::init();
    SpriteManager spriteManager;
    LevelManager levelManager;
    
    try {
        spriteManager.loadAllSprites();
        levelManager.discoverLevels();
    } catch (const std::exception& e) {
        Logger::error("Initialization Error", e);
        waitForExit("Initialization failed. Check logs.");
        return 1;
    }

    LevelSelector selector(levelManager);
    std::string selectedPath = selector.selectLevel();
    if (selectedPath.empty()) {
        Logger::warn("No levels found.");
        waitForExit();
        return 0;
    }

    GameState state;
    Header header([&state]() {
        return std::make_pair(state.getKeysCollected(), state.getKeysTotal());
    });

    state.setGameOverCallback([&header](bool win) {
        if (win) header.setWin();
        else header.setLose();
    });

    try {
        if (!state.loadLevel(selectedPath)) {
            waitForExit("Failed to load level.");
            return 1;
        }
    } catch (const LevelValidationException& e) {
        Logger::error("Validation Error", e);
        waitForExit();
        return 1;
    }

    Renderer renderer(spriteManager);
    bool shouldRerender = true;

    while (state.isRunning()) {
        if (shouldRerender) {
            header.display();
            renderer.render(state);
        }
        shouldRerender = true;

        try {
            int ch = tolower(_getch());
            state.tick(static_cast<Command>(ch));
        } catch (const UnexpectedCommand& e) {
            Logger::warn("User input", e);
            shouldRerender = false;
        }
    }

    header.display();
    renderer.render(state);
    waitForExit("Game Over! Press any key to exit...");

    return 0;
}