/*
Write a C program solving the "magic square" problem.

A "magic square" of size equal to n is a (n x n) matrix of
integers containing only integer numbers from 1 to (n x n),
such that the sum of those values on all rows, on all columns,
and on the two diagonals is the same.

The program has to receive two parameters on the command line:
* an integer value n
* a file name
and it has to store one magic square of size n on the file.

Example
-------

If we suppose to run the program with the following two parameters
3 square.txt
it has to store in the file the following matrix:

8 3 4
1 5 9
6 7 2

which includes all numbers from 1 to 9 (3x3) and satisfies the requested
criteria (all the above mentioned sums are equal to 15).

EXTRA

A standard approach may not be able to find a solution for square with n > 3.
One possible optimization that you may implement is to consider that the sum of all
rows, columns, diagonals has a specific value that depends on n.
Let’s call it the magic constant m:
    
$$
m = n (n^2 + 1) /2
$$
    
In the case of a square of size 3, the magic constant is m = 15.
    
Using this information you can force your program to discard those partial solutions that do not
satisfy this constraint.
    
For example:

1 2 3
4 . .
. . .
    
Will not be part of a valid solution, as the sum of the values on the first row is 6 != 15.


*/

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#define N 3

void magic(int** matrix, int size);
int magic_r(int val[],int sol[], int mark[], int n, int count, int pos);
void print_sol(int sol[], int n);
int check_sol(int sol[], int n);


int magic_r(int val[], int sol[], int mark[], int n, int count, int pos) {
    if (pos >= n) {

        // Constraints
        if (check_sol(sol, n)) {
            print_sol(sol, n);
            return count + 1;
        }

        return count;
    }
    for (int i = 0; i < n; i++) {
        if (mark[i] == 0) {
            mark[i] = 1;
            sol[pos] = val[i];
            count = magic_r(val,sol,mark,n,count,pos+1); 
            mark[i] = 0;
        }
    }
    return count;
}

void magic(int** matrix, int size) {
    int sol[N*N] = {0};
    int val[N*N];
    int mark[N*N];
    for (int i = 0; i < N * N; i++) {
        val[i] = i + 1;
        mark[i] = 0;
    }
    int count = magic_r(val, sol, mark, N * N, 0, 0);
    printf("Solutions: %d\n", count);

}

int check_sol(int sol[], int n) {
    // Check first row and determine a common sum:
    int res = 0;
    for (int i = 0; i < n; i++) {
        res += sol[i];
    }
    // Check other rows:
    for (int r = 1; r < n; r++) {
        int tmp = 0;
        for (int c = 0; c < n; c++) {
            tmp += sol[r * n + c];
        }
        if (tmp != res) {
            return 0;
        }
    }
    // Check other columns:
    for (int c = 0; c < n; c++) {
        int tmp = 0;
        for (int r = 0; r < n; r++) {
            tmp += sol[r * n + c];
        }
        if (tmp != res) {
            return 0;
        }
    }
    // Check main diagonals:
    int left_diag = 0;
    int right_diag = 0;
    for (int i = 0; i < n; i++) {
        left_diag += sol[i * n + i];
        right_diag += sol[i * n + n - 1 - i];
    }
    if (left_diag != res || right_diag != res) {
        return 0;
    }
    return 1;
}

void print_sol(int sol[], int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            printf("%d", sol[i]);
        }
        printf("\n");
    }
}
int main() {
    int matrix[N][N];
    magic(matrix, N);
    return 0;
}