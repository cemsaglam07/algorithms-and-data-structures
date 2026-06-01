#include <stdio.h>
#include <stdlib.h>

int rowsEqual(char **mat, int r1, int r2, int c) {
    for (int j = 0; j < c; j++) {
        if (mat[r1][j] != mat[r2][j]) {
            return 0;
        }
    }
    return 1;
}

int colsEqual(char **mat, int c1, int c2, int r) {
    for (int i = 0; i < r; i++) {
        if (mat[i][c1] != mat[i][c2]) {
            return 0;
        }
    }
    return 1;
}

void copyRow(char** mat, int src, int dst, int c) {
    for (int j = 0; j < c; j++) {
        mat[dst][j] = mat[src][j];
    }
}

void copyCol(char **mat, int src, int dst, int r) {
    for (int i = 0; i < r; i++) {
        mat[i][dst] = mat[i][src];
    }
}

char** compress(char** mat, int *r, int *c) {
    int uniqueRows = 0;
    int isDuplicate;
    
    // Phase 1: Remove duplicate rows
    for (int i = 0; i < *r; i++) {
        isDuplicate = 0;
        // Must start from j = 0 since duplicates are already removed.
        for (int j = 0; j < uniqueRows; j++) {
            if (rowsEqual(mat, i, j, *c)) {
                isDuplicate = 1;
                break;
            }
        }
        if (!isDuplicate) {
            if (i != uniqueRows) {
                copyRow(mat, i, uniqueRows, *c);
            }
            uniqueRows++;
        }
    }
    *r = uniqueRows;
    
    int uniqueCols = 0;
    
    // Phase 2: Remove duplicate columns
    for (int i = 0; i < *c; i++) {
        isDuplicate = 0;
        for (int j = 0; j < uniqueCols; j++) {
            if (colsEqual(mat, i, j, *r)) {
                isDuplicate = 1;
                break;
            }
        }
        if (!isDuplicate) {
            if (i != uniqueCols) {
                copyCol(mat, i, uniqueCols, *r);
            }
            uniqueCols++;
        }
    }
    *c = uniqueCols;
    
    return mat;
}