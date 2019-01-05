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

void drawWalls() {
    for (int y = 0; y < height; y++) {
        int left = leftWall(y);
        int right = rightWall(y);
        int stripe = (distance + height - y) / 16 % 2;
        box(0, y, left, 1, 34, 48 + 8 * stripe, 88);
        box(right, y, width - right, 1, 34, 48 + 8 * stripe, 88);
        box(left - 9, y, 6, 1, 42, 117, 161);
        box(right + 3, y, 6, 1, 42, 117, 161);
        box(left - 3, y, 3, 1, 76, 226, 215);
        box(right, y, 3, 1, 76, 226, 215);
    }
}

void drawPlane(int x, int y) {
    box(x-2, y+8, 4, 5 + distance%4, 255, 100, 42);
    box(x-10, y+1, 20, 5, 251, 174, 47);
    box(x-6, y-2, 12, 5, 255, 221, 82);
    box(x-6, y+7, 12, 3, 255, 185, 54);
    box(x-3, y-8, 6, 17, 255, 243, 190);
    box(x-1, y-11, 2, 5, 255, 243, 190);
    box(x-2, y-5, 4, 6, 37, 87, 134);
}

void drawEnemy(int x, int y) {
    int leg = distance / 10 % 2 * 3;
    box(x-7, y-6, 14, 12, 245, 66, 104);
    box(x-10, y-3, 20, 7, 245, 66, 104);
    box(x-8, y+4, 3, 4+leg, 245, 66, 104);
    box(x+5, y+4, 3, 4+leg, 245, 66, 104);
    box(x-5, y-1, 10, 4, 61, 18, 63);
    box(x-4, y, 3, 2, 255, 247, 186);
    box(x+1, y, 3, 2, 255, 247, 186);
}

void draw() {
    box(0, 0, width, height, 10, 14, 36);
    for (int i = 0; i < 70; i++)
        box(i*73 % width, (i*i*13 + distance) % height, 1, 2, 104, 129, 167);
    drawWalls();
    for (int i = 0; i < 3; i++)
        drawEnemy(enemies[i].x, enemies[i].y);
    if (bulletY >= 0) box(bulletX-1, bulletY, 3, 7, 255, 241, 102);
    if (shield / 5 % 2 == 0 && !gameOver) drawPlane(planeX, planeY);
    for (int i = 0; i < lives; i++)
        drawPlane(17 + i*24, 17);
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
    while (!quit) {
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) quit = true;
            if (event.type == SDL_KEYDOWN && !event.key.repeat) {
                if (event.key.keysym.sym == SDLK_ESCAPE) quit = true;
                if (event.key.keysym.sym == SDLK_RETURN) {
                    if (gameOver) newGame();
                    playing = !playing;
                }
            }
        }
        const Uint8 *keys = SDL_GetKeyboardState(NULL);
        if (playing) update(keys[SDL_SCANCODE_LEFT], keys[SDL_SCANCODE_RIGHT], keys[SDL_SCANCODE_SPACE]);
        if (gameOver) playing = false;
        std::string title = "Atari Pilot   |   Score " + std::to_string(score);
        if (gameOver) title += "   |   Game Over";
        if (!playing) title += "   |   Press Enter";
        SDL_SetWindowTitle(window, title.c_str());
        draw();
        SDL_Delay(16);
    }
    SDL_DestroyRenderer(screen);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
