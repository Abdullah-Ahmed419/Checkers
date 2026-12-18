#ifndef GUI_H
#define GUI_H

#include <SFML/Graphics.hpp>
#include "Game.h"

class GUI
{
private:
    sf::RenderWindow window;
    sf::Font font;
    Game &game;

    // Layout constants matching the reference image (1100 x 650)
    const int TILE_SIZE = 60;
    const int BOARD_X = 310;
    const int BOARD_Y = 95;

    // Selection state
    bool isSelected = false;
    Position selectedPosition = {0, 0};

    // UI state
    bool showRules = false;
    sf::Clock timerClock;
    float redTime = 600.0f;   // 10:00
    float blackTime = 600.0f; // 10:00
    bool timeOut = false;
    string timeWinner = "None";

    // Helper methods
    int countPieces(const string &color);
    string formatTime(float seconds);

    // Drawing methods
    void drawBackground();
    void drawTurnBanner();
    void drawBoard();
    void drawSelectionAndMoves();
    void drawPieces();
    void drawButtons();
    void drawPlayerPanels();
    void drawRulesPopup();

    // Event handling
    void handleMouseClick(sf::Vector2i mousePos);
    void handleButtonClick(int index);

public:
    GUI(Game &gameRef);
    void run();
};

#endif