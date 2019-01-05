#pragma once
#include <cmath>
#include <cstdlib>

const int width = 320;
const int height = 400;
const int planeY = 335;

struct Enemy {
    int x, y;
};

int planeX, distance, score, lives, shield;
int bulletX, bulletY;
Enemy enemies[3];
bool gameOver;

// The same part of the wall moves down one pixel each frame.
int leftWall(int y) {
    int row = (distance + height - y) / 8;
    return 103 + int(53 * sin(row * 0.10));
}

int rightWall(int y) {
    int row = (distance + height - y) / 8;
    return 217 + int(53 * sin(row * 0.10 + 0.9));
}

void newEnemy(int i, int y) {
    enemies[i].y = y;
    int middle = (leftWall(y) + rightWall(y)) / 2;
    enemies[i].x = middle + rand() % 41 - 20;
}

void newGame() {

    distance = 0;
    planeX = (leftWall(planeY) + rightWall(planeY)) / 2;
    score = 0;
    lives = 3;
    shield = 0;
    bulletY = -10;
    gameOver = false;
    for (int i = 0; i < 3; i++)
        newEnemy(i, 60 + i * 100);
}

void loseLife() {
    if (shield > 0) return;
    lives--;
    if (lives == 0) gameOver = true;
    planeX = (leftWall(planeY) + rightWall(planeY)) / 2;
    shield = 75;
}

void update(bool left, bool right, bool fire) {
    if (gameOver) return;
    distance++;
    if (shield > 0) shield--;
    if (left) planeX -= 3;
    if (right) planeX += 3;

    int minX = leftWall(planeY) + 10;
    int maxX = rightWall(planeY) - 10;
    if (planeX <= minX || planeX >= maxX) {
        loseLife();
        if (planeX <= minX) planeX = minX + 1;
        if (planeX >= maxX) planeX = maxX - 1;
    }

    // Only one bullet can be on the screen.
    if (fire && bulletY < 0) {
        bulletX = planeX;
        bulletY = planeY - 12;
    }
    if (bulletY >= 0) {
        bulletY -= 6;
        if (bulletX <= leftWall(bulletY) || bulletX >= rightWall(bulletY))
            bulletY = -10;
    }

    for (int i = 0; i < 3; i++) {
        Enemy &enemy = enemies[i];
        enemy.y += 2;
        if (distance % 4 == 0) {
            if (enemy.x < planeX) enemy.x++;
            else if (enemy.x > planeX) enemy.x--;
        }
        if (enemy.x < leftWall(enemy.y) + 10) enemy.x = leftWall(enemy.y) + 10;
        if (enemy.x > rightWall(enemy.y) - 10) enemy.x = rightWall(enemy.y) - 10;

        if (bulletY >= 0 && abs(enemy.x - bulletX) < 11 && abs(enemy.y - bulletY) < 10) {
            score += 10;
            bulletY = -10;
            newEnemy(i, -100);
        } else if (abs(enemy.x - planeX) < 18 && abs(enemy.y - planeY) < 16) {
            loseLife();
            newEnemy(i, -60);
        } else if (enemy.y > height + 10) {
            newEnemy(i, -20);
        }
    }
}
