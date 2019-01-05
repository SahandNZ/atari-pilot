#include <SDL.h>
#include <ctime>
#include <string>
#include "game.h"

SDL_Renderer *screen;

void box(int x, int y, int w, int h, int r, int g, int b) {
    SDL_Rect rect = {x, y, w, h};
    SDL_SetRenderDrawColor(screen, r, g, b, 255);
    SDL_RenderFillRect(screen, &rect);
}

void drawPlane(int x, int y) {
    box(x-4, y-16, 8, 32, 255, 255, 255);
    box(x-20, y-8, 40, 8, 255, 255, 255);
    box(x-12, y+8, 24, 8, 255, 255, 255);
}

#include "menu.h"

void drawEnemy(int x, int y) {
    box(x-12, y-8, 24, 8, 255, 0, 0);
    box(x-12, y, 8, 8, 255, 0, 0);
    box(x+4, y, 8, 8, 255, 0, 0);
}

void drawLives() {
    const char *plane = "00100"
                        "11111"
                        "00100"
                        "00100"
                        "01110";
    const char *digits[] = {
        "111" "101" "101" "101" "111",
        "010" "110" "010" "010" "111",
        "111" "001" "111" "100" "111",
        "111" "001" "111" "001" "111"
    };

    box(0, 0, 68, 32, 0, 0, 0);
    for (int i = 0; i < 25; i++)
        if (plane[i] == '1')
            box(6 + i%5*4, 6 + i/5*4, 4, 4, 255, 255, 255);

    for (int i = 0; i < 3; i++) {
        box(32 + i*4, 10 + i*4, 4, 4, 255, 255, 255);
        box(40 - i*4, 10 + i*4, 4, 4, 255, 255, 255);
    }
    for (int i = 0; i < 15; i++)
        if (digits[lives][i] == '1')
            box(50 + i%3*4, 6 + i/3*4, 4, 4, 255, 255, 255);
}

void draw() {
    box(0, 0, width, height, 0, 0, 0);
    for (int y = distance % 16 - 16; y < height; y += 16) {
        int right = rightWall(y);
        box(0, y, leftWall(y), 16, 0, 0, 255);
        box(right, y, width-right, 16, 0, 0, 255);
    }

    for (int i = 0; i < 3; i++)
        drawEnemy(enemies[i].x, enemies[i].y);

    if (bulletY >= 0) box(bulletX-4, bulletY, 8, 8, 255, 255, 255);
    if (shield / 5 % 2 == 0 && !gameOver) drawPlane(planeX, planeY);
    drawLives();
    SDL_RenderPresent(screen);
}

int main(int argc, char **argv) {
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        SDL_Log("%s", SDL_GetError());
        return 1;
    }
    SDL_Window *window = SDL_CreateWindow("Atari Pilot", SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED, width*2, height*2, SDL_WINDOW_RESIZABLE);
    screen = SDL_CreateRenderer(window, -1, 0);
    if (!window || !screen) {
        SDL_Log("%s", SDL_GetError());
        SDL_Quit();
        return 1;
    }
    SDL_RenderSetLogicalSize(screen, width, height);
    srand(time(0));
    newGame();
    bool quit = false;
    bool playing = false;
    bool paused = false;
    while (!quit) {
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) quit = true;
            if (event.type == SDL_KEYDOWN && !event.key.repeat) {
                if (event.key.keysym.sym == SDLK_ESCAPE) quit = true;
                if (event.key.keysym.sym == SDLK_RETURN) {
                    if (gameOver) newGame();
                    paused = playing;
                    playing = !playing;
                }
            }
        }
        const Uint8 *keys = SDL_GetKeyboardState(NULL);
        if (playing) update(keys[SDL_SCANCODE_LEFT], keys[SDL_SCANCODE_RIGHT], keys[SDL_SCANCODE_SPACE]);
        if (gameOver) playing = false;
        std::string title = "Atari Pilot   |   Score " + std::to_string(score);
        title += "   |   Lives " + std::to_string(lives);
        if (gameOver) title += "   |   Game Over";
        if (!playing) title += "   |   Press Enter";
        SDL_SetWindowTitle(window, title.c_str());
        if (playing) draw();
        else drawMenu(paused);
        SDL_Delay(16);
    }
    SDL_DestroyRenderer(screen);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
