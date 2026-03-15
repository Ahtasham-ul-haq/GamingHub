#include "GamingHub.h"
#include "SnakeGame.h"
#include "ChessGame.h"
#include "BrickBreakerGame.h"
#include "TicTacToeGame.h"
#include "LeaderboardManager.h"
#include <SFML/Graphics.hpp>

GamingHub::GamingHub()
    : window(sf::VideoMode(1024, 768), "Gaming Hub"),
    state(HubState::MainMenu),
    selectedOption(0),
    currentInput(0),
    activeGame(-1),
    currentGame(nullptr)
{
    window.setFramerateLimit(60);
    font.loadFromFile("Roboto-VariableFont_wdth,wght.ttf");

    // Title
    titleText.setFont(font);
    titleText.setString("GAMING HUB");
    titleText.setCharacterSize(64);
    titleText.setFillColor(sf::Color(100, 200, 255));
    titleText.setPosition(512 - titleText.getLocalBounds().width / 2, 80);

    // Menu items
    const char* labels[5] = {
        "1. Snake",
        "2. Tic Tac Toe",
        "3. Brick Breaker",
        "4. Leaderboard",
        "5. Exit"
    };
    for (int i = 0; i < 5; i++) {
        menuItems[i].setFont(font);
        menuItems[i].setString(labels[i]);
        menuItems[i].setCharacterSize(36);
        menuItems[i].setFillColor(sf::Color::White);
        menuItems[i].setPosition(512 - 120, 280 + i * 70);
    }

    // Input buffers
    for (int i = 0; i < 50; i++) {
        inputBuffer[0][i] = '\0';
        inputBuffer[1][i] = '\0';
    }
    titlePulse = 0;
    initParticles();
}

GamingHub::~GamingHub() {
    if (currentGame != nullptr) {
        delete currentGame;
        currentGame = nullptr;
    }
}



void GamingHub::run() {
    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();

            if (state == HubState::MainMenu)
                handleMainMenu(event);
            else if (state == HubState::EnterNames)
                handleEnterNames(event);
            else if (state == HubState::Leaderboard) {
                if (event.type == sf::Event::KeyPressed)
                    if (event.key.code == sf::Keyboard::Escape)
                        state = HubState::MainMenu;
            }
            else if (state == HubState::Playing && currentGame != nullptr) {
                currentGame->handleInput(event);
            }
        }

        window.clear(sf::Color(15, 15, 25));

        if (state == HubState::MainMenu)
            drawMainMenu();
        else if (state == HubState::EnterNames)
            drawEnterNames();
        else if (state == HubState::Leaderboard)
            drawLeaderboard();
        else if (state == HubState::Playing && currentGame != nullptr) {
            currentGame->update();
            if (currentGame->isGameOver()) {
                GameResult result = currentGame->getResult();
                leaderboard.addRecord(result.winner, result.gameName, result.score);
                delete currentGame;
                currentGame = nullptr;
                players[0].score = 0;
                players[1].score = 0;
                players[0].wins = 0;
                players[1].wins = 0;
                state = HubState::MainMenu;
            }
            else {
                currentGame->draw();
            }
        }

        window.display();
    }
}

void GamingHub::handleMainMenu(sf::Event& event) {
    if (event.type == sf::Event::KeyPressed) {
        if (event.key.code == sf::Keyboard::Up)
            selectedOption = (selectedOption - 1 + 5) % 5;
        else if (event.key.code == sf::Keyboard::Down)
            selectedOption = (selectedOption + 1) % 5;
        else if (event.key.code == sf::Keyboard::Return) {
            if (selectedOption == 0 || selectedOption == 1 || selectedOption == 2) {
                activeGame = selectedOption;
                // clear input buffers
                for (int i = 0; i < 50; i++) {
                    inputBuffer[0][i] = '\0';
                    inputBuffer[1][i] = '\0';
                }
                currentInput = 0;
                state = HubState::EnterNames;
            }
            else if (selectedOption == 3)
                state = HubState::Leaderboard;
            else if (selectedOption == 4)
                window.close();
        }
    }
}

