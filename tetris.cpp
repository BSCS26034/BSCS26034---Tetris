// Roll number: 26034
#include "picture.h"
#include "helper.h"
#include <iostream>
using namespace std;

Picture img; 
int board[20][10];  
int colors[8][3] =
{
    {255, 255, 255},   
    {0, 200, 200},     
    {240, 220, 40},    
    {160, 60, 200},    
    {60, 180, 60},     
    {220, 40, 40},     
    {40, 80, 220},     
    {255, 140, 0}      
};
int score = 0;    
bool game_over = false;
int piece_row = 0;        
int piece_col = 4;        
double last_fall = 0; 
int shapes[7][4][4] =
{
    { {0,0,0,0}, {1,1,1,1}, {0,0,0,0}, {0,0,0,0} },   
    { {0,1,1,0}, {0,1,1,0}, {0,0,0,0}, {0,0,0,0} },   
    { {0,1,0,0}, {1,1,1,0}, {0,0,0,0}, {0,0,0,0} },   
    { {0,1,1,0}, {1,1,0,0}, {0,0,0,0}, {0,0,0,0} },   
    { {1,1,0,0}, {0,1,1,0}, {0,0,0,0}, {0,0,0,0} },   
    { {1,0,0,0}, {1,1,1,0}, {0,0,0,0}, {0,0,0,0} },   
    { {0,0,1,0}, {1,1,1,0}, {0,0,0,0}, {0,0,0,0} }    
};
int piece[4][4];      
int piece_type = 0;  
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
            draw_cell(img, row, col, colors[board[row][col]][0], colors[board[row][col]][1], colors[board[row][col]][2]);
            col++;
        }
        row++;
    }
}
void load_piece(int type)
{
    int r = 0;
    while (r < 4)
    {
        int c = 0;
        while (c < 4)
        {
            piece[r][c] = shapes[type][r][c];
            c++;
        }
        r++;
    }
    piece_row = 0;
    piece_col = 3;
}
void draw_piece(Picture& img)
{
    int r = 0;
    while (r < 4)
    {
        int c = 0;
        while (c < 4)
        {
            if (piece[r][c] == 1)
            {
                draw_cell(img, piece_row + r, piece_col + c, colors[piece_type + 1][0], colors[piece_type + 1][1], colors[piece_type + 1][2]);
            }
            c++;
        }
        r++;
    }
}
bool piece_fits(int row, int col)
{
    int r = 0;
    while (r < 4)
    {
        int c = 0;
        while (c < 4)
        {
            if (piece[r][c] == 1)
            {
                int br = row + r;
                int bc = col + c;
                if (br < 0 || br > 19 || bc < 0 || bc > 9)
                {
                    return false;
                }
                if (board[br][bc] != 0)
                {
                    return false;
                }
            }
            c++;
        }
        r++;
    }
    return true;
}void rotate_piece()
{
    int old[4][4];                    
    int r = 0;
    while (r < 4)
    {
        int c = 0;
        while (c < 4)
        {
            old[r][c] = piece[r][c];  
            c++;
        }
        r++;
    }
    r = 0;
    while (r < 4)
    {
        int c = 0;
        while (c < 4)
        {
            piece[r][c] = old[3 - c][r];  
            c++;
        }
        r++;
    }
    if (!piece_fits(piece_row, piece_col)) 
    {
        r = 0;
        while (r < 4)
        {
            int c = 0;
            while (c < 4)
            {
                piece[r][c] = old[r][c];
                c++;
            }
            r++;
        }
    }
}
void lock_piece()
{
    int r = 0;
    while (r < 4)
    {
        int c = 0;
        while (c < 4)
        {
            if (piece[r][c] == 1)
            {
                board[piece_row + r][piece_col + c] = piece_type + 1;
            }
            c++;
        }
        r++;
    }
}
int clear_lines()
{
    int cleared = 0;    
    int row = 19;
    while (row >= 0)
    {
        bool full = true;
        int col = 0;
        while (col < 10)
        {
            if (board[row][col] == 0)
            {
                full = false;
            }
            col++;
        }

        if (full)
        {
            cleared++;
            int r = row;
            while (r > 0)
            {
                int c = 0;
                while (c < 10)
                {
                    board[r][c] = board[r - 1][c];
                    c++;
                }
                r--;
            }
            int k = 0;
            while (k < 10)
            {
                board[0][k] = 0;
                k++;
            }
        }
        else
        {
            row--;
        }
    }
    return cleared;
}
int main() {
    img.W = 300;
    img.H = 600;
    cout << "Q: quit\n";
    board[19][0] = 1;
    piece_type = rand() % 7;
    load_piece(piece_type);
    while (display(img, 60)) {
        if (is_key_pressed('Q'))
        {
            close_display();
        }
        if (!game_over)
        {
            if (is_key_pressed(263))
            {
                if (piece_fits(piece_row, piece_col - 1))
                {
                    piece_col--;
                }
            }
            if (is_key_pressed(262))
            {
                if (piece_fits(piece_row, piece_col + 1))
                {
                    piece_col++;
                }
            }
            if (is_key_pressed(265))
            {
                rotate_piece();
            }
            double now = get_time();
            double delay = 0.5;
            if (is_key_down(264))
            {
                delay = 0.05;
            }
            if (now - last_fall >= delay)
            {
                if (piece_fits(piece_row + 1, piece_col))
                {
                    piece_row++;
                }
                else
                {
                    lock_piece();
                    int lines = clear_lines();
                    if (lines > 0)
                    {
                        score = score + lines * 100;
                        cout << "Score: " << score << "\n";
                    }
                    piece_type = (int)(get_time() * 1000) % 7;
                    load_piece(piece_type);
                    if (!piece_fits(piece_row, piece_col))
                    {
                        game_over = true;
                        cout << "Game Over! Score: " << score << "\n";
                    }
                }
                last_fall = now;
            }
        }
        fill_background(img, 0, 0, 0);
        draw_board(img);
        if (!game_over)
        {
            draw_piece(img);
        }
        else
        {
            int col = 0;
            while (col < 10)
            {
                draw_cell(img, 9, col, 220, 40, 40);
                col++;
            }
        }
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
