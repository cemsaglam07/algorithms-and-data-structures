/*
Declare min_set_cover function
count = 0
loop size 1 to number_of_covers:
    if backtrack(start=0, depth=0, size=size) return true

Declare backtrack:
    if depth = target_size:
        if (constraint satisfied):
            *count = target_size;
            return true
        return 0
    loop c = start to number_of_covers:
        covers[depth] = c;
        if backtrack(start=0, depth=0, target_size=target_size):
            return true
    return false

Declare constraint:
for each set:
    for each cover:
        not covered breaks
*/

#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

void print_solution(int sol[], int count) {
    printf("{ ");
    for (int i = 0; i < count; i++) {
        printf("%d", sol[i]);
        if (i < count - 1)
            printf(", ");
    }
    printf(" }\n");
}

int valid_solution(int** mat, int swtch, int bulb, int sol[], int count) {
    for (int b = 0; b < bulb; b++) {
        int toggles = 0;
        for (int i = 0; i < count; i++) {
            int s = sol[i];
            if (mat[s][b] == 1) {
                toggles++;
            }
        }
        if (toggles % 2 == 0) // If turned off (not covered)
            return 0;
    }
    return 1;
}

int backtrack(int** mat, int swtch, int bulb, int sol[],
              int* count, int start, int depth, int target_size) {
    if (depth == target_size) {
        if (valid_solution(mat, swtch, bulb, sol, target_size)) {
            *count = target_size;
            return 1;
        }
        return 0;
    }
    for (int c = start; c < swtch; c++) {
        sol[depth] = c;
        if (backtrack(mat, swtch, bulb, sol, count, c + 1, depth + 1, target_size)) {
            return 1;
        }
    }
    return 0;
}

void switches(int** mat, int swtch, int bulb) {
    int count = 0;
    int* sol = (int*) malloc(swtch * sizeof(int));
    if (sol == NULL) {
        perror("malloc");
        exit(EXIT_FAILURE);
    }
    for (int size = 1; size <= swtch; size++) {
        if (backtrack(mat, swtch, bulb, sol, &count, 0, 0, size)) {
            print_solution(sol, size);
            free(sol);
            return;
        }
    }
    printf("Impossible.\n");
    free(sol);
}