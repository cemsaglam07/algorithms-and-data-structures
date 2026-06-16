/*
Write a function to partition an array of integer values in a set of blocks satisfying some.texific properties.
The prototype of the function is the following one:
void partition (int *vet, int n, int k);
The function receives:
An array on integer values vet.
The size of the array n.
An integer value k (smaller or equal to n).
and it partitions the n values stored in vet in k blocks (i.e., subsets) such that:
1. The number of values included in each block varies by at most one.
2. If Si is the sum of the values contained in each block, the variance of the Si values must be minimum (among all
possible partitions of the values).
Please, remind that given k values Si their average and variance can be computed as:
A(Si) = (S1 + S2 + ... + Sk)/k
V (Si) = (∑(Si −mean(Si))2)/(k −1)
For example, let us suppose that vet = 1, 2, 3, 4, 5, n = 5, and k = 2. We have to generate all partitions of vet
with k=2 blocks. A few of these partitions are the following: {(1), (2, 3, 4, 5)}, {(1, 2), (3, 4, 5)}, {(3, 5), (1, 2, 4)}, etc.
For the first one, i.e., {(1), (2, 3, 4, 5)}, the first block has one element and the second block has four elements; thus,
the partition does not satisfy constraint number 1 and must be discarded. For the last one, i.e., {(3, 5), (1, 2, 4)},
S1 = (3 + 5) = 8 and S2 = (1 + 2 + 4) = 7, thus:
A(Si) = (8 + 7)/2 = 7.5
V (Si) = ((8 −7.5)2 + (7 −7.5)2)/(k −1) = (0.25 + 0.25)/1 = 0.5
The program must display the partition of the values in vet for which the value V(Si) is minimum
*/
#include <stdio.h>
#include <stdlib.h>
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

void part(int pos, int k, int n, int* val, int* sol, int curr_var, int* best, int* best_len) {
    if (pos >= n) {
        // check if subsets are correct:
        int* freq = util_calloc(k, sizeof(int));
        for (int i = 0; i < n; i++) {
            if (freq())
            freq[sol[i]]++;
        }
        for (int i = 0; i < k; i++) {
            if (freq[i] == 0) {
                free(freq);
                return;
            }
        }

        // check if it should be discarded:
        // ...
        
    }

}

void part