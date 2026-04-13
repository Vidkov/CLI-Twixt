#include "board.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int same(Pos a, Pos b) { return a.r == b.r && a.c == b.c; }

static int Reindex(int r, int c) {
    return r*COLS +c;
}

static void Reorder(Pos *x, Pos* y) {
    if (((x->r )> (y->r))||((x->r == y->r) && (x->c > y->c))) {
        Pos t=*x;
        *x=*y;
        *y= t;
    }
}

static void Grow(Board *b) {
    if (b->linknumb < b->linkpot) return;
    int n = (b->linkpot == 0 ? 4 : b->linkpot * 2);
    Link* t = realloc(b->links, n * sizeof(Link));
    if (!t) { printf("Memory error.\n"); exit(1); }
    b->links = t;
    b->linkpot = n;
}

void Autolink(Board *b, Pos p)
{
    static int dr[8] = {1, 1, -1, -1, 2, 2, -2, -2};
    static int dc[8] = {2, -2, 2, -2, 1, -1, 1,-1};
    CellState player = GetBoard(b,p.r,p.c);
    if (!player) return;
    for (int i=0;i<8 ;i++) {
        int nr = p.r+ dr[i];
        int nc = p.c+ dc[i];
        if (!CheckBoard(b, nr, nc)) continue;
        if (GetBoard(b, nr, nc)==player) {
            Pos q = {nr,nc};
            AddLink(b,p,q);
        }
    }
}

static int OffsetCheck(Pos a,Pos b) {
    if (a.r == b.r && a.c == b.c) return 0;
    return 1;
}

static int Reorient(Pos a, Pos b, Pos c) {
    long long v= (long long)((long long)(b.c- a.c)*(c.r-b.r) -(long long)(b.r - a.r) * (c.c - b.c));
    if (v == 0) return 0;
    return (v>0? 1:2);
}

static int Coline(Pos a, Pos b, Pos c) {
    if (b.r<a.r && b.r<c.r) return 0;
    if (b.r>a.r && b.r>c.r) return 0;
    if (b.c<a.c && b.c<c.c) return 0;
    if (b.c>a.c && b.c>c.c) return 0;
    return 1;
}

Board* CreateBoard() {
    Board* b= malloc(sizeof(Board));
    if (!b) return NULL;

    b->cells= calloc(ROWS*COLS, sizeof(CellState));
    if (!b->cells) { free(b); return NULL; }

    b->links= NULL;
    b->linknumb= 0;
    b->linkpot= 0;
    return b;
}

void FreeBoard(Board *b) {
    if (!b) return;
    free(b->cells);
    free(b->links);
    free(b);
}

int CheckBoard(Board *b, int x, int y) {
    if (x<0 || y<0) return 0;
    if (x>=ROWS || y>=COLS) return 0;
    return 1;
}

CellState GetBoard(Board *b, int x, int y) { if (!CheckBoard(b,x,y)) return EMPTY; return b->cells[Reindex(x, y)];}

void SetBoard(Board *b, int x, int y, CellState c ) {
    if (!CheckBoard(b,x, y)) return;
    b->cells[Reindex(x, y)] = c;
}

int CheckLink(Board* b, Pos x, Pos y) {
    Reorder(&x, &y);
    for (int i=0;i<b->linknumb;i++) {
        Link l= b->links[i];
        if (l.a.r== x.r && l.a.c == x.c && l.b.r==y.r && l.b.c== y.c)
            return 1;
    }
    return 0;
}

int AddLink(Board* b, Pos x, Pos y) {
    Reorder(&x, &y);
    if (!OffsetCheck(x, y)) return 0;
    if (CheckLink(b, x, y)) return 0;
    for (int i = 0; i < b->linknumb; i++) {
        Link l = b->links[i];
        if (CrossLink(x, y, l.a, l.b)) return 0;
    }
    Grow(b);
    b->links[b->linknumb].a = x;
    b->links[b->linknumb].b = y;
    b->linknumb++;
    return 1;
}

int CrossLink(Pos p1, Pos p2, Pos q1, Pos q2) {
    if ((p1.r == q1.r && p1.c == q1.c) || (p1.r == q2.r && p1.c == q2.c) ||(p2.r == q1.r && p2.c == q1.c) || (p2.r == q2.r && p2.c == q2.c))
        return 0;
    int o1 = Reorient(p1, p2, q1);
    int o2 = Reorient(p1, p2, q2);
    int o3 = Reorient(q1, q2, p1);
    int o4= Reorient(q1, q2, p2);
    if (o1 != 0 && o2 != 0 && o3 != 0 && o4 != 0)  if (o1 != o2 && o3 != o4) return 1;
    if (o1 == 0 && Coline(p1, q1, p2)) return 0;
    if (o2 == 0 && Coline(p1, q2, p2)) return 0;
    if (o3 == 0 && Coline(q1, p1, q2)) return 0;
    if (o4 == 0 && Coline(q1, p2, q2)) return 0;
    return 0;
}



void DisplayBoard(Board* b) {
    printf("\n    ");
    for (int c = 0; c < COLS; c++) printf("%2d ", c);
    printf("\n\n");

    for (int r = 0; r < ROWS; r++) {
        printf("%2d  ", r);
        for (int c = 0; c < COLS; c++) {
            CellState s = GetBoard(b, r, c);
            char g;
            if (!s) g = '.';
            else if (s == RED) g = 'R';
            else g = 'B';

            int redvic = (r == 0 || r == ROWS - 1); 
            int blackvic = (c == 0 || c == COLS - 1);
            if (redvic) printf("{%c}", g);
            else if (blackvic) printf("[%c]", g);
            else printf(" %c ", g);
        }

        printf("\n");
    }

    printf("\nLinks (%d):\n", b->linknumb);
    for (int i = 0; i < b->linknumb; i++)
        printf("(%d,%d) - (%d,%d)\n",
            b->links[i].a.r, b->links[i].a.c,
            b->links[i].b.r, b->links[i].b.c);
    printf("\n");
}

/*int Delink(Board* b, Pos p, Pos q) {
        Reorder(&p, &q);



        for (int i= 0;i<b->linknumb; i++) {
            Link l= b->links[i];
            if (l.a.r== p.r && l.a.c == p.c &&
                l.b.r== q.r && l.b.c == q.c) {

                for (int k = i + 1; k < b->linknumb; k++)
                    b->links[k - 1] = b->links[k];

                b->linknumb--;
                return 1;
            }
        }
        return 0;
    }*/

