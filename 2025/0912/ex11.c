#include <stdio.h>
#include <stdlib.h>

/*
Write the following C function:
char **compress (char **mat, int r, int c);
This receives the matrix (mat) and its size (r rows and c columns) as parameters. The function compresses the matrix
(in place) by removing first the duplicate rows and then the duplicate columns, and preserving for both of them the
first occurrence. The resulting matrix should only contain unique rows and columns. The function must return the
resulting matrix with the new values of r and c.
For example, if the input matrix is the following (with five rows and six columns, i.e., r=5 and c=6):
1 2 3 4 5 1
1 2 3 4 5 1
6 7 8 9 0 6
6 7 8 9 0 6
1 3 5 7 9 1
The compressed output matrix is:
1 2 3 4 5
6 7 8 9 0
1 3 5 7 9
whereas all other elements are uninterested (and the new values of r and c are 3 and 5).
Write the entire function using standard C libraries, but implement all required personal libraries. Modularize the
function adequately and report a brief description of the data structure and the logic adopted in plain English. Unclear
or awkward code, complex or impossible to understand, will be penalized in terms of the final evaluation.
*/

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