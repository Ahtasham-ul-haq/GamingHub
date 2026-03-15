#include "Player.h"

Player::Player() {
    name[0] = '\0';
    score = 0;
    wins = 0;
}

Player::Player(const char* playerName) {
    int i = 0;
    while (playerName[i] != '\0' && i < 49) {
        name[i] = playerName[i];
        i++;
    }
    name[i] = '\0';
    score = 0;
    wins = 0;
}

void Player::addScore(int points) { score += points; }
void Player::addWin() { wins++; }
void Player::reset() { score = 0; }