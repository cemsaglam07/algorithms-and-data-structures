#include <stdio.h>
#include <stdlib.h>

// Comparison function for qsort
int compare(const void *a, const void *b) {
    return (*(int *)a - *(int *)b);
}

void cde(int **mat, int r, int c) {
    if (r == 0 || c == 0) return;

    // Flatten matrix and sort
    int n = r * c;
    int* arr = (int *)malloc(n * sizeof(int));
    if (arr == NULL) return;
    int k = 0;
    for (int i = 0; i < r; i++) {
        for (int j = 0; j < c; j++) {
            arr[k++] = mat[i][j];
        }
    }
    qsort(arr, n, sizeof(int), compare);
    
    // Step 4: Count and print distinct elements
    int comma_flag = 1;
    int current = arr[0];
    int count = 1;
    
    for (int i = 1; i < n; i++) {
        if (arr[i] == current) {
            count++;
        } else {
            if (!comma_flag)
                printf(", ");
            printf("%d[%d]", current, count);
            comma_flag = 0;

            current = arr[i];
            count = 1;
        }
    }
    
    // Print last value
    if (!comma_flag)
        printf(", ");
    printf("%d[%d]\n", current, count);

    free(arr);
}