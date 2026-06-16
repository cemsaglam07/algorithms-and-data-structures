/*
Write a recursive function
void generate (char *name, int n);
which stores in the file name all decimal integers of n digits for which:
- the digits of weights 10^0, 10^2, 10^4, 10^6, etc., have an even value (e.g., 0, 2, 4, 6, 8)
- the digits of weights 10^1, 10^3, 10^5, 10^7, etc., have an odd value (e.g., 1, 3, 5, 7, 9)
- the sum of all even digits equals the sum of all odd digits.
For example, with n=4 digits, the following numbers satisfy specified properties: 1430 (with sum 0 + 4 = 3 + 1 = 4),
3652 (with sum 2 + 6 = 5 + 3 = 8), 5676 (with sum 6 + 6 = 7 + 5 = 12).
The solution must prune the recursion tree as soon as possible, i.e., solutions that generate all integer numbers of n
digits and display only the numbers satisfying the requested properties.
*/
#include <stdio.h>
#include <stdlib.h>


void disp_sol(FILE* f, int* sol, int n) {
    for (int i = n - 1; i >= 0; i--)
        fprintf(f, "%d", sol[i]);
    fprintf(f, "\n");
}

void backtrack(FILE* f, int pos, int n, int* sol, int odd_sum, int even_sum) {
    if (pos == n) {
        if (odd_sum == even_sum)
            disp_sol(f, sol, n);
        return;
    }
    int odd = (pos % 2 == 1);
    for (int i = odd; i < 10; i += 2) {
        if (pos == n - 1 && i == 0)
            continue;
        sol[pos] = i;
        if (odd) {
            backtrack(f, pos+1, n, sol, odd_sum + i, even_sum);
        } else {
            backtrack(f, pos+1, n, sol, odd_sum, even_sum + i);
        }
    }
}

void generate (char *name, int n) {
    if (n <= 0) return;
    FILE* f = fopen(name, "w");
    if (f == NULL) {
        perror("fopen");
        exit(EXIT_FAILURE);
    }
    int* sol = malloc(n * sizeof(int));
    if (sol == NULL) {
        perror("malloc");
        exit(EXIT_FAILURE);
    }
    backtrack(f, 0, n, sol, 0, 0);
    fclose(f);
    free(sol);
}