void GamingHub::handleEnterNames(sf::Event& event) {
    if (event.type == sf::Event::KeyPressed) {
        if (event.key.code == sf::Keyboard::Escape) {
            state = HubState::MainMenu;
            return;
        }
        if (event.key.code == sf::Keyboard::Return) {
            if (currentInput == 0 && inputBuffer[0][0] != '\0')
                currentInput = 1;
            else if (currentInput == 1 && inputBuffer[1][0] != '\0') {
                players[0] = Player(inputBuffer[0]);
                players[1] = Player(inputBuffer[1]);
                launchGame(activeGame);
            }
        }
        if (event.key.code == sf::Keyboard::BackSpace) {
            int len = 0;
            while (inputBuffer[currentInput][len] != '\0') len++;
            if (len > 0) inputBuffer[currentInput][len - 1] = '\0';
        }
    }
    if (event.type == sf::Event::TextEntered) {
        char c = (char)event.text.unicode;
        if (c >= 32 && c < 127) {
            int len = 0;
            while (inputBuffer[currentInput][len] != '\0') len++;
            if (len < 49) {
                inputBuffer[currentInput][len] = c;
                inputBuffer[currentInput][len + 1] = '\0';
            }
        }
    }
}

void GamingHub::launchGame(int gameIndex) {
    if (currentGame != nullptr) {
        delete currentGame;
        currentGame = nullptr;
    }
    // We will plug in actual game classes here once built
    if (gameIndex == 0)
        currentGame = new SnakeGame(&window, font, &players[0], &players[1]);
    else if (gameIndex == 1)
        currentGame = new TicTacToeGame(&window, font, &players[0], &players[1]);
    else if (gameIndex == 2)
        currentGame = new BrickBreakerGame(&window, font, &players[0], &players[1]);

    state = HubState::Playing;
}

void GamingHub::returnToMenu() {
    if (currentGame != nullptr) {
        delete currentGame;
        currentGame = nullptr;
    }
    state = HubState::MainMenu;
}

void GamingHub::drawMainMenu() {
    float dt = animClock.restart().asSeconds();
    if (dt > 0.05f) dt = 0.05f;
    titlePulse += dt * 2.0f;

    updateParticles(dt);
    drawParticles();
    drawAnimatedTitle();

    // Animated menu items
    for (int i = 0; i < 5; i++) {
        float yPos = 280 + i * 70;

        if (i == selectedOption) {
            // Glowing selection box
            sf::RectangleShape box(sf::Vector2f(340, 52));
            box.setPosition(512 - 170, yPos - 8);

            // Pulsing glow color
            sf::Uint8 glow = (sf::Uint8)(60 + 40 * sin(titlePulse * 2.0f));
            box.setFillColor(sf::Color(30, 60, 30, 180));
            box.setOutlineColor(sf::Color(80, 200, 80, 150 + glow));
            box.setOutlineThickness(2);
            window.draw(box);

            // Arrow indicator
            sf::Text arrow;
            arrow.setFont(font);
            arrow.setString(">");
            arrow.setCharacterSize(36);
            arrow.setFillColor(sf::Color(100, 220, 100));
            arrow.setPosition(512 - 185, yPos);
            window.draw(arrow);

            menuItems[i].setFillColor(sf::Color(100, 220, 100));
        }
        else {
            menuItems[i].setFillColor(sf::Color(200, 200, 200));
        }

        menuItems[i].setPosition(512 - 120, yPos);
        window.draw(menuItems[i]);
    }

    // Controls hint at bottom
    sf::Text hint;
    hint.setFont(font);
    hint.setString("UP / DOWN to navigate   ENTER to select");
    hint.setCharacterSize(18);
    hint.setFillColor(sf::Color(80, 80, 100));
    sf::FloatRect hBounds = hint.getLocalBounds();
    hint.setOrigin(hBounds.width / 2, hBounds.height / 2);
    hint.setPosition(512, 730);
    window.draw(hint);
}

void GamingHub::drawEnterNames() {
    sf::Text title;
    title.setFont(font);
    title.setString("Enter Player Names");
    title.setCharacterSize(48);
    title.setFillColor(sf::Color(100, 200, 255));
    title.setPosition(512 - title.getLocalBounds().width / 2, 100);
    window.draw(title);

    const char* prompts[2] = { "Player 1 Name:", "Player 2 Name:" };
    for (int i = 0; i < 2; i++) {
        sf::Text prompt;
        prompt.setFont(font);
        prompt.setString(prompts[i]);
        prompt.setCharacterSize(28);
        prompt.setFillColor(i == currentInput ? sf::Color(100, 220, 100) : sf::Color(150, 150, 150));
        prompt.setPosition(200, 280 + i * 120);
        window.draw(prompt);

        // Input box
        sf::RectangleShape box(sf::Vector2f(400, 50));
        box.setPosition(200, 320 + i * 120);
        box.setFillColor(sf::Color(30, 30, 50));
        box.setOutlineColor(i == currentInput ? sf::Color(100, 220, 100) : sf::Color(80, 80, 80));
        box.setOutlineThickness(2);
        window.draw(box);

        sf::Text input;
        input.setFont(font);
        input.setString(inputBuffer[i]);
        input.setCharacterSize(28);
        input.setFillColor(sf::Color::White);
        input.setPosition(210, 328 + i * 120);
        window.draw(input);
    }

    sf::Text hint;
    hint.setFont(font);
    hint.setString("Press ENTER to confirm | ESC to go back");
    hint.setCharacterSize(20);
    hint.setFillColor(sf::Color(120, 120, 120));
    hint.setPosition(512 - hint.getLocalBounds().width / 2, 620);
    window.draw(hint);
}

