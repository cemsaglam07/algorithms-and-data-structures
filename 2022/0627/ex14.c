/*
In the chess game, a knight moves on the board drawing L letters as in the left-hand side figure.
Moreover, in the chess game each piece (pawn, knight, bishop, rook, queen, and king) has a specific value (e.g., 1 for
a pawn, 3 for a knight, etc.). Empty cells are assigned a zero value.
Write the iterative (non-recursive) C function:
void knight (int mat[N][N], int &r, int &c);
which, given the integer matrix mat, returns in r and c the coordinates of the empty cell of the matrix in which a
knight can be placed such that the sum of the values of all pieces it can reach in one single move is maximum. N is a
constant value (e.g., 8, 10, etc.).
Write the entire program using standard C libraries but implement all required personal libraries. Modularize the
program adequately, and report a brief description of the data structure and the logic adopted in plain English.
Unclear or awkward programs, complex or impossible to understand, will be penalized in terms of the final evaluation.
*/
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <limits.h>
#define N 8

int dr[] = {-2, -1, 1, 2, 2, 1, -1, -2};
int dc[] = {1, 2, 2, 1, -1, -2, -2, -1};

static int in_range(int r, int c) {
    return r >= 0 && r < N && c >= 0 && c < N;
}

void knight(int mat[N][N], int* r, int* c) {
    int max_value = INT_MIN;
    *r = -1;
    *c = -1;
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (mat[i][j] != 0)
                continue;
            int val = 0;
            for (int d = 0; d < 8; d++) {
                if (in_range(i + dr[d], j + dc[d]))
                    val += mat[i + dr[d]][j + dc[d]];
            }
            if (val > max_value) {
                max_value = val;
                *r = i;
                *c = j;
            } 
        }
    }
}