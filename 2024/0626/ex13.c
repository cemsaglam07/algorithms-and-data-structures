#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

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

void acronym(char* nameI, char* nameO) {
    FILE* fin = fopen(nameI, "r");
    FILE* fout = fopen(nameI, "w");
    if (fin == NULL || fout == NULL) {
        perror("cannot read file");
        fclose(fin);
        fclose(fout);
        exit(EXIT_FAILURE);
    }
    int n;
    
}
