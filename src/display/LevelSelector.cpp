#include "LevelSelector.h"
#include <iostream>
#include <conio.h>
#include <windows.h>

LevelSelector::LevelSelector(LevelManager& manager) : levelManager(manager), selection(0) {}

void LevelSelector::setCursorPosition(int x, int y) {
    static HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    COORD coord = { (SHORT)x, (SHORT)y };
    SetConsoleCursorPosition(hConsole, coord);
}

void LevelSelector::setTextColor(unsigned short color) {
    static HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, color);
}

std::string LevelSelector::selectLevel() {
    const std::vector<std::string>& levelFiles = levelManager.getLevels();
    if (levelFiles.empty()) return "";

    bool choosing = true;
    while (choosing) {
        setCursorPosition(0, 0);
        std::cout << "--- SELECT LEVEL ---\n\n";
        
        for (int i = 0; i < (int)levelFiles.size(); ++i) {
            std::string displayName = levelManager.getDisplayName(levelFiles[i]);

            if (i == selection) {
                setTextColor(FOREGROUND_RED | FOREGROUND_INTENSITY);
                std::cout << " > " << displayName << "   \n";
                setTextColor(FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE); 
            } else {
                std::cout << "   " << displayName << "   \n";
            }
        }
        
        std::cout << "\n(Use W/S or Arrow Keys, Enter to Select)\n";

        int ch = _getch();
        if (ch == 0 || ch == 224) {
            ch = _getch();
            if (ch == 72) { // Up
                selection = (selection - 1 + levelFiles.size()) % levelFiles.size();
            } else if (ch == 80) { // Down
                selection = (selection + 1) % levelFiles.size();
            }
        } else {
            ch = tolower(ch);
            if (ch == 'w') {
                selection = (selection - 1 + levelFiles.size()) % levelFiles.size();
            } else if (ch == 's') {
                selection = (selection + 1) % levelFiles.size();
            } else if (ch == 13) { // Enter
                choosing = false;
            }
        }
    }

    system("cls"); // Clear selection screen before starting
    return levelManager.getLevelPath(levelFiles[selection]);
}
