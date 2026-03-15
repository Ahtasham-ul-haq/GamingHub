#pragma once
#include <SFML/Graphics.hpp>
#include "Game.h"
#include "Player.h"

struct SnakeSegment {
    int x, y;
};

class SnakeGame : public Game {
private:
    static const int COLS = 20;
    static const int ROWS = 20;
    static const int CELL = 36;
    static const int OFFSET_X = 62;
    static const int OFFSET_Y = 84;

    sf::Font& font;

    // Snake data
    SnakeSegment body[400];
    int length;
    int dirX, dirY;
    int nextDirX, nextDirY;

    // Food
    int foodX, foodY;

    // Game state
    bool gameOver;
    bool paused;
    float moveTimer;
    float moveInterval;
    int currentPlayer; // 0 or 1
    int round;         // which player's turn

    Player* players[2];

    sf::RectangleShape cellShape;
    sf::RectangleShape boardBG;
    sf::Text scoreText;
    sf::Text gameOverText;
    sf::Text infoText;

    void spawnFood();
    void moveSnake();
    bool checkCollision();
    void drawBoard();
    void drawSnake();
    void drawFood();
    void drawUI();

public:
    SnakeGame(sf::RenderWindow* win, sf::Font& f, Player* p1, Player* p2);
    ~SnakeGame();

    void init() override;
    void handleInput(sf::Event& event) override;
    void update() override;
    void draw() override;
    void reset() override;
    GameResult getResult() override;
    bool isGameOver() override;
};