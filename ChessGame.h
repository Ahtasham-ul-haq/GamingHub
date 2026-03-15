#pragma once
#include <SFML/Graphics.hpp>
#include "Game.h"
#include "Player.h"

class ChessGame : public Game {
private:
    sf::Font& font;
    Player* players[2];
    bool gameOver;

    // Asset paths
    static const char* imagePaths[12];
    static const char* soundPaths[4];

public:
    ChessGame(sf::RenderWindow* win, sf::Font& f, Player* p1, Player* p2);
    ~ChessGame();

    void init() override;
    void handleInput(sf::Event& event) override;
    void update() override;
    void draw() override;
    void reset() override;
    GameResult getResult() override;
    bool isGameOver() override;
};