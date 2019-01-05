#pragma once

// Each character is made of five rows of small squares.
void text(std::string line, int y, int size) {
    const char *letters[] = {
        "010101111101101", "110101110101110", "111100100100111", // ABC
        "110101101101110", "111100110100111", "111100110100100", // DEF
        "111100101101111", "101101111101101", "111010010010111", // GHI
        "001001001101111", "101101110101101", "100100100100111", // JKL
        "1000111011101011000110001", "1000111001101011001110001", "111101101101111", // MNO
        "111101111100100", "111101101111001", "110101110101101", // PQR
        "111100111001111", "111010010010010", "101101101101111", // STU
        "101101101101010", "1000110001101011101110001", "101101010101101", // VWX
        "101101010010010", "111001010100111" // YZ
    };
    const char *numbers[] = {
        "111101101101111", "010110010010111", "111001111100111",
        "111001111001111", "101101111001001", "111100111001111",
        "111100111101111", "111001001001001", "111101111101111",
        "111101111001111"
    };
    int x = (width - (int(line.size()) * 4 - 1) * size) / 2;
    for (char c : line)
        if (c == 'M' || c == 'W' || c == 'N') x -= size;

    for (char c : line) {
        int columns = 3;
        if (c == 'M' || c == 'W' || c == 'N') columns = 5;
        const char *pixels = "000000000000000";
        if (c >= 'A' && c <= 'Z') pixels = letters[c - 'A'];
        if (c >= '0' && c <= '9') pixels = numbers[c - '0'];
        for (int i = 0; i < 5 * columns; i++)
            if (pixels[i] == '1')
                box(x + i%columns*size, y + i/columns*size, size, size, 255, 255, 255);
        x += (columns + 1) * size;
    }
}

void drawMenu(bool paused) {
    box(0, 0, width, height, 0, 0, 0);
    if (gameOver) {
        text("GAME OVER", 38, 6);
        text("SCORE " + std::to_string(score), 93, 3);
    } else {
        text(paused ? "PAUSED" : "ATARI PILOT", 38, 6);
        drawPlane(160, 105);
    }
    text("AVOID THE WALLS", 150, 3);
    text("SHOOT THE ENEMIES", 176, 3);
    text("LEFT RIGHT   MOVE", 225, 3);
    text("SPACE   SHOOT", 250, 3);
    text("ESC   QUIT", 275, 3);
    box(24, 326, 272, 48, 0, 0, 255);
    text(paused ? "ENTER TO RESUME" : "ENTER TO START", 340, 4);
    SDL_RenderPresent(screen);
}
