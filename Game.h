#pragma once
#include <SFML/Graphics.hpp>

struct GameResult {
    char winner[50];
    char gameName[50];
    int score;
};

class Game {
protected:
    sf::RenderWindow* window;

public:
    Game(sf::RenderWindow* win) : window(win) {}
    virtual ~Game() {}

    virtual void init() = 0;
    virtual void handleInput(sf::Event& event) = 0;
    virtual void update() = 0;
    virtual void draw() = 0;
    virtual void reset() = 0;
    virtual GameResult getResult() = 0;
    virtual bool isGameOver() = 0;
};