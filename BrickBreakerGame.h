#pragma once
#include <SFML/Graphics.hpp>
#include "Game.h"
#include "Player.h"

struct Brick {
    float x, y;
    bool active;
    int hits;       // some bricks need 2 hits
    sf::Color color;
};

class BrickBreakerGame : public Game {
private:
    sf::Font& font;
    Player* players[2];

    // Ball
    float ballX, ballY;
    float ballDirX, ballDirY;
    float ballSpeed;

    // Paddle
    float paddleX, paddleY;
    float paddleWidth;
    static const float PADDLE_HEIGHT;
    static const float BALL_RADIUS;
    static const float PADDLE_SPEED;

    // Bricks
    static const int BRICK_ROWS = 6;
    static const int BRICK_COLS = 10;
    static const float BRICK_W;
    static const float BRICK_H;
    static const float BRICK_OFFSET_X;
    static const float BRICK_OFFSET_Y;
    Brick bricks[BRICK_ROWS][BRICK_COLS];

    // Game state
    int currentPlayer;
    int round;
    bool gameOver;
    bool ballLaunched;
    int lives;
    bool paused;

    sf::Clock clock;
    float deltaTime;

    void initBricks();
    void launchBall();
    void movePaddle();
    void updateBall();
    void checkBrickCollision();
    bool allBricksCleared();

    void drawPaddle();
    void drawBall();
    void drawBricks();
    void drawUI();

public:
    BrickBreakerGame(sf::RenderWindow* win, sf::Font& f, Player* p1, Player* p2);
    ~BrickBreakerGame();

    void init() override;
    void handleInput(sf::Event& event) override;
    void update() override;
    void draw() override;
    void reset() override;
    GameResult getResult() override;
    bool isGameOver() override;
};