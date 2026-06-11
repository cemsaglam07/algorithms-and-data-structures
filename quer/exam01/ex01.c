#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

int* merge3(int* a, int* b, int* c, int na, int nb, int nc) {
    int n = na + nb + nc;
    int* result = malloc(n * sizeof(int));
    if (result == NULL) {
        perror("malloc");
        exit(EXIT_FAILURE);
    }
    int i = 0, j = 0, k = 0, z = 0;

    while (i < na && j < nb && k < nc) {
        if (a[i] <= b[j] && a[i] <= c[k]) {
            result[z++] = a[i++];
        } else if (b[j] <= a[i] && b[j] <= c[k]) {
            result[z++] = b[j++];
        } else {
            result[z++] = c[k++];
        }
    }

    while (i < na && j < nb) {
        if (a[i] <= b[j]) {
            result[z++] = a[i++];
        } else {
            result[z++] = b[j++];
        }
    }
    while (i < na && k < nc) {
        if (a[i] <= c[k])
            result[z++] = a[i++];
        else
            result[z++] = c[k++];
    }
    while (j < nb && k < nc) {
        if (b[j] <= c[k])
            result[z++] = b[j++];
        else
            result[z++] = c[k++];
    }

    while (i < na)
        result[z++] = a[i++];
    while (j < nb)
        result[z++] = b[j++];
    while (k < nc)
        result[z++] = c[k++];

    return result;
}