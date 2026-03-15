#include "BrickBreakerGame.h"
#include <cmath>

const float BrickBreakerGame::PADDLE_HEIGHT = 14.0f;
const float BrickBreakerGame::BALL_RADIUS = 10.0f;
const float BrickBreakerGame::PADDLE_SPEED = 500.0f;
const float BrickBreakerGame::BRICK_W = 88.0f;
const float BrickBreakerGame::BRICK_H = 28.0f;
const float BrickBreakerGame::BRICK_OFFSET_X = 52.0f;
const float BrickBreakerGame::BRICK_OFFSET_Y = 80.0f;

BrickBreakerGame::BrickBreakerGame(sf::RenderWindow* win, sf::Font& f, Player* p1, Player* p2)
    : Game(win), font(f), gameOver(false), currentPlayer(0), round(1)
{
    players[0] = p1;
    players[1] = p2;
    init();
}

BrickBreakerGame::~BrickBreakerGame() {}

void BrickBreakerGame::init() {
    // Paddle
    paddleWidth = 120.0f;
    paddleX = 1024 / 2.0f - paddleWidth / 2.0f;
    paddleY = 720.0f;

    // Ball
    ballX = 1024 / 2.0f;
    ballY = paddleY - BALL_RADIUS - 2;
    ballDirX = 0.6f;
    ballDirY = -1.0f;
    ballSpeed = 380.0f;
    ballLaunched = false;

    lives = 3;
    paused = false;
    gameOver = false;

    initBricks();
    clock.restart();
}

void BrickBreakerGame::initBricks() {
    sf::Color rowColors[6] = {
        sf::Color(220, 60,  60),
        sf::Color(220, 140, 40),
        sf::Color(220, 220, 40),
        sf::Color(60,  200, 60),
        sf::Color(60,  160, 220),
        sf::Color(160, 80,  220)
    };

    for (int r = 0; r < BRICK_ROWS; r++) {
        for (int c = 0; c < BRICK_COLS; c++) {
            bricks[r][c].x = BRICK_OFFSET_X + c * (BRICK_W + 8);
            bricks[r][c].y = BRICK_OFFSET_Y + r * (BRICK_H + 6);
            bricks[r][c].active = true;
            bricks[r][c].hits = (r < 2) ? 2 : 1;  // top 2 rows need 2 hits
            bricks[r][c].color = rowColors[r];
        }
    }
}

void BrickBreakerGame::launchBall() {
    ballLaunched = true;
}

void BrickBreakerGame::handleInput(sf::Event& event) {
    if (event.type == sf::Event::KeyPressed) {
        if (event.key.code == sf::Keyboard::Escape)
            gameOver = true;
        if (event.key.code == sf::Keyboard::Space && !ballLaunched)
            launchBall();
        if (event.key.code == sf::Keyboard::P)
            paused = !paused;
        if (event.key.code == sf::Keyboard::Return && gameOver && round == 1) {
            round = 2;
            currentPlayer = 1;
            init();
            round = 2;
            currentPlayer = 1;
        }
    }
}

void BrickBreakerGame::update() {
    deltaTime = clock.restart().asSeconds();
    if (deltaTime > 0.05f) deltaTime = 0.05f;

    if (gameOver || paused) return;

    movePaddle();

    if (!ballLaunched) {
        ballX = paddleX + paddleWidth / 2.0f;
        ballY = paddleY - BALL_RADIUS - 2;
        return;
    }

    updateBall();

    if (allBricksCleared()) {
        players[currentPlayer]->addScore(50);
        gameOver = true;
    }
}

void BrickBreakerGame::movePaddle() {
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left)) {
        paddleX -= PADDLE_SPEED * deltaTime;
        if (paddleX < 0) paddleX = 0;
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right)) {
        paddleX += PADDLE_SPEED * deltaTime;
        if (paddleX + paddleWidth > 1024) paddleX = 1024 - paddleWidth;
    }
}

void BrickBreakerGame::updateBall() {
    float moveX = ballDirX * ballSpeed * deltaTime;
    float moveY = ballDirY * ballSpeed * deltaTime;

    ballX += moveX;
    ballY += moveY;

    // Wall collisions
    if (ballX - BALL_RADIUS < 0) {
        ballX = BALL_RADIUS;
        ballDirX = -ballDirX;
    }
    if (ballX + BALL_RADIUS > 1024) {
        ballX = 1024 - BALL_RADIUS;
        ballDirX = -ballDirX;
    }
    if (ballY - BALL_RADIUS < 0) {
        ballY = BALL_RADIUS;
        ballDirY = -ballDirY;
    }

    // Ball fell below screen
    if (ballY > 780) {
        lives--;
        players[currentPlayer]->addScore(-5);
        if (lives <= 0) {
            gameOver = true;
        }
        else {
            // Reset ball
            ballLaunched = false;
            ballX = paddleX + paddleWidth / 2.0f;
            ballY = paddleY - BALL_RADIUS - 2;
            ballDirX = 0.6f;
            ballDirY = -1.0f;
        }
        return;
    }

    // Paddle collision
    if (ballY + BALL_RADIUS >= paddleY &&
        ballY + BALL_RADIUS <= paddleY + PADDLE_HEIGHT + 5 &&
        ballX >= paddleX - BALL_RADIUS &&
        ballX <= paddleX + paddleWidth + BALL_RADIUS &&
        ballDirY > 0)
    {
        ballDirY = -ballDirY;

        // Angle based on hit position
        float hitPos = (ballX - paddleX) / paddleWidth;
        ballDirX = (hitPos - 0.5f) * 2.2f;

        // Normalize
        float len = sqrt(ballDirX * ballDirX + ballDirY * ballDirY);
        ballDirX /= len;
        ballDirY /= len;

        ballY = paddleY - BALL_RADIUS - 1;
    }

    checkBrickCollision();
}

