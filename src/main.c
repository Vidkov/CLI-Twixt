#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Board.h"
#include "Win.h"


CellState turn= RED;

void spacerip(char* s) {
    size_t n = strlen(s);
    while (n > 0 && (s[n - 1] == '\n' || s[n - 1] == '\r' || s[n - 1] == ' ')) s[--n] = '\0';
    size_t startrip = 0;
    while ((s[startrip] == ' ' || s[startrip] == '\t') && s[startrip]) startrip++;
    if (startrip != 0) memmove(s, s + startrip, strlen(s + startrip) + 1);
}

int intrip(int *something) {
        char *n = strtok(NULL, " ");
        if (!n) return 0;
        *something = atoi(n);
        return 1;
    }

size_t inputcatch(char **str, size_t *cap, FILE *fptr) {
    if (!str || !cap || !fptr) return -1;
    if (!*str)
    {
        *cap= 128;
        *str= malloc(*cap);
        if (!*str) return -1;
    }
    size_t len=0;
    int c;
    while ((c = fgetc(fptr)) != EOF) {
        if (len+1>= *cap) {
            size_t cappy= *cap + (*cap >> 1) + 8;
            char* t= realloc(*str, cappy);
            if (!t) return -1;
            *str= t;
            *cap = cappy;
        }
        (*str)[len++]=(char)c;
        if (c=='\n') break;
    }
    if (len==0 && c==EOF) return -1;
    (*str)[len] = '\0';
    return len;
}

char* linerip() {
    char *s = NULL;
    size_t cap = 0;
    if (inputcatch(&s,&cap,stdin) == (size_t)-1) return NULL;
    spacerip(s);
    return s;
}

void swap() {
    turn = (turn == RED ? BLACK : RED);
}

/*int BoundaryCheck(int r, int c) { //also move to game logic
    return (r>=0 && r<ROWS && c>=0&& c<COLS);
}*/

int Pegged(Board *b, Pos p, CellState mista) {
    CellState s = GetBoard(b, p.r, p.c);
    return s==mista;
}

/*void RemovePeg(Board* b, Pos p) {
    if (!CheckBoard(b, p.r, p.c))
        return;

    SetBoard(b, p.r, p.c, EMPTY);
}*/



void RulesLawyer(Board* b, CellState* turn)
{
    Pos p;

    if (!intrip(&p.r) || !intrip(&p.c)) {
        //   ((mode == 1 || mode == 2) && (!intrip(&q.r) || !intrip(&q.c)))) {
        printf("Input is invalid.\n");
        return;
    }

    if (!CheckBoard(b, p.r, p.c)) {
        printf("Coordinates exceed bounds.\n");
        return;
    }

    /*if (mode == 1) {
        CellState a = GetBoard(b, p.r, p.c);
        CellState b2 = GetBoard(b, q.r, q.c);

        if (!a || !b2) {
            printf("Missing peg.\n");
            return;
        }

        if (a != *turn || b2 != *turn) {
            printf("Peg does not belong to player.\n");
            return;
        }

        if (!AddLink(b, p, q)) {
            printf("Link is illegal and cannot be constructed.\n");
            return;
        }

        printf("Linked.\n");
        return;
    }
    if (mode == 2) {
        if (Delink(b, p, q))
            printf("Unlinked.\n");
        else
            printf("No such link exists.\n");
        return;
    }
    if (mode == 3) {
        RemovePeg(b, p);
        printf("Peg removed.\n");
        return;
    }*/
    if (GetBoard(b, p.r, p.c)) {
        printf("Position already occupied.\n");
        return;
    }

    if ((!p.r || p.r == ROWS - 1) &&
        (!p.c || p.c == COLS - 1)) {
        printf("Corner cannot be played in.\n");
        return;
    }

    if (*turn == RED && (p.c == 0 || p.c == COLS - 1)) {printf("Edge does not belong to player.\n"); return;}
    if (*turn == BLACK && (p.r == 0 || p.r == ROWS - 1)) {printf("Edge does not belong to player.\n");return;}

    SetBoard(b, p.r, p.c, *turn);
    printf("Placed at (%d,%d)\n", p.r, p.c);
    //SetBoard(b, p.r, p.c, *turn);
    Autolink(b, p);
    DisplayBoard(b);
    if (CheckWin(b, *turn)) {
        printf("%s wins! Congratulations!\n", (*turn == RED ? "RED" : "BLACK"));
        DisplayBoard(b);
        exit(0);
    }
    //DisplayBoard(b);
    swap();
}


void menu() {
        printf("\n***Commands***\n1. place r c : Places a peg at row r, column c.\n2. show: Display the entire board.\n3. help: Displays commands again.\n4. quit\n");
            //2. link r1 c1 r2 c2 : Links two pegs at row r1, column c1 and at row r2, column c2.\n
            
            //\n4. unlink r1 c1 r2 c2: Unlinks pegs\n5. remove r c: removes peg\n

        printf("*******\n\n");
    }

int main() {
    Board* b= CreateBoard();
    if (!b) {printf("Board creation failed.\n"); return 1;}

    printf("\n***Welcome to Twixt!***\n");
    menu();
    DisplayBoard(b);
        for (;;) {
            printf("\nCurrent turn: %s\n", (turn==RED? "RED" : "BLACK"));
        printf("Place your input: ");

        char* input = linerip();
        if (!input) break;
        if (input[0] == '\0') {free(input); continue; }

        char* ch= strtok(input, " ");
        if (!ch) {free(input);continue;}

        if (!strcmp(ch, "quit")) { free(input); break; }

        else if (!strcmp(ch, "help")) {
            menu();
            free(input);
            continue;
        }
        else if (!strcmp(ch,"show")) {
            DisplayBoard(b);
            free(input);
            continue;
        }
        else if (!strcmp(ch, "place")) {

            RulesLawyer(b, &turn);
            free(input);
            continue;
        }
        /*else if (!strcmp(ch, "link")) {
            RulesLawyer(1, b, &turn);
            free(input);
            continue;
        }
        else if (!strcmp(ch, "unlink")) {
            RulesLawyer(2, b, &turn);
        }
        else if (!strcmp(ch, "remove")) {
            RulesLawyer(3, b, &turn);
        }*/

        else {
            printf("Unknown command.\n");
            free(input);
            continue;
    }
  }
    FreeBoard(b);
}
