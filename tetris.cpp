#include "picture.h"
#include "helper.h"
#include <iostream>
using namespace std;

Picture img; // Draw everything into this Picture and display() will show it in a window.

int grid[20][10];

void drawSquare(int row, int col, int r, int g, int b) {
    if (row < 0 || row >= 20 || col < 0 || col >= 10) {
        return;
    }

    int y = row * 30 + 1;
    while (y < row * 30 + 29) {
        int x = col * 30 + 1;
        while (x < col * 30 + 29) {
            img.pic[y][x][0] = r;
            img.pic[y][x][1] = g;
            img.pic[y][x][2] = b;
            x++;
        }
        y++;
    }
}

void drawGrid() {
    int row = 0;
    while (row < 20) {
        int col = 0;
        while (col < 10) {
            if (grid[row][col] == 0) {
                drawSquare(row, col, 35, 35, 35);
            }
            else if (grid[row][col] == 1) {
                drawSquare(row, col, 0, 220, 220);
            }
            else if (grid[row][col] == 2) {
                drawSquare(row, col, 230, 230, 0);
            }
            else if (grid[row][col] == 3) {
                drawSquare(row, col, 170, 0, 230);
            }
            else if (grid[row][col] == 4) {
                drawSquare(row, col, 0, 220, 0);
            }
            else if (grid[row][col] == 5) {
                drawSquare(row, col, 230, 0, 0);
            }
            else if (grid[row][col] == 6) {
                drawSquare(row, col, 0, 80, 230);
            }
            else if (grid[row][col] == 7) {
                drawSquare(row, col, 240, 140, 0);
            }
            col++;
        }
        row++;
    }
}










int main() {
    img.W = 300;
    img.H = 600;

    cout << "Q: quit\n";

    while (display(img, 60)) {
        if (is_key_pressed('Q')) {
            close_display();   // display() returns false next time, so the loop ends
        }

        drawGrid();
        // Your game goes here.
    }

    return 0;
}


/*
Build and run on Windows (in the w64devkit terminal that comes with the raylib installer):
g++ tetris.cpp helper.cpp -o tetris_app.exe -IC:/raylib/raylib/src -LC:/raylib/raylib/src -lraylib -lopengl32 -lgdi32 -lwinmm
./tetris_app.exe

Build and run on macOS:
g++ -std=c++17 tetris.cpp helper.cpp -o tetris_app -I$(brew --prefix)/include -L$(brew --prefix)/lib -lraylib
./tetris_app

Build and run on Linux:
g++ -std=c++17 -O2 tetris.cpp helper.cpp -o tetris_app -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
./tetris_app
*/
