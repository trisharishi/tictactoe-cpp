#include "game.h"

Game::Game() { reset(); }

void Game::reset() {
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            board[i][j] = ' ';
    currentPlayer = 'X';
    state = GameState::PLAYING;
    winner = ' ';
}

bool Game::makeMove(int cell) {
    if (state != GameState::PLAYING) return false;
    int row = cell / 3;
    int col = cell % 3;
    if (board[row][col] != ' ') return false;
    board[row][col] = currentPlayer;
    if (checkWin()) {
        state = GameState::WIN;
        winner = currentPlayer;
    } else if (checkDraw()) {
        state = GameState::DRAW;
    } else {
        currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
    }
    return true;
}

bool Game::checkWin() {
    for (int i = 0; i < 3; i++) {
        if (board[i][0] != ' ' && board[i][0] == board[i][1] && board[i][1] == board[i][2]) return true;
        if (board[0][i] != ' ' && board[0][i] == board[1][i] && board[1][i] == board[2][i]) return true;
    }
    if (board[0][0] != ' ' && board[0][0] == board[1][1] && board[1][1] == board[2][2]) return true;
    if (board[0][2] != ' ' && board[0][2] == board[1][1] && board[1][1] == board[2][0]) return true;
    return false;
}

bool Game::checkDraw() {
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            if (board[i][j] == ' ') return false;
    return true;
}

GameState Game::getState()        const { return state; }
char      Game::getCurrentPlayer() const { return currentPlayer; }
char      Game::getCell(int r, int c) const { return board[r][c]; }
char      Game::getWinner()        const { return winner; }