#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <limits.h>
#include <string.h>
typedef int item_t;

/*
def backtrack(params):
    if base_case_condition:
        save_result
        return

    for choice in choices:
        if violates_constraints:
            continue

        make_choice
        backtrack(updated_params)
        undo_choice  # Backtracking Step
*/
void* util_calloc(size_t num, size_t size);
void* util_malloc(size_t size);

// Implement cartesian product, equivalent to a nested for-loop:
void cartesian_product(int pos, int k, int* n, item_t** val, item_t *sol, int *count) {
    if (pos >= k) { // k = number of sets
        display_sol(*count, sol, k);
        (*count)++;
        return;
    }
    for (int i = 0; i < n[pos]; i++) { // n[] = set-sizes array
        sol[pos] = val[pos][i];
        cartesian_product(pos+1, k, n, val, sol, count);
    }
}

void perm(int pos, int k, int n, int *mark, item_t *val, item_t *sol, int* count) {
    if (pos >= k) {
        display_sol(sol,k);
        (*count)++;
        return;
    }
    for (int i=0; i < n; i++) {
        if (mark[i] == 0 ) { // Item i not used yet
            mark[i] = 1;
            sol[pos] = val[i];
            perm(pos+1, k, n, mark, val, sol, count);
            mark[i] = 0;     // Backtracking
        }
    }
}

void perm_rep(int pos, int k, int n, item_t *val, item_t *sol, int *count) {
    if (pos >= k) {
        display_sol(sol,k);
        (*count)++;
        return;
    }
    for (int i=0; i < n; i++) {
        sol[pos] = val[i];
        perm_rep(pos+1, k, n, val, sol, count);
    }
}

void combinations(int pos, int k, int n, int start, item_t *val, item_t *sol, int *count) {
    if (pos >= k) {
        display_sol(*count, sol, k);
        (*count)++;
        return;
    }
    for (int i = start; i < n; i++) {
        sol[pos] = val[i];
        combinations(pos+1, k, n, i+1, val, sol, count);
    }
}

void combinations_rep(int pos, int k, int n, int start, item_t *val, item_t *sol, int *count) {
    if (pos >= k) {
        display_sol(*count, sol, k);
        (*count)++;
        return;
    }
    for (int i = start; i < n; i++) {
        sol[pos] = val[i];
        combinations_rep(pos+1, k, n, i, val, sol, count);
    }
}

// Backtracking - Powerset - Binary Tree Like?
void powerset(int pos, int k, int n, item_t *val, item_t *sol, int *count) {
    if (pos >= n) {
        display_sol(*count, sol, k);
        (*count)++;
        return;
    }
    powerset(pos+1, k, n, val, sol, count); // Exclude
    sol[k] = val[pos];
    powerset(pos+1, k+1, n, val, sol, count); // Include
}

void find_best_r(int pos, int k, int n, int *sol, int *best, int *best_len, int *best_value) {
    if (pos >= n) {
        int value = evaluate(sol, k);
        if (is_valid(sol, k) && value > *best_value) {
            // Update best solution
            *best_value = value;
            *best_len = k;
            display_sol(sol, best, k);
        }
        return;
    }
    find_best_r(pos + 1, k, n, sol, best, best_len, best_value); // Exclude
    if (can_include(pos)) {
        sol[k] = pos;
        find_best_r(pos + 1, k + 1, n, sol, best, best_len, best_value); // Include (with optional pruning)
    }
}

int min_set_cover(int n, item_t* val, item_t* sol, int* count) {
    *count = 0;
    for (int k = 1; k <= n; k++) {
        if (combinations(0, k, n, 0, val, sol, count))
            return 1;
    }
    return 0;
}

void partition_sol(int* val, int* sol, int k, int n) {
    for (int i = 0; i < k; i++) {
        printf("{");
        for (int j = 0; j < n; j++)
            if (sol[j] == i)
                printf("%d ", val[j]);
        printf("}");
    }
    printf("\n");
}

void partition(int pos, int k, int n, int* val, int* sol, int* count) {
    if (pos >= n) {
        // Verify there are no empty subsets (k subsets)
        int *freq = util_calloc(k, sizeof(int));
        for (int i = 0; i < n; i++)
            freq[sol[i]]++;
        for (int i = 0; i < k; i++) {
            if (freq[i] == 0) {
                free(freq);
                return;
            }
        }
        free(freq);
        // Display solution
        (*count)++;
        disp_sol(sol, k, n);
        return;
    }
    for (int i = 0; i < k; i++) {
        sol[pos] = i;
        partition(pos+1, k, n, val, sol, count);
    }
}

typedef struct cell {
    int data;
    int row;
    int col;
} cell;

int dr[8] = {-1, -1, -1,  0, 0,  1, 1, 1};
int dc[8] = {-1,  0,  1, -1, 1, -1, 0, 1};

void percolation(int k, int r, int c, int** map, int* visited,
                cell* sol, int row, int col, int curr_value,
                cell* best, int* best_value, int* best_len) {
    visited[row * c + col] = 1;
    sol[k].data = map[row][col];
    sol[k].row = row;
    sol[k].col = col;
    curr_value += map[row][col];
    if (row == r - 1 && col == c - 1) {
        if (is_better(curr_value, *best_value, *best_len, k)) {
            *best_value = curr_value;
            *best_len = k;
            copy_path(sol, best, k);
        }
        return;
    }
    for (int d = 0; d < 8; d++) {
        int i = row + dr[d];
        int j = col + dc[d];
        if (i < 0 || i >= r || j < 0 || j >= c || visited[i * c + j])
            continue;
        percolation(k+1, r, c, map, visited, sol, i, j, curr_value, best, best_value, best_len);
    }
    visited[row * c + col] = 0;
}