void BrickBreakerGame::checkBrickCollision() {
    for (int r = 0; r < BRICK_ROWS; r++) {
        for (int c = 0; c < BRICK_COLS; c++) {
            if (!bricks[r][c].active) continue;

            float bx = bricks[r][c].x;
            float by = bricks[r][c].y;

            // AABB vs circle
            float closestX = ballX < bx ? bx : (ballX > bx + BRICK_W ? bx + BRICK_W : ballX);
            float closestY = ballY < by ? by : (ballY > by + BRICK_H ? by + BRICK_H : ballY);

            float distX = ballX - closestX;
            float distY = ballY - closestY;
            float dist = sqrt(distX * distX + distY * distY);

            if (dist < BALL_RADIUS) {
                bricks[r][c].hits--;
                if (bricks[r][c].hits <= 0) {
                    bricks[r][c].active = false;
                    players[currentPlayer]->addScore(10);
                }

                // Bounce direction
                float overlapX = (BRICK_W / 2 + BALL_RADIUS) -
                    abs(ballX - (bx + BRICK_W / 2));
                float overlapY = (BRICK_H / 2 + BALL_RADIUS) -
                    abs(ballY - (by + BRICK_H / 2));

                if (overlapX < overlapY)
                    ballDirX = -ballDirX;
                else
                    ballDirY = -ballDirY;

                return;
            }
        }
    }
}

bool BrickBreakerGame::allBricksCleared() {
    for (int r = 0; r < BRICK_ROWS; r++)
        for (int c = 0; c < BRICK_COLS; c++)
            if (bricks[r][c].active) return false;
    return true;
}

void BrickBreakerGame::draw() {
    drawBricks();
    drawPaddle();
    drawBall();
    drawUI();
}

void BrickBreakerGame::drawBricks() {
    for (int r = 0; r < BRICK_ROWS; r++) {
        for (int c = 0; c < BRICK_COLS; c++) {
            if (!bricks[r][c].active) continue;

            sf::RectangleShape brick(sf::Vector2f(BRICK_W - 4, BRICK_H - 4));
            brick.setPosition(bricks[r][c].x + 2, bricks[r][c].y + 2);

            sf::Color col = bricks[r][c].color;
            if (bricks[r][c].hits == 2)
                brick.setFillColor(col);
            else
                brick.setFillColor(sf::Color(col.r / 2, col.g / 2, col.b / 2));

            brick.setOutlineColor(sf::Color(255, 255, 255, 60));
            brick.setOutlineThickness(1);
            window->draw(brick);
        }
    }
}

void BrickBreakerGame::drawPaddle() {
    sf::RectangleShape paddle(sf::Vector2f(paddleWidth, PADDLE_HEIGHT));
    paddle.setPosition(paddleX, paddleY);
    paddle.setFillColor(sf::Color(100, 200, 255));
    paddle.setOutlineColor(sf::Color(200, 240, 255));
    paddle.setOutlineThickness(2);
    window->draw(paddle);
}

void BrickBreakerGame::drawBall() {
    sf::CircleShape ball(BALL_RADIUS);
    ball.setOrigin(BALL_RADIUS, BALL_RADIUS);
    ball.setPosition(ballX, ballY);
    ball.setFillColor(sf::Color::White);
    ball.setOutlineColor(sf::Color(200, 200, 255));
    ball.setOutlineThickness(2);
    window->draw(ball);
}

