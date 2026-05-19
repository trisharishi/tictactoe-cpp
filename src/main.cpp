#include <SDL2/SDL.h>
#include <cmath>
#include <string>
#include "game.h"

#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#endif

// ── Constants ────────────────────────────────────────────────
const int WINDOW_SIZE = 450;
const int CELL_SIZE   = WINDOW_SIZE / 3;   // 150px per cell

SDL_Window*   gWindow   = nullptr;
SDL_Renderer* gRenderer = nullptr;
Game          gGame;
bool          gRunning  = true;

// ── Drawing helpers ───────────────────────────────────────────
void drawThickLine(int x1, int y1, int x2, int y2, int t) {
    for (int i = -t / 2; i <= t / 2; i++) {
        bool horizontal = std::abs(x2 - x1) > std::abs(y2 - y1);
        if (horizontal) SDL_RenderDrawLine(gRenderer, x1, y1 + i, x2, y2 + i);
        else            SDL_RenderDrawLine(gRenderer, x1 + i, y1, x2 + i, y2);
    }
}

void drawCircleThick(int cx, int cy, int radius, int thickness) {
    for (int t = 0; t < thickness; t++) {
        int r = radius - t;
        for (int deg = 0; deg < 360; deg++) {
            double rad = deg * M_PI / 180.0;
            SDL_RenderDrawPoint(gRenderer,
                cx + (int)(r * std::cos(rad)),
                cy + (int)(r * std::sin(rad)));
        }
    }
}

// ── Status text → HTML overlay via JS ────────────────────────
void updateStatus() {
    std::string msg;
    switch (gGame.getState()) {
        case GameState::PLAYING:
            msg = std::string("Player ") + gGame.getCurrentPlayer() + "'s turn";
            break;
        case GameState::WIN:
            msg = std::string("Player ") + gGame.getWinner() + " wins!  Click to restart.";
            break;
        case GameState::DRAW:
            msg = "It's a draw!  Click to restart.";
            break;
    }
#ifdef __EMSCRIPTEN__
    EM_ASM({ updateStatus(UTF8ToString($0)); }, msg.c_str());
#endif
}

// ── Render frame ─────────────────────────────────────────────
void drawBoard() {
    // Background
    SDL_SetRenderDrawColor(gRenderer, 15, 15, 26, 255);
    SDL_RenderClear(gRenderer);

    // Grid lines
    SDL_SetRenderDrawColor(gRenderer, 180, 180, 210, 255);
    drawThickLine(CELL_SIZE,     0,           CELL_SIZE,     WINDOW_SIZE, 5);
    drawThickLine(CELL_SIZE * 2, 0,           CELL_SIZE * 2, WINDOW_SIZE, 5);
    drawThickLine(0,             CELL_SIZE,   WINDOW_SIZE,   CELL_SIZE,   5);
    drawThickLine(0,             CELL_SIZE*2, WINDOW_SIZE,   CELL_SIZE*2, 5);

    const int MARGIN = 28;

    for (int row = 0; row < 3; row++) {
        for (int col = 0; col < 3; col++) {
            char cell = gGame.getCell(row, col);
            int  cx   = col * CELL_SIZE + CELL_SIZE / 2;
            int  cy   = row * CELL_SIZE + CELL_SIZE / 2;

            if (cell == 'X') {
                SDL_SetRenderDrawColor(gRenderer, 235, 87, 87, 255);   // red
                int x1 = cx - CELL_SIZE / 2 + MARGIN;
                int y1 = cy - CELL_SIZE / 2 + MARGIN;
                int x2 = cx + CELL_SIZE / 2 - MARGIN;
                int y2 = cy + CELL_SIZE / 2 - MARGIN;
                drawThickLine(x1, y1, x2, y2, 10);
                drawThickLine(x2, y1, x1, y2, 10);
            } else if (cell == 'O') {
                SDL_SetRenderDrawColor(gRenderer, 86, 182, 235, 255);  // blue
                drawCircleThick(cx, cy, CELL_SIZE / 2 - MARGIN, 10);
            }
        }
    }

    SDL_RenderPresent(gRenderer);
}

// ── Main loop (called each frame) ────────────────────────────
void mainLoop(void*) {
    SDL_Event e;
    while (SDL_PollEvent(&e)) {
        if (e.type == SDL_QUIT) {
            gRunning = false;
#ifdef __EMSCRIPTEN__
            emscripten_cancel_main_loop();
#endif
        }
        if (e.type == SDL_MOUSEBUTTONDOWN && e.button.button == SDL_BUTTON_LEFT) {
            int mx = e.button.x;
            int my = e.button.y;

            if (gGame.getState() != GameState::PLAYING) {
                // Any click restarts after the game ends
                gGame.reset();
            } else {
                int col = mx / CELL_SIZE;
                int row = my / CELL_SIZE;
                if (row < 3 && col < 3)
                    gGame.makeMove(row * 3 + col);
            }
            updateStatus();
        }
    }
    drawBoard();
}

// ── Entry point ───────────────────────────────────────────────
int main() {
    SDL_Init(SDL_INIT_VIDEO);
    gWindow   = SDL_CreateWindow("TicTacToe",
                    SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                    WINDOW_SIZE, WINDOW_SIZE, SDL_WINDOW_SHOWN);
    gRenderer = SDL_CreateRenderer(gWindow, -1, SDL_RENDERER_ACCELERATED);

    updateStatus();

#ifdef __EMSCRIPTEN__
    // 0 fps = let browser's requestAnimationFrame drive the loop
    emscripten_set_main_loop_arg(mainLoop, nullptr, 0, 1);
#else
    while (gRunning) { mainLoop(nullptr); SDL_Delay(16); }
    SDL_DestroyRenderer(gRenderer);
    SDL_DestroyWindow(gWindow);
    SDL_Quit();
#endif
    return 0;
}