#include "Win.h"
#include <string.h>
#include <stdio.h>

typedef struct {
    int count;
    Pos v[16];
} Adjacent;

static Adjacent adj[ROWS][COLS];
static int  visited[ROWS][COLS];

static int GrandSearch(Board* b, Pos p, CellState color, int goal) {
    visited[p.r][p.c] = 1;
    if ((color == RED && p.r == goal) ||(color == BLACK && p.c == goal))return 1;

    Adjacent* A = &adj[p.r][p.c];
    for (int i = 0; i < A->count; i++) {
        Pos q = A->v[i];
        if (!visited[q.r][q.c]) {
            if (GrandSearch(b, q, color, goal))
                return 1;
        }
    }
    return 0;
}

int CheckWin(Board *b, CellState color)
{
    for (int r = 0; r<ROWS; r++)
        for (int c = 0; c < COLS; c++)
            adj[r][c].count=0;

    for (int i = 0; i < b->linknumb; i++) {
        Link L = b->links[i];
        if (GetBoard(b, L.a.r, L.a.c) != color) continue;
        if (GetBoard(b, L.b.r, L.b.c)!=color) continue;
        Adjacent *A =&adj[L.a.r][L.a.c];
        Adjacent *B = &adj[L.b.r][L.b.c];

        A->v[A->count++] = L.b;
        B->v[B->count++] = L.a;
    }

    for (int r = 0; r < ROWS; r++)
        for (int c = 0; c < COLS; c++)
            visited[r][c] = 0;

    int goal= (color == RED ? ROWS - 1 : COLS - 1);

    if (color == RED) {
        for (int c= 0; c < COLS; c++) {
            if (GetBoard(b, 0, c) == RED) {
                Pos s= {0, c };
                if (GrandSearch(b, s, RED, goal)) return 1;

            }
        }
    }
    else {
        for (int r= 0; r < ROWS; r++) {
            if (GetBoard(b, r, 0) == BLACK) {
                Pos s= {r, 0 };
                if (GrandSearch(b, s, BLACK, goal)) return 1;

            }
        }
    }

    return 0;
}
