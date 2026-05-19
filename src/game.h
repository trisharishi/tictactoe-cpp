#pragma once

enum class GameState { PLAYING, WIN, DRAW };

class Game {
public:
    Game();
    void reset();
    bool makeMove(int cell);       // cell = 0–8 (row*3 + col)
    GameState getState() const;
    char getCurrentPlayer() const;
    char getCell(int row, int col) const;
    char getWinner() const;

private:
    char board[3][3];
    char currentPlayer;
    GameState state;
    char winner;

    bool checkWin();
    bool checkDraw();
};