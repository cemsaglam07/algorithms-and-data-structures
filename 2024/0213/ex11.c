#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#define R 3
#define C 5

void avg (int matI[R][C], float matO[R][C]) {
    int i, j;
    for (int r = 0; r < R; r++) {
        for (int c = 0; c < C; c++) {
            int sum = matI[r][c];
            int n = 1;
            for (i = r+1, j = c+1; i < R && j < C; i++, j++, n++) { // right-down
                sum += matI[i][j];
            }
            for (i = r+1, j = c-1; i < R && j >= 0; i++, j--, n++) { // left-down
                sum += matI[i][j];
            }
            for (i = r-1, j = c-1; i >= 0 && j >= 0; i--, j--, n++) { // left-up
                sum += matI[i][j];
            }
            for (i = r-1, j = c+1; i >= 0 && j < C; i--, j++, n++) { // right-up
                sum += matI[i][j];
            }
            matO[r][c] = sum / (float) n;
        }
    }
}