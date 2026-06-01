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

void perm(int pos, int k, int n, item_t *val, item_t *sol, int *mark, int *count) {
    if ( pos >= k ) {
        display_sol(sol,k);
        (*count)++;
        return;
    }
    for (int i=0; i < n; i++) {
        if (mark[i] == 0 ) { // Item i not used yet
            mark[i] = 1;
            sol[pos] = val[i];
            perm(pos+1,k,n,val,sol,mark,count);
            mark[i] = 0;     // Backtracking
        }
    }
}

void perm_rep(int pos, int k, int n, item_t *val, item_t *sol, int *count) {
    if ( pos >= k ) {
        display_sol(sol,k);
        (*count)++;
        return;
    }
    for (int i=0; i < n; i++) {
        sol[pos] = val[i];
        perm_rep(pos+1,k,n,val,sol,count);
    }
}

void combinations(int pos, int start, int k, int n, item_t *val, item_t *sol, int *count) {
    if (pos >= k) {
        display_sol(*count, sol, k);
        (*count)++;
        return;
    }
    for (int i = start; i < n; i++) {
        sol[pos] = val[i];
        combinations(pos+1,i+1,k,n,val,sol,count);
    }
}

void combinations_rep(int pos, int start, int k, int n, item_t *val, item_t *sol, int *count) {
    if (pos >= k) {
        display_sol(*count, sol, k);
        (*count)++;
        return;
    }
    for (int i = start; i < n; i++) {
        sol[pos] = val[i];
        combinations_rep(pos+1,i,k,n,val,sol,count);
    }
}

void powerset(int pos, int n, item_t *val, item_t *sol, 
              int sol_len, int *count) {
    if (pos >= n) {
        display_sol(*count, sol, sol_len);
        (*count)++;
        return;
    }

    // Exclude element at pos
    powerset(pos + 1, n, val, sol, sol_len, count);

    // Include element at pos
    sol[sol_len] = val[pos];
    powerset(pos + 1, n, val, sol, sol_len + 1, count);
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

