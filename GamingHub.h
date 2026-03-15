#pragma once
#include <SFML/Graphics.hpp>
#include "Game.h"
#include "Player.h"
#include "LeaderboardManager.h"

enum class HubState {
    MainMenu,
    Playing,
    Leaderboard,
    EnterNames,
};

class GamingHub {
private:
    sf::RenderWindow window;
    sf::Font font;
    HubState state;


    // Animation
    struct Particle {
        float x, y;
        float speedX, speedY;
        float radius;
        float alpha;
    };

    static const int PARTICLE_COUNT = 60;
    Particle particles[60];
    sf::Clock animClock;
    float titlePulse;

    void initParticles();
    void updateParticles(float dt);
    void drawParticles();
    void drawAnimatedTitle();

    // Menu
    int selectedOption;
    sf::Text titleText;
    sf::Text menuItems[5];
    sf::Text leaderboardTitle;

    // Players
    Player players[2];
    char inputBuffer[2][50];
    int currentInput;
    int activeGame; // 0=Snake, 1=TicTacToe, 2=Chess

    LeaderboardManager leaderboard;

    // Games
    Game* currentGame;

    // Private methods
    void handleMainMenu(sf::Event& event);
    void handleEnterNames(sf::Event& event);
    void drawMainMenu();
    void drawEnterNames();
    void drawLeaderboard();
    void launchGame(int gameIndex);
    void returnToMenu();

public:
    GamingHub();
    ~GamingHub();
    void run();
};