void GamingHub::drawLeaderboard() {
    leaderboard.displayLeaderboard(window, font);
}

void GamingHub::initParticles() {
    srand(42);
    for (int i = 0; i < PARTICLE_COUNT; i++) {
        particles[i].x = (float)(rand() % 1024);
        particles[i].y = (float)(rand() % 768);
        particles[i].speedX = ((rand() % 100) - 50) / 100.0f * 30.0f;
        particles[i].speedY = ((rand() % 100) - 50) / 100.0f * 30.0f;
        particles[i].radius = (float)(rand() % 4 + 1);
        particles[i].alpha = (float)(rand() % 150 + 50);
    }
}

void GamingHub::updateParticles(float dt) {
    for (int i = 0; i < PARTICLE_COUNT; i++) {
        particles[i].x += particles[i].speedX * dt;
        particles[i].y += particles[i].speedY * dt;

        // Wrap around screen
        if (particles[i].x < 0)    particles[i].x = 1024;
        if (particles[i].x > 1024) particles[i].x = 0;
        if (particles[i].y < 0)    particles[i].y = 768;
        if (particles[i].y > 768)  particles[i].y = 0;
    }
}

void GamingHub::drawParticles() {
    for (int i = 0; i < PARTICLE_COUNT; i++) {
        sf::CircleShape p(particles[i].radius);
        p.setOrigin(particles[i].radius, particles[i].radius);
        p.setPosition(particles[i].x, particles[i].y);
        p.setFillColor(sf::Color(100, 160, 255, (sf::Uint8)particles[i].alpha));
        window.draw(p);
    }

    // Draw connecting lines between nearby particles
    for (int i = 0; i < PARTICLE_COUNT; i++) {
        for (int j = i + 1; j < PARTICLE_COUNT; j++) {
            float dx = particles[i].x - particles[j].x;
            float dy = particles[i].y - particles[j].y;
            float dist = sqrt(dx * dx + dy * dy);
            if (dist < 120.0f) {
                sf::Uint8 alpha = (sf::Uint8)(80 * (1.0f - dist / 120.0f));
                sf::Vertex line[2];
                line[0].position = sf::Vector2f(particles[i].x, particles[i].y);
                line[0].color = sf::Color(80, 120, 220, alpha);
                line[1].position = sf::Vector2f(particles[j].x, particles[j].y);
                line[1].color = sf::Color(80, 120, 220, alpha);
                window.draw(line, 2, sf::Lines);
            }
        }
    }
}

void GamingHub::drawAnimatedTitle() {
    // Pulsing scale effect using titlePulse
    float scale = 1.0f + 0.04f * sin(titlePulse);

    sf::Text title;
    title.setFont(font);
    title.setString("GAMING HUB");
    title.setCharacterSize(64);
    title.setFillColor(sf::Color(100, 200, 255));

    // Scale from center
    sf::FloatRect bounds = title.getLocalBounds();
    title.setOrigin(bounds.width / 2, bounds.height / 2);
    title.setPosition(512, 112);
    title.setScale(scale, scale);
    window.draw(title);

    // Subtitle with fade
    sf::Uint8 subAlpha = (sf::Uint8)(180 + 60 * sin(titlePulse * 0.7f));
    sf::Text subtitle;
    subtitle.setFont(font);
    subtitle.setString("Select a Game");
    subtitle.setCharacterSize(22);
    subtitle.setFillColor(sf::Color(150, 150, 200, subAlpha));
    sf::FloatRect sBounds = subtitle.getLocalBounds();
    subtitle.setOrigin(sBounds.width / 2, sBounds.height / 2);
    subtitle.setPosition(512, 185);
    window.draw(subtitle);
}