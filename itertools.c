#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
typedef int item_t;

// Implement cartesian product, equivalent to a nested for-loop:
void cartesian_product(int pos, int num_sets, int *set_sizes, item_t **sets, item_t *sol, int *count) {
    if (pos >= num_sets) {
        display_sol(*count, sol, num_sets);
        (*count)++;
        return;
    }
    for (int i = 0; i < set_sizes[pos]; i++) {
        sol[pos] = sets[pos][i];
        cartesian_product(pos + 1, num_sets, set_sizes, sets, sol, count);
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
void powerset(int pos, int n, item_t *val, item_t *sol, int sol_len, int *count) {
    if (pos >= n) {
        display_sol(*count, sol, sol_len);
        (*count)++;
        return;
    }
    powerset(pos+1, n, val, sol, sol_len, count); // Exclude
    sol[sol_len] = val[pos];
    powerset(pos+1, n, val, sol, sol_len+1, count); // Include
}

void find_best_r(int pos, int n, // problem data
                 int *sol, int sol_len, // current state
                 int *best, int *best_len, int *best_value) {
    // Base case: evaluate complete subset
    if (pos == n) {
        int value = evaluate(sol, sol_len);
        if (is_valid(sol, sol_len) && value > *best_value) {
            // Update best solution
            *best_value = value;
            *best_len = sol_len;
            copy_solution(sol, best, sol_len);
        }
        return;
    }

    // Exclude

    find_best_r(pos + 1, n, ..., sol, sol_len, ..., best, best_len, best_value);

    // Include (with optional pruning)
    if (can_include(pos)) {
        sol[sol_len] = pos;
        find_best_r(pos + 1, n, ..., sol, sol_len + 1, ..., best, best_len, best_value);
    }
}

void min_set_cover(int n, item_t* val, item_t* sol, int* count) {
    *count = 0;
    for (int k = 1; k <= n; k++) {
        if (combinations(0, k, n, 0, val, sol, count))
            return 1;
    }
    return 0;
}
