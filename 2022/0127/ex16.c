#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <limits.h>
#include <string.h>

typedef struct cell {
    int data;
    int row;
    int col;
} cell;

int dr[8] = {-1, -1, -1,  0, 0,  1, 1, 1};
int dc[8] = {-1,  0,  1, -1, 1, -1, 0, 1};

void* util_malloc(size_t size) {
    void* p = malloc(size);
    if (p == NULL) {
        perror("malloc");
        exit(EXIT_FAILURE);
    }
    return p;
}

void* util_calloc(size_t num, size_t size) {
    void* p = calloc(num, size);
    if (p == NULL) {
        perror("calloc");
        exit(EXIT_FAILURE);
    }
    return p;
}

void copy_path(cell* a, cell* b, int n) {
    for (int i = 0; i < n; i++) {
        b[i].data = a[i].data;
        b[i].row = a[i].row;
        b[i].col = a[i].col;
    }
}

int is_better(int f, int curr_sum, int best_sum, int best_len, int k) {
    if (curr_sum > best_sum)
        return 1;
    if (curr_sum < best_sum)
        return 0;
    if (f == 0)
        return k < best_len;
    return k > best_len;
}

void find_best_r(int k, int r, int c, int f, int** mat, int* visited,
                cell* sol, int row, int col, int curr_sum,
                cell* best, int* best_sum, int* best_len) {

    // make choice (do it first bc it will not add otherwise)
    visited[row * c + col] = 1;
    sol[k].data = mat[row][col];
    sol[k].row = row;
    sol[k].col = col;
    curr_sum += mat[row][col];

    // base case: reached r - 1, c - 1
    if (row == r - 1 && col == c - 1) {
        if (is_better(f, curr_sum, *best_sum, *best_len, k)) {
            *best_sum = curr_sum;
            *best_len = k;
            copy_path(sol, best, k);
        }
        return;
    }
    

    // update params and backtrack
    for (int d = 0; d < 8; d++) {
        int i = row + dr[d];
        int j = col + dc[d];
        if (i < 0 || i >= r || j < 0 || j >= c || visited[i * c + j])
            continue;
        find_best_r(k+1, r, c, f, mat, visited, sol, i, j, curr_sum, best, best_sum, best_len);
    }

    // undo choice
    visited[row * c + col] = 0;
}

void disp_sol(cell* best, int best_sum, int best_len) {
    for (int i = 0; i < best_len; i++)
        printf("[%d,%d]%d - ", best[i].row, best[i].col, best[i].data);
    printf("sum = %d\n", best_sum);
}

void mat_visit(int** mat, int r, int c, int f) {
    if (r <= 0 || c <= 0)
        return;
    int* visited = util_calloc(r * c, sizeof(int));
    cell* sol = util_malloc(r * c * sizeof(cell));
    cell* best = util_malloc(r * c * sizeof(cell));
    int best_len = 0, best_sum = INT_MIN;
    find_best_r(0, r, c, f, mat, visited, sol, 0, 0, 0, best, &best_sum, &best_len);
    disp_sol(best, best_sum, best_len);
    free(visited);
    free(sol);
    free(best);
}