void BrickBreakerGame::drawUI() {
    // Title
    sf::Text title;
    title.setFont(font);
    title.setString("BRICK BREAKER");
    title.setCharacterSize(28);
    title.setFillColor(sf::Color(100, 200, 255));
    title.setPosition(30, 20);
    window->draw(title);

    // Lives
    sf::Text livesText;
    livesText.setFont(font);
    livesText.setCharacterSize(22);
    livesText.setFillColor(sf::Color::White);
    livesText.setString("Lives: ");
    livesText.setPosition(750, 20);
    window->draw(livesText);

    for (int i = 0; i < lives; i++) {
        sf::CircleShape heart(8);
        heart.setFillColor(sf::Color(220, 60, 60));
        heart.setPosition(830 + i * 24, 22);
        window->draw(heart);
    }

    // Score
    sf::Text scoreText;
    scoreText.setFont(font);
    scoreText.setCharacterSize(22);
    scoreText.setFillColor(sf::Color::White);

    // Manual int to string
    int s = players[currentPlayer]->score;
    char scoreStr[30];
    scoreStr[0] = 'S'; scoreStr[1] = 'c'; scoreStr[2] = 'o';
    scoreStr[3] = 'r'; scoreStr[4] = 'e'; scoreStr[5] = ':'; scoreStr[6] = ' ';
    int idx = 7;
    if (s <= 0) { scoreStr[idx++] = '0'; }
    else {
        char tmp[10]; int ti = 0;
        int temp = s;
        while (temp > 0) { tmp[ti++] = '0' + (temp % 10); temp /= 10; }
        for (int k = ti - 1; k >= 0; k--) scoreStr[idx++] = tmp[k];
    }
    scoreStr[idx] = '\0';
    scoreText.setString(scoreStr);
    scoreText.setPosition(750, 48);
    window->draw(scoreText);

    // Player name
    sf::Text playerText;
    playerText.setFont(font);
    playerText.setCharacterSize(20);
    playerText.setFillColor(sf::Color(180, 180, 180));
    playerText.setString(players[currentPlayer]->name);
    playerText.setPosition(750, 76);
    window->draw(playerText);

    // Round
    sf::Text roundText;
    roundText.setFont(font);
    roundText.setCharacterSize(18);
    roundText.setFillColor(sf::Color(150, 150, 150));
    roundText.setString(round == 1 ? "Round 1 of 2" : "Round 2 of 2");
    roundText.setPosition(750, 104);
    window->draw(roundText);

    // Hints
    sf::Text hint;
    hint.setFont(font);
    hint.setCharacterSize(18);
    hint.setFillColor(sf::Color(120, 120, 120));
    hint.setString("SPACE: Launch  P: Pause  ESC: Quit");
    hint.setPosition(30, 740);
    window->draw(hint);

    if (!ballLaunched && !gameOver) {
        sf::Text launch;
        launch.setFont(font);
        launch.setString("Press SPACE to launch!");
        launch.setCharacterSize(26);
        launch.setFillColor(sf::Color(255, 220, 50));
        launch.setPosition(512 - launch.getLocalBounds().width / 2, 500);
        window->draw(launch);
    }

    if (paused) {
        sf::RectangleShape overlay(sf::Vector2f(1024, 768));
        overlay.setFillColor(sf::Color(0, 0, 0, 150));
        window->draw(overlay);

        sf::Text pauseText;
        pauseText.setFont(font);
        pauseText.setString("PAUSED");
        pauseText.setCharacterSize(52);
        pauseText.setFillColor(sf::Color(255, 200, 50));
        pauseText.setPosition(512 - pauseText.getLocalBounds().width / 2, 340);
        window->draw(pauseText);
    }

    if (gameOver) {
        sf::RectangleShape overlay(sf::Vector2f(1024, 768));
        overlay.setFillColor(sf::Color(0, 0, 0, 170));
        window->draw(overlay);

        sf::Text goText;
        goText.setFont(font);
        goText.setCharacterSize(48);

        if (allBricksCleared())
            goText.setString("You cleared it!");
        else
            goText.setString("Game Over!");

        goText.setFillColor(sf::Color(100, 220, 100));
        goText.setPosition(512 - goText.getLocalBounds().width / 2, 280);
        window->draw(goText);

        sf::Text nextText;
        nextText.setFont(font);
        nextText.setCharacterSize(24);
        nextText.setFillColor(sf::Color::White);

        if (round == 1)
            nextText.setString("Press ENTER for Player 2's turn");
        else
            nextText.setString("Press ESC to return to menu");

        nextText.setPosition(512 - nextText.getLocalBounds().width / 2, 360);
        window->draw(nextText);
    }
}

void BrickBreakerGame::reset() { init(); }

bool BrickBreakerGame::isGameOver() {
    return (gameOver && round == 2 &&
        sf::Keyboard::isKeyPressed(sf::Keyboard::Escape));
}

GameResult BrickBreakerGame::getResult() {
    GameResult result;
    result.gameName[0] = 'B'; result.gameName[1] = 'r'; result.gameName[2] = 'i';
    result.gameName[3] = 'c'; result.gameName[4] = 'k'; result.gameName[5] = 's';
    result.gameName[6] = '\0';

    Player* winner = players[0];
    if (players[1]->score > players[0]->score)
        winner = players[1];

    int i = 0;
    while (winner->name[i] && i < 49) { result.winner[i] = winner->name[i]; i++; }
    result.winner[i] = '\0';
    result.score = winner->score;
    return result;
}