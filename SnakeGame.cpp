#include "SnakeGame.h"
#include <cstdlib>
#include <ctime>

SnakeGame::SnakeGame(sf::RenderWindow* win, sf::Font& f, Player* p1, Player* p2)
    : Game(win), font(f), gameOver(false), paused(false),
    moveTimer(0), moveInterval(0.15f), currentPlayer(0), round(1)
{
    players[0] = p1;
    players[1] = p2;
    srand((unsigned)time(0));

    boardBG.setSize(sf::Vector2f(COLS * CELL, ROWS * CELL));
    boardBG.setPosition(OFFSET_X, OFFSET_Y);
    boardBG.setFillColor(sf::Color(20, 20, 35));
    boardBG.setOutlineColor(sf::Color(80, 80, 120));
    boardBG.setOutlineThickness(2);

    cellShape.setSize(sf::Vector2f(CELL - 2, CELL - 2));

    scoreText.setFont(font);
    scoreText.setCharacterSize(22);
    scoreText.setFillColor(sf::Color::White);

    gameOverText.setFont(font);
    gameOverText.setCharacterSize(42);
    gameOverText.setFillColor(sf::Color(255, 80, 80));

    infoText.setFont(font);
    infoText.setCharacterSize(20);
    infoText.setFillColor(sf::Color(180, 180, 180));

    init();
}

SnakeGame::~SnakeGame() {}

void SnakeGame::init() {
    length = 3;
    dirX = 1; dirY = 0;
    nextDirX = 1; nextDirY = 0;
    gameOver = false;
    paused = false;
    moveTimer = 0;

    // Start in center
    body[0] = { COLS / 2,     ROWS / 2 };
    body[1] = { COLS / 2 - 1, ROWS / 2 };
    body[2] = { COLS / 2 - 2, ROWS / 2 };

    spawnFood();
}

void SnakeGame::spawnFood() {
    bool onSnake = true;
    while (onSnake) {
        foodX = rand() % (COLS - 2) + 1;  // keep away from edges
        foodY = rand() % (ROWS - 2) + 1;
        onSnake = false;
        for (int i = 0; i < length; i++) {
            if (body[i].x == foodX && body[i].y == foodY) {
                onSnake = true;
                break;
            }
        }
    }
}

void SnakeGame::handleInput(sf::Event& event) {
    if (event.type == sf::Event::KeyPressed) {

        // ESC only exits after both rounds are done
        if (event.key.code == sf::Keyboard::Escape && gameOver && round == 2) {
            return; // isGameOver() will handle it
        }

        if (!gameOver) {
            if (event.key.code == sf::Keyboard::Up && dirY != 1) { nextDirX = 0;  nextDirY = -1; }
            if (event.key.code == sf::Keyboard::Down && dirY != -1) { nextDirX = 0;  nextDirY = 1; }
            if (event.key.code == sf::Keyboard::Left && dirX != 1) { nextDirX = -1; nextDirY = 0; }
            if (event.key.code == sf::Keyboard::Right && dirX != -1) { nextDirX = 1;  nextDirY = 0; }
            if (event.key.code == sf::Keyboard::P)
                paused = !paused;
        }

        if (gameOver && event.key.code == sf::Keyboard::Return) {
            if (round == 1) {
                round = 2;
                currentPlayer = 1;
                init();
                // restore round and player since init() resets them
                round = 2;
                currentPlayer = 1;
            }
        }
    }
}

void SnakeGame::update() {
    if (gameOver || paused) return;

    sf::Time elapsed = sf::seconds(1.0f / 60.0f);
    moveTimer += elapsed.asSeconds();

    if (moveTimer >= moveInterval) {
        moveTimer = 0;
        dirX = nextDirX;
        dirY = nextDirY;
        moveSnake();
    }
}

void SnakeGame::moveSnake() {
    int newX = body[0].x + dirX;
    int newY = body[0].y + dirY;

    // Wall collision
    if (newX < 0 || newX >= COLS || newY < 0 || newY >= ROWS) {
        gameOver = true;
        players[currentPlayer]->score = length - 3;
        return;
    }

    // Self collision
    for (int i = 1; i < length; i++) {
        if (body[i].x == newX && body[i].y == newY) {
            gameOver = true;
            players[currentPlayer]->score = length - 3;
            return;
        }
    }

    // Check food
    bool ate = (newX == foodX && newY == foodY);

    if (!ate) {
        for (int i = length - 1; i > 0; i--)
            body[i] = body[i - 1];
    }
    else {
        if (length < 400) {
            for (int i = length; i > 0; i--)
                body[i] = body[i - 1];
            length++;
        }
        spawnFood();
    }
    body[0] = { newX, newY };
}

bool SnakeGame::checkCollision() { return gameOver; }

void SnakeGame::draw() {
    drawBoard();
    drawFood();
    drawSnake();
    drawUI();
}

void SnakeGame::drawBoard() {
    window->draw(boardBG);

    // Grid lines
    sf::RectangleShape line;
    line.setFillColor(sf::Color(35, 35, 55));
    for (int i = 1; i < COLS; i++) {
        line.setSize(sf::Vector2f(1, ROWS * CELL));
        line.setPosition(OFFSET_X + i * CELL, OFFSET_Y);
        window->draw(line);
    }
    for (int i = 1; i < ROWS; i++) {
        line.setSize(sf::Vector2f(COLS * CELL, 1));
        line.setPosition(OFFSET_X, OFFSET_Y + i * CELL);
        window->draw(line);
    }
}

void SnakeGame::drawSnake() {
    for (int i = 0; i < length; i++) {
        cellShape.setPosition(
            OFFSET_X + body[i].x * CELL + 1,
            OFFSET_Y + body[i].y * CELL + 1
        );
        if (i == 0)
            cellShape.setFillColor(sf::Color(80, 220, 80));   // head
        else
            cellShape.setFillColor(sf::Color(40, 160, 40));   // body
        window->draw(cellShape);
    }
}

void SnakeGame::drawFood() {
    float fx = (float)(OFFSET_X + foodX * CELL + CELL / 2);
    float fy = (float)(OFFSET_Y + foodY * CELL + CELL / 2);
    float radius = (float)(CELL / 2 - 2);

    sf::CircleShape food(radius);
    food.setOrigin(radius, radius);
    food.setPosition(fx, fy);
    food.setFillColor(sf::Color(255, 50, 50));
    food.setOutlineColor(sf::Color(255, 200, 200));
    food.setOutlineThickness(2);
    window->draw(food);
}

void SnakeGame::drawUI() {

    // Title
    sf::Text title;
    title.setFont(font);
    title.setString("SNAKE");
    title.setCharacterSize(32);
    title.setFillColor(sf::Color(100, 220, 100));
    title.setPosition(30, 20);
    window->draw(title);

    // Current player
    char info[100];
    int idx = 0;
    const char* pname = players[currentPlayer]->name;
    const char* prefix = "Player: ";
    while (prefix[idx]) { info[idx] = prefix[idx]; idx++; }
    int j = 0;
    while (pname[j]) { info[idx++] = pname[j++]; }
    info[idx] = '\0';

    scoreText.setString(info);
    scoreText.setPosition(800, 20);
    window->draw(scoreText);

    // Score
    char scoreStr[50];
    int s = length - 3;
    scoreStr[0] = 'S'; scoreStr[1] = 'c'; scoreStr[2] = 'o';
    scoreStr[3] = 'r'; scoreStr[4] = 'e'; scoreStr[5] = ':';
    scoreStr[6] = ' ';
    // convert int to chars manually
    if (s == 0) { scoreStr[7] = '0'; scoreStr[8] = '\0'; }
    else {
        char tmp[20]; int ti = 0;
        int temp = s;
        while (temp > 0) { tmp[ti++] = '0' + (temp % 10); temp /= 10; }
        int si = 7;
        for (int k = ti - 1; k >= 0; k--) scoreStr[si++] = tmp[k];
        scoreStr[si] = '\0';
    }
    scoreText.setString(scoreStr);
    scoreText.setPosition(800, 55);
    window->draw(scoreText);

    // Round info
    infoText.setString(round == 1 ? "Round 1 of 2" : "Round 2 of 2");
    infoText.setPosition(800, 100);
    window->draw(infoText);

    infoText.setString("P: Pause  ESC: Quit");
    infoText.setPosition(800, 680);
    window->draw(infoText);

    // Game over screen
    if (gameOver) {
        sf::RectangleShape overlay(sf::Vector2f(1024, 768));
        overlay.setFillColor(sf::Color(0, 0, 0, 160));
        window->draw(overlay);

        if (round == 1) {
            gameOverText.setString("Game Over!");
            gameOverText.setPosition(512 - gameOverText.getLocalBounds().width / 2, 300);
            window->draw(gameOverText);

            infoText.setString("Press ENTER for Player 2's turn");
            infoText.setFillColor(sf::Color::White);
            infoText.setPosition(512 - infoText.getLocalBounds().width / 2, 370);
            window->draw(infoText);
        }
        else {
            gameOverText.setString("Both turns done!");
            gameOverText.setPosition(512 - gameOverText.getLocalBounds().width / 2, 280);
            window->draw(gameOverText);

            infoText.setString("Press ESC to return to menu");
            infoText.setFillColor(sf::Color::White);
            infoText.setPosition(512 - infoText.getLocalBounds().width / 2, 370);
            window->draw(infoText);
        }
    }

    if (paused) {
        sf::Text pauseText;
        pauseText.setFont(font);
        pauseText.setString("PAUSED");
        pauseText.setCharacterSize(52);
        pauseText.setFillColor(sf::Color(255, 200, 50));
        pauseText.setPosition(512 - pauseText.getLocalBounds().width / 2, 330);
        window->draw(pauseText);
    }
}

void SnakeGame::reset() { init(); }

bool SnakeGame::isGameOver() {
    // Only signal hub to return when BOTH players done AND player pressed ESC
    return (gameOver && round == 2 &&
        sf::Keyboard::isKeyPressed(sf::Keyboard::Escape));
}


GameResult SnakeGame::getResult() {
    GameResult result;
    result.score = 0;

    // Find winner
    Player* winner = players[0];
    if (players[1]->score > players[0]->score)
        winner = players[1];

    int i = 0;
    while (winner->name[i] && i < 49) {
        result.winner[i] = winner->name[i];
        i++;
    }
    result.winner[i] = '\0';

    result.gameName[0] = 'S'; result.gameName[1] = 'n';
    result.gameName[2] = 'a'; result.gameName[3] = 'k';
    result.gameName[4] = 'e'; result.gameName[5] = '\0';

    result.score = winner->score;
    return result;
}