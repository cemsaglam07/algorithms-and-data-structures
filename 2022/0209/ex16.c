/* An array of float of length equal to n is given. Each float represents a bank account cash flow,
i.e. a deposit, when positive, or a withdraw, when negative. Given a specific order of those cash
flow operations, for each of them, we define current balance the value resulting from the addition
of the previous balance with the current cash flow. The initial balance is equal to zero. Given an
order of the cash flow operations there is a maximum and minimum current balances, even if the final
balance is (obviously) always the same. Write a C program that, using a recursive algorithm, is able
to find an order such that the difference between the maximum and the minimum current balance is a
minimum. The function has to return this order in the original array of bank cash flow movements. */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <float.h>

void* util_malloc(size_t size) {
    void* p = malloc(size);
    if (p == NULL) {
        perror("malloc");
        exit(EXIT_FAILURE);
    }
    return p;
}

void* util_calloc(size_t num, size_t size) {
    void* p = calloc(num, size);
    if (p == NULL) {
        perror("calloc");
        exit(EXIT_FAILURE);
    }
    return p;
}

int evaluate(int* sol, int k) {
    if (k <= 0)
        return 0;
    int max = INT_MIN, min = INT_MAX, balance = 0;
    for (int i = 0; i < k; i++) {
        balance += sol[i];
        if (balance > max)
            max = balance;
        if (balance < min)
            min = balance;
    }
    return max - min;
}

void copy_arr(int* a, int* b, int n) {
    for (int i = 0; i < n; i++)
        b[i] = a[i];
}

void perm(int pos, int k, int n, int* mark, float* val, float* sol, float* best, float* best_value) {
    if (pos >= k) {
        int value = evaluate(sol, k);
        if (value < *best_value) {
            *best_value = value;
            copy_arr(sol, best, k);
        }
        return;
    }
    for (int i = 0; i < n; i++) {
        if (mark[i] == 0) {
            mark[i] = 1;
            sol[pos] = val[i];
            perm(pos+1, k, n, mark, val, sol, best, best_value);
            mark[i] = 0;
        }
    }
}

void disp_sol(float* best, float best_value, int n) {
    printf("(");
    for (int i = 0; i < n; i++) {
        if (best[i] < 0)
            printf("-%.2f, ", -best[i]);
        else
            printf("%.2f, ", best[i]);
    }
    printf(")\n");
}

int* balance(float* flow, int n) {
    float* sol = util_malloc(n * sizeof(float));
    float* best = util_malloc(n * sizeof(float));
    int* mark = util_calloc(n, sizeof(int));
    float best_value = FLT_MAX;
    perm(0, n, n, mark, flow, sol, best, &best_value);
    disp_sol(best, best_value, n);
    return 0;
}