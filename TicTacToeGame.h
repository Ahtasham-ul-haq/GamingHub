#pragma once
#include <SFML/Graphics.hpp>
#include "Game.h"
#include "Player.h"

enum class TTTState {
    Playing,
    Won,
    Draw
};

class TicTacToeGame : public Game {
private:
    sf::Font& font;
    Player* players[2];

    int board[3][3];    // 0=empty, 1=X, 2=O
    int currentPlayer;  // 0 or 1
    TTTState gameState;
    int winner;         // 1=X, 2=O, 0=none

    // Winning line for animation
    int winLine[3][2];  // stores winning cell coords
    bool hasWinLine;

    // Board dimensions
    static const int BOARD_SIZE = 480;
    static const int CELL_SIZE = 160;
    static const int OFFSET_X = 272;
    static const int OFFSET_Y = 144;

    sf::Text statusText;
    sf::Text playerText;
    sf::Text hintText;

    void drawBoard();
    void drawPieces();
    void drawWinLine();
    void drawUI();
    bool checkWin(int player);
    bool checkDraw();
    void getCellFromMouse(int mouseX, int mouseY, int& col, int& row);

public:
    TicTacToeGame(sf::RenderWindow* win, sf::Font& f, Player* p1, Player* p2);
    ~TicTacToeGame();

    void init() override;
    void handleInput(sf::Event& event) override;
    void update() override;
    void draw() override;
    void reset() override;
    GameResult getResult() override;
    bool isGameOver() override;
};