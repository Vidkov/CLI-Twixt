#ifndef BOARD_H
#define BOARD_H
#include <stddef.h>

#define ROWS 24
#define COLS 24

typedef enum Cellstate {
    EMPTY = 0, RED = 1, BLACK = 2
} CellState;

typedef struct Pos { int r, c; } Pos;

typedef struct Link { Pos a, b; } Link;

typedef struct Board {
    CellState* cells;
    Link* links;
    int linknumb; //link number
    int linkpot; //link potency
} Board;

Board* CreateBoard();
void   FreeBoard(Board* b);
int         CheckBoard(Board* b, int x, int y);
CellState   GetBoard(Board* b, int x, int y);
void        SetBoard(Board* b, int x, int y, CellState c);

int   CheckLink(Board* b, Pos x, Pos y);
int   AddLink(Board* b, Pos x, Pos y);
int CrossLink(Pos p1, Pos p2, Pos q1, Pos q2);

void DisplayBoard(Board* b);
void Autolink(Board *b, Pos p);

//int  Delink(Board* b, Pos p, Pos q);

#endif
