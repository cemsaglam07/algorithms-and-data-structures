/*
On a chess board, a peculiar chess piece can move from one cell to another of a different color, i.e., from a white cell
to a back one or vice versa. When it moves, it can reach cells at a distance of one (adjacent cells), at a distance of
two (cells adjacent to the one adjacent), and cells at a distance of three. Initially, the piece is positioned in a specific
cell of coordinates [r, c] in a square board of size n. Write the C function:

int visit (int **board, int n, int r, int c);

That makes the piece touch once and only once all the board’s cells, starting from position board[r][c] so that the
cost to move the piece is minimized. We can evaluate the cost of moving the piece as follows: Each move to a cell at
a distance of 3 costs 0.1, each move to a cell at a distance 2 costs 0.2, and each move to a cell at a distance 1 costs
0.3. The entire path’s cost is the sum of the cost of all singular moves.
In other words, it is necessary to find the path, including the maximum number of moves at a distance of three and
the minimum number of moves at a distance of one.
The entire path’s cost is the sum of the cost of all singular moves. In other words, it is necessary to find the path,
including the maximum number of moves at a distance of three and the minimum number of moves at a distance of
one. The function must assign to each cell of the board an integer value starting from zero (for cell [r][c]) and
indicating for each cell the number of the moves performed to reach it within the path. Moreover, the function has to
return a float value indicating the cost of such a path. If no path is found, the function must return zero, and the
content of the board can be considered as undefined.
*/

#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

static int abs_int(int x) {
    return x < 0 ? -x : x;
}

static int max_int(int a, int b) {
    return a > b ? a : b;
}

static int in_board(int n, int r, int c) {
    return r >= 0 && r < n && c >= 0 && c < n;
}

static int different_color(int r1, int c1, int r2, int c2) {
    return (r1 + c1) % 2 != (r2 + c2) % 2;
}

static int move_cost(int dist) {
    return 4 - dist;
}

static int **alloc_matrix(int n) {
    int **m = malloc(n * sizeof(int *));
    if (m == NULL) {
        perror("malloc");
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < n; i++) {
        m[i] = malloc(n * sizeof(int));
        if (m[i] == NULL) {
            perror("malloc");
            exit(EXIT_FAILURE);
        }
    }

    return m;
}

static void free_matrix(int **m, int n) {
    for (int i = 0; i < n; i++)
        free(m[i]);
    free(m);
}

static void copy_board(int **dst, int **src, int n) {
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            dst[i][j] = src[i][j];
}

static void init_board(int **board, int n, int value) {
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            board[i][j] = value;
}

static int better_solution(int cost, int n3, int n1, int bestCost, int bestN3, int bestN1 ) {
    if (cost < bestCost)
        return 1;
    if (cost > bestCost)
        return 0;
    if (n3 > bestN3) // Prefer more distance-3 moves.
        return 1;
    if (n3 < bestN3) // If still tied, prefer fewer distance-1 moves.
        return 0;
    return n1 < bestN1;
}

static void visit_r(int **board, int **bestBoard, int n, int row, int col, int pos, int cost,
                    int n3, int n1, int *found, int *bestCost, int *bestN3, int *bestN1) {
    if (*found && cost > *bestCost)
        return;

    // Base case condition:
    if (pos >= n * n) {
        // Save result and return
        if (!*found || better_solution(cost, n3, n1, *bestCost, *bestN3, *bestN1)) {
            *found = 1;
            *bestCost = cost;
            *bestN3 = n3;
            *bestN1 = n1;
            copy_board(bestBoard, board, n);
        }
        return;
    }
    for (int dist = 3; dist >= 1; dist--) {
        for (int dr = -dist; dr <= dist; dr++) {
            for (int dc = -dist; dc <= dist; dc++) {
                // constraint violation: continue
                if ((dr == 0 && dc == 0) || (max_int(abs_int(dr), abs_int(dc)) != dist))
                    continue;
                int newRow = row + dr;
                int newCol = col + dc;
                if (!in_board(n, newRow, newCol) || !different_color(row, col, newRow, newCol) || board[newRow][newCol] != -1)
                    continue;

                // make choice
                board[newRow][newCol] = pos;

                // backtrack with updated param
                visit_r(board, bestBoard, n, newRow, newCol, pos + 1, cost + move_cost(dist), n3 + (dist == 3),
                        n1 + (dist == 1), found, bestCost, bestN3, bestN1);

                // undo choice
                board[newRow][newCol] = -1;
            }
        }
    }
}

float visit(int** board, int n, int r, int c) {
    if (board == NULL || n <= 0 || !in_board(n, r, c))
        return 0.0f;

    int **bestBoard = alloc_matrix(n);
    init_board(board, n, -1);
    init_board(bestBoard, n, -1);

    board[r][c] = 0;

    int found = 0;
    int bestCost = INT_MAX;
    int bestN3 = -1;
    int bestN1 = INT_MAX;

    visit_r(board, bestBoard, n, r, c, 1, 0, 0, 0, &found, &bestCost, &bestN3, &bestN1);

    if (!found) {
        free_matrix(bestBoard, n);
        return 0.0f;
    }

    copy_board(board, bestBoard, n);
    free_matrix(bestBoard, n);

    return bestCost / 10.0f;
}