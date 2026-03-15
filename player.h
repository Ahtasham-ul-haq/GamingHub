#pragma once

class Player {
public:
    char name[50];
    int score;
    int wins;

    Player();
    Player(const char* playerName);
    void addScore(int points);
    void addWin();
    void reset();
};