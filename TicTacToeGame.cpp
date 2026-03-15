#include "TicTacToeGame.h"

TicTacToeGame::TicTacToeGame(sf::RenderWindow* win, sf::Font& f, Player* p1, Player* p2)
    : Game(win), font(f), currentPlayer(0), gameState(TTTState::Playing),
    winner(0), hasWinLine(false)
{
    players[0] = p1;
    players[1] = p2;

    statusText.setFont(font);
    statusText.setCharacterSize(32);
    statusText.setFillColor(sf::Color::White);

    playerText.setFont(font);
    playerText.setCharacterSize(26);
    playerText.setFillColor(sf::Color(180, 180, 180));

    hintText.setFont(font);
    hintText.setCharacterSize(20);
    hintText.setFillColor(sf::Color(120, 120, 120));

    init();
}

TicTacToeGame::~TicTacToeGame() {}

void TicTacToeGame::init() {
    for (int r = 0; r < 3; r++)
        for (int c = 0; c < 3; c++)
            board[r][c] = 0;

    currentPlayer = 0;
    gameState = TTTState::Playing;
    winner = 0;
    hasWinLine = false;

    for (int i = 0; i < 3; i++) {
        winLine[i][0] = 0;
        winLine[i][1] = 0;
    }
}

void TicTacToeGame::handleInput(sf::Event& event) {
    if (event.type == sf::Event::KeyPressed) {
        if (event.key.code == sf::Keyboard::Escape)
            gameState = TTTState::Won; // force exit

        // R to restart
        if (event.key.code == sf::Keyboard::R &&
            gameState != TTTState::Playing)
            init();
    }

    if (event.type == sf::Event::MouseButtonPressed) {
        if (event.mouseButton.button == sf::Mouse::Left &&
            gameState == TTTState::Playing) {

            int col, row;
            getCellFromMouse(event.mouseButton.x, event.mouseButton.y, col, row);

            if (row >= 0 && row < 3 && col >= 0 && col < 3 &&
                board[row][col] == 0) {

                board[row][col] = (currentPlayer == 0) ? 1 : 2;

                if (checkWin(board[row][col])) {
                    gameState = TTTState::Won;
                    winner = board[row][col];
                    players[currentPlayer]->addWin();
                    players[currentPlayer]->addScore(10);
                }
                else if (checkDraw()) {
                    gameState = TTTState::Draw;
                }
                else {
                    currentPlayer = 1 - currentPlayer;
                }
            }
        }
    }
}

void TicTacToeGame::getCellFromMouse(int mouseX, int mouseY, int& col, int& row) {
    col = (mouseX - OFFSET_X) / CELL_SIZE;
    row = (mouseY - OFFSET_Y) / CELL_SIZE;
}

bool TicTacToeGame::checkWin(int player) {
    // Rows
    for (int r = 0; r < 3; r++) {
        if (board[r][0] == player && board[r][1] == player && board[r][2] == player) {
            winLine[0][0] = r; winLine[0][1] = 0;
            winLine[1][0] = r; winLine[1][1] = 1;
            winLine[2][0] = r; winLine[2][1] = 2;
            hasWinLine = true;
            return true;
        }
    }
    // Cols
    for (int c = 0; c < 3; c++) {
        if (board[0][c] == player && board[1][c] == player && board[2][c] == player) {
            winLine[0][0] = 0; winLine[0][1] = c;
            winLine[1][0] = 1; winLine[1][1] = c;
            winLine[2][0] = 2; winLine[2][1] = c;
            hasWinLine = true;
            return true;
        }
    }
    // Diagonal
    if (board[0][0] == player && board[1][1] == player && board[2][2] == player) {
        winLine[0][0] = 0; winLine[0][1] = 0;
        winLine[1][0] = 1; winLine[1][1] = 1;
        winLine[2][0] = 2; winLine[2][1] = 2;
        hasWinLine = true;
        return true;
    }
    if (board[0][2] == player && board[1][1] == player && board[2][0] == player) {
        winLine[0][0] = 0; winLine[0][1] = 2;
        winLine[1][0] = 1; winLine[1][1] = 1;
        winLine[2][0] = 2; winLine[2][1] = 0;
        hasWinLine = true;
        return true;
    }
    return false;
}

bool TicTacToeGame::checkDraw() {
    for (int r = 0; r < 3; r++)
        for (int c = 0; c < 3; c++)
            if (board[r][c] == 0)
                return false;
    return true;
}

void TicTacToeGame::update() {}

void TicTacToeGame::draw() {
    drawBoard();
    drawPieces();
    if (hasWinLine) drawWinLine();
    drawUI();
}

void TicTacToeGame::drawBoard() {
    // Background
    sf::RectangleShape bg(sf::Vector2f(BOARD_SIZE, BOARD_SIZE));
    bg.setPosition(OFFSET_X, OFFSET_Y);
    bg.setFillColor(sf::Color(20, 20, 35));
    bg.setOutlineColor(sf::Color(80, 80, 120));
    bg.setOutlineThickness(2);
    window->draw(bg);

    // Grid lines
    sf::RectangleShape line;
    line.setFillColor(sf::Color(80, 80, 130));

    // Vertical lines
    for (int i = 1; i < 3; i++) {
        line.setSize(sf::Vector2f(4, BOARD_SIZE));
        line.setPosition(OFFSET_X + i * CELL_SIZE - 2, OFFSET_Y);
        window->draw(line);
    }
    // Horizontal lines
    for (int i = 1; i < 3; i++) {
        line.setSize(sf::Vector2f(BOARD_SIZE, 4));
        line.setPosition(OFFSET_X, OFFSET_Y + i * CELL_SIZE - 2);
        window->draw(line);
    }
}

void TicTacToeGame::drawPieces() {
    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 3; c++) {
            if (board[r][c] == 0) continue;

            float cx = OFFSET_X + c * CELL_SIZE + CELL_SIZE / 2.0f;
            float cy = OFFSET_Y + r * CELL_SIZE + CELL_SIZE / 2.0f;
            float size = 50.0f;

            if (board[r][c] == 1) {
                // Draw X
                sf::RectangleShape line1(sf::Vector2f(size * 2, 10));
                line1.setOrigin(size, 5);
                line1.setPosition(cx, cy);
                line1.setRotation(45);
                line1.setFillColor(sf::Color(100, 180, 255));
                window->draw(line1);

                sf::RectangleShape line2(sf::Vector2f(size * 2, 10));
                line2.setOrigin(size, 5);
                line2.setPosition(cx, cy);
                line2.setRotation(-45);
                line2.setFillColor(sf::Color(100, 180, 255));
                window->draw(line2);
            }
            else {
                // Draw O
                sf::CircleShape circle(size);
                circle.setOrigin(size, size);
                circle.setPosition(cx, cy);
                circle.setFillColor(sf::Color::Transparent);
                circle.setOutlineColor(sf::Color(255, 140, 60));
                circle.setOutlineThickness(10);
                window->draw(circle);
            }
        }
    }
}

void TicTacToeGame::drawWinLine() {
    for (int i = 0; i < 3; i++) {
        int r = winLine[i][0];
        int c = winLine[i][1];
        sf::RectangleShape highlight(sf::Vector2f(CELL_SIZE - 10, CELL_SIZE - 10));
        highlight.setPosition(OFFSET_X + c * CELL_SIZE + 5, OFFSET_Y + r * CELL_SIZE + 5);
        highlight.setFillColor(sf::Color(255, 255, 100, 60));
        highlight.setOutlineColor(sf::Color(255, 255, 100, 120));
        highlight.setOutlineThickness(2);
        window->draw(highlight);
    }
}

void TicTacToeGame::drawUI() {
    // Title
    sf::Text title;
    title.setFont(font);
    title.setString("TIC TAC TOE");
    title.setCharacterSize(36);
    title.setFillColor(sf::Color(100, 200, 255));
    title.setPosition(30, 20);
    window->draw(title);

    // Player names
    sf::Text p1;
    p1.setFont(font); p1.setCharacterSize(22);
    p1.setFillColor(currentPlayer == 0 ? sf::Color(100, 180, 255) : sf::Color(150, 150, 150));
    p1.setString(players[0]->name);
    p1.setPosition(30, 200);
    window->draw(p1);

    sf::Text xLabel;
    xLabel.setFont(font); xLabel.setCharacterSize(18);
    xLabel.setFillColor(sf::Color(100, 180, 255));
    xLabel.setString("(X)");
    xLabel.setPosition(30, 228);
    window->draw(xLabel);

    sf::Text p2;
    p2.setFont(font); p2.setCharacterSize(22);
    p2.setFillColor(currentPlayer == 1 ? sf::Color(255, 140, 60) : sf::Color(150, 150, 150));
    p2.setString(players[1]->name);
    p2.setPosition(800, 200);
    window->draw(p2);

    sf::Text oLabel;
    oLabel.setFont(font); oLabel.setCharacterSize(18);
    oLabel.setFillColor(sf::Color(255, 140, 60));
    oLabel.setString("(O)");
    oLabel.setPosition(800, 228);
    window->draw(oLabel);

    // Status
    if (gameState == TTTState::Playing) {
        statusText.setString(currentPlayer == 0 ? "X's turn" : "O's turn");
        statusText.setFillColor(sf::Color::White);
        statusText.setPosition(512 - statusText.getLocalBounds().width / 2, 680);
        window->draw(statusText);
    }
    else if (gameState == TTTState::Won) {
        sf::RectangleShape overlay(sf::Vector2f(1024, 768));
        overlay.setFillColor(sf::Color(0, 0, 0, 160));
        window->draw(overlay);

        statusText.setString(winner == 1 ? players[0]->name : players[1]->name);
        statusText.setString(statusText.getString() + " Wins!");
        statusText.setFillColor(sf::Color(100, 255, 100));
        statusText.setCharacterSize(48);
        statusText.setPosition(512 - statusText.getLocalBounds().width / 2, 300);
        window->draw(statusText);

        hintText.setString("R: Play Again   ESC: Main Menu");
        hintText.setFillColor(sf::Color::White);
        hintText.setPosition(512 - hintText.getLocalBounds().width / 2, 380);
        window->draw(hintText);
    }
    else if (gameState == TTTState::Draw) {
        sf::RectangleShape overlay(sf::Vector2f(1024, 768));
        overlay.setFillColor(sf::Color(0, 0, 0, 160));
        window->draw(overlay);

        statusText.setString("It's a Draw!");
        statusText.setFillColor(sf::Color(255, 200, 50));
        statusText.setCharacterSize(48);
        statusText.setPosition(512 - statusText.getLocalBounds().width / 2, 300);
        window->draw(statusText);

        hintText.setString("R: Play Again   ESC: Main Menu");
        hintText.setFillColor(sf::Color::White);
        hintText.setPosition(512 - hintText.getLocalBounds().width / 2, 380);
        window->draw(hintText);
    }
}

void TicTacToeGame::reset() { init(); }

bool TicTacToeGame::isGameOver() {
    return (gameState != TTTState::Playing &&
        sf::Keyboard::isKeyPressed(sf::Keyboard::Escape));
}

GameResult TicTacToeGame::getResult() {
    GameResult result;
    result.gameName[0] = 'T'; result.gameName[1] = 'i'; result.gameName[2] = 'c';
    result.gameName[3] = 'T'; result.gameName[4] = 'a'; result.gameName[5] = 'c';
    result.gameName[6] = 'T'; result.gameName[7] = 'o'; result.gameName[8] = 'e';
    result.gameName[9] = '\0';

    if (winner == 0) {
        result.winner[0] = 'D'; result.winner[1] = 'r'; result.winner[2] = 'a';
        result.winner[3] = 'w'; result.winner[4] = '\0';
        result.score = 0;
    }
    else {
        Player* w = players[winner - 1];
        int i = 0;
        while (w->name[i] && i < 49) { result.winner[i] = w->name[i]; i++; }
        result.winner[i] = '\0';
        result.score = w->score;
    }
    return result;
}