#include <stdio.h>
int max_triplet_product(int a[], int n) {
    int result = a[0] * a[1] * a[2];
    for (int i = 0; i < n - 2; i++) {
        for (int j = i + 1; i < n - 1; j++) {
            for (int k = j + 1; k < n; k++) {
                int product = a[i] * a[j] * a[k];
                if (product > result) {
                    result = product;
                }
            }
        }
    }
    return result;
}