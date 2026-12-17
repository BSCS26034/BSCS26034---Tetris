// Roll number: 26034
#include "picture.h"
#include "helper.h"
#include <iostream>
using namespace std;

Picture img; 
int board[20][10];   
void fill_background(Picture& img, int r, int g, int b)
{
    int y = 0;
    while (y < img.H)
    {
        int x = 0;
        while (x < img.W)
        {
            img.pic[y][x][0] = r;
            img.pic[y][x][1] = g;
            img.pic[y][x][2] = b;
            x++;
        }
        y++;
    }
}
void draw_cell(Picture& img, int row, int col, int r, int g, int b)
{
    int top = row * 30;
    int left = col * 30;
    int y = top;
    while (y < top + 29)
    {
        int x = left;
        while (x < left + 29)
        {
            img.pic[y][x][0] = r;
            img.pic[y][x][1] = g;
            img.pic[y][x][2] = b;
            x++;
        }
        y++;
    }
}

void draw_board(Picture& img)
{
    int row = 0;
    while (row < 20)
    {
        int col = 0;
        while (col < 10)
        {
            if (board[row][col] == 0)
            {
                draw_cell(img, row, col, 255, 255, 255);
            }
            else
            {
                draw_cell(img, row, col, 220, 40, 40);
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
    board[19][0] = 1;
    while (display(img, 60)) {
        if (is_key_pressed('Q')) {
            close_display();   // display() returns false next time, so the loop ends
        }
        fill_background(img, 0, 0, 0);
        draw_board(img);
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
