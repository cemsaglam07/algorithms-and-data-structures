#include <stdio.h>
#include <stdlib.h>

int isCorrect(int vertex, int **matrix, int *colors, int color, int n) {
    for (int i = 0; i < n; i++) {
        if (matrix[vertex][i] && colors[i] == color) {
            return 0;
        }
    }
    return 1;
}

// Cartesian product
int generate_color(int pos, int k, int n, int** val, int* sol) {
    if (pos == k) {
        return 1;
    }
    for (int i = 1; i <= n; i++) {
        if (isCorrect(pos, val, sol, i, k)) {
            sol[pos] = i;
            if (generate_color(pos+1, k, n, val, sol))
                return 1;
            sol[pos] = 0;
        }
    }

    return 0;
}

void color(int **matrix, int n) {
    int *colors = (int*)malloc(n * sizeof(int));
    for (int i = 0; i < n; i++) {
        colors[i] = 0;
    }
    int numColors = 1;

    while (!generate_color(0, matrix, colors, numColors, n)) {
        numColors++;
    }

    printf("Vertex;  Color\n");
    for (int i = 0; i < n; i++) {
        printf("%d\t%d\n", i, colors[i]);
    }

    free(colors);
}

int** readAdjacencyMatrixFromFile(char* filename, int* n) {
    FILE* fin = fopen(filename, "r");
    if (fin == NULL) {
        printf("Error opening file.\n");
        return NULL;
    }

    fscanf(fin, "%d", n);
    int** matrix = (int**)malloc(*n * sizeof(int*));
    for (int i = 0; i < *n; i++) {
        matrix[i] = (int*)malloc(*n * sizeof(int));
        for (int j = 0; j < *n; j++) {
            fscanf(fin, "%d", &matrix[i][j]);
        }
    }

    fclose(fin);
    return matrix;
}

int main() {
    char* filename = "adjmatrix.txt";
    int n = 0;
    int** matrix = readAdjacencyMatrixFromFile(filename, &n);
    if (matrix == NULL) {
        return 1;
    }
    color(matrix, n);

    for (int i = 0; i < n; i++) {
        free(matrix[i]);
    }
    free(matrix);

    return 0;
}
