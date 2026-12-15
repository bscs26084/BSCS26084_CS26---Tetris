// BSCS26084


#include "picture.h"
#include "helper.h"
#include <iostream>

using namespace std;

Picture img; // Draw everything into this Picture and display() will show it in a window.

int grid[20][10];

int shape[4][4];
int curRow = 0;
int curCol = 3;
int curColor = 1;
int ticks = 0;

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

void newPiece() {
    int r = 0;
    while (r < 4) {
        int c = 0;
        while (c < 4) {
            shape[r][c] = 0;
            c++;
        }
        r++;
    }

    curRow = 0;
    curCol = 3;
    curColor = ticks % 7 + 1;

    if (curColor == 1) {
        shape[1][0] = 1; shape[1][1] = 1; shape[1][2] = 1; shape[1][3] = 1;
    }
    else if (curColor == 2) {
        shape[0][1] = 1; shape[0][2] = 1; shape[1][1] = 1; shape[1][2] = 1;
    }
    else if (curColor == 3) {
        shape[0][1] = 1; shape[1][0] = 1; shape[1][1] = 1; shape[1][2] = 1;
    }
    else if (curColor == 4) {
        shape[0][1] = 1; shape[0][2] = 1; shape[1][0] = 1; shape[1][1] = 1;
    }
    else if (curColor == 5) {
        shape[0][0] = 1; shape[0][1] = 1; shape[1][1] = 1; shape[1][2] = 1;
    }
    else if (curColor == 6) {
        shape[0][0] = 1; shape[1][0] = 1; shape[1][1] = 1; shape[1][2] = 1;
    }
    else if (curColor == 7) {
        shape[0][2] = 1; shape[1][0] = 1; shape[1][1] = 1; shape[1][2] = 1;
    }
}

void drawPiece() {
    int red = 0;
    int green = 0;
    int blue = 0;

    if (curColor == 1) {
        red = 0; green = 220; blue = 220;
    }
    else if (curColor == 2) {
        red = 230; green = 230; blue = 0;
    }
    else if (curColor == 3) {
        red = 170; green = 0; blue = 230;
    }
    else if (curColor == 4) {
        red = 0; green = 220; blue = 0;
    }
    else if (curColor == 5) {
        red = 230; green = 0; blue = 0;
    }
    else if (curColor == 6) {
        red = 0; green = 80; blue = 230;
    }
    else if (curColor == 7) {
        red = 240; green = 140; blue = 0;
    }

    int r = 0;
    while (r < 4) {
        int c = 0;
        while (c < 4) {
            if (shape[r][c] == 1) {
                drawSquare(curRow + r, curCol + c, red, green, blue);
            }
            c++;
        }
        r++;
    }
}

bool Move(int nextRow, int nextCol) {
    int r = 0;
    while (r < 4) {
        int c = 0;
        while (c < 4) {
            if (shape[r][c] == 1) {
                int boardRow = nextRow + r;
                int boardCol = nextCol + c;

                if (boardCol < 0 || boardCol >= 10 || boardRow >= 20) {
                    return false;
                }
                if (boardRow >= 0 && grid[boardRow][boardCol] != 0) {
                    return false;
                }
            }
            c++;
        }
        r++;
    }
    return true;
}

void placePiece() {
    int r = 0;
    while (r < 4) {
        int c = 0;
        while (c < 4) {
            if (shape[r][c] == 1) {
                int boardRow = curRow + r;
                int boardCol = curCol + c;
                if (boardRow >= 0 && boardRow < 20 && boardCol >= 0 && boardCol < 10) {
                    grid[boardRow][boardCol] = curColor;
                }
            }
            c++;
        }
        r++;
    }
}

void rotatePiece() {
    if (curColor == 2) {
        return;
    }

    int oldShape[4][4];
    int r = 0;
    while (r < 4) {
        int c = 0;
        while (c < 4) {
            oldShape[r][c] = shape[r][c];
            c++;
        }
        r++;
    }

    r = 0;
    while (r < 4) {
        int c = 0;
        while (c < 4) {
            shape[c][3 - r] = oldShape[r][c];
            c++;
        }
        r++;
    }

    if (!Move(curRow, curCol)) {
        r = 0;
        while (r < 4) {
            int c = 0;
            while (c < 4) {
                shape[r][c] = oldShape[r][c];
                c++;
            }
            r++;
        }
    }
}

int main() {
    img.W = 300;
    img.H = 600;

    cout << "Press A/D or Left/Right: move | S or Down: drop | W or Up: rotate\n";
    cout << "Q: quit\n";

    newPiece();
    double lastFall = 0;
    double lastMove = 0;

    while (display(img, 60)) 
    {
        ticks++;
        if (is_key_pressed('Q')) 
        {
            close_display();   // display() returns false next time, so the loop ends
        }

        if (get_time() - lastMove >= 0.09) {
            if (is_key_down('A') || is_key_down(263)) { 
                if (Move(curRow, curCol - 1)) {
                    curCol--;
                    lastMove = get_time();
                }
            }
            if (is_key_down('D') || is_key_down(262)) {  
                if (Move(curRow, curCol + 1)) {
                    curCol++;
                    lastMove = get_time();
                }
            }
            if (is_key_down('S') || is_key_down(264)) {  
                if (Move(curRow + 1, curCol)) {
                    curRow++;
                    lastFall = get_time();
                    lastMove = get_time();
                }
            }
        }

        if (is_key_pressed('W') || is_key_pressed(265)) {  
            rotatePiece();
        }



        if (get_time() - lastFall >= 0.5) 
        {
            if (Move(curRow + 1, curCol)) 
            {
                curRow++;
            }
            else 
            {
                placePiece();
                newPiece();
                if (!Move(curRow, curCol)) 
                {
                    cout << "GAME OVER\n";
                    close_display();
                }
            }
            lastFall = get_time();
        }

        drawGrid();
        drawPiece();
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
