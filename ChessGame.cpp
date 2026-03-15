#include "ChessGame.h"
#include "chessWin.h"

const char* ChessGame::imagePaths[12] = {
    "./Assets/Pieces/Default/wp.png",
    "./Assets/Pieces/Default/wr.png",
    "./Assets/Pieces/Default/wn.png",
    "./Assets/Pieces/Default/wb.png",
    "./Assets/Pieces/Default/wk.png",
    "./Assets/Pieces/Default/wq.png",
    "./Assets/Pieces/Default/bp.png",
    "./Assets/Pieces/Default/br.png",
    "./Assets/Pieces/Default/bn.png",
    "./Assets/Pieces/Default/bb.png",
    "./Assets/Pieces/Default/bk.png",
    "./Assets/Pieces/Default/bq.png"
};

const char* ChessGame::soundPaths[4] = {
    "./Assets/Sounds/Default/move.wav",
    "./Assets/Sounds/Default/castle.wav",
    "./Assets/Sounds/Default/capture.wav",
    "./Assets/Sounds/Default/check.wav"
};

ChessGame::ChessGame(sf::RenderWindow* win, sf::Font& f, Player* p1, Player* p2)
    : Game(win), font(f), gameOver(false)
{
    players[0] = p1;
    players[1] = p2;
}

ChessGame::~ChessGame() {}

void ChessGame::init() {
    gameOver = false;
}

void ChessGame::handleInput(sf::Event& event) {
    if (event.type == sf::Event::KeyPressed)
        if (event.key.code == sf::Keyboard::Escape)
            gameOver = true;
}

void ChessGame::update() {
    if (gameOver) return;

    // Show a "launching" screen on hub window
    window->clear(sf::Color(15, 15, 25));

    sf::Text launching;
    launching.setFont(font);
    launching.setString("Chess is running in a separate window.\nReturn here when done.\n\nPress ESC to go back to menu.");
    launching.setCharacterSize(28);
    launching.setFillColor(sf::Color(255, 200, 80));
    launching.setPosition(150, 300);
    window->draw(launching);
    window->display();

    // Launch chess in its own window (blocking loop)
    chessWin chessWindow(800, 800, "Chess - Gaming Hub", imagePaths, soundPaths);
    while (chessWindow.Update()) {}

    // Chess window closed — return to hub
    gameOver = true;
}

void ChessGame::draw() {
    // Drawing handled inside update() for chess
}

void ChessGame::reset() {
    gameOver = false;
}

bool ChessGame::isGameOver() {
    return gameOver;
}

GameResult ChessGame::getResult() {
    GameResult result;
    result.gameName[0] = 'C'; result.gameName[1] = 'h'; result.gameName[2] = 'e';
    result.gameName[3] = 's'; result.gameName[4] = 's'; result.gameName[5] = '\0';

    int i = 0;
    while (players[0]->name[i] && i < 49) {
        result.winner[i] = players[0]->name[i]; i++;
    }
    result.winner[i] = '\0';
    result.score = players[0]->score;
    return result;
}