#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

char** array_to_histogram (int *vet, int n) {
    char** h = (char**) malloc(n * sizeof(char*));
    if (h == NULL) {
        perror("malloc");
        return NULL;
    }
    for (int i = 0; i < n; i++) {
        int row_size = vet[i];
        h[i] = (char*) malloc(row_size * sizeof(char));
        if (h[i] == NULL) {
            perror("malloc");
            return NULL;
        }
        for (int j = 0; j < row_size; j++) {
            h[i][j] = '*';
        }
    }
    return h;
}