#include <stdio.h>
#include <stdlib.h>

void *util_malloc(size_t size) {
    void *p = malloc(size);
    if (p == NULL) {
        perror("malloc");
        exit(EXIT_FAILURE);
    }
    return p;
}

static void merge(int arr[], int left, int mid, int right) {
    int n1 = mid - left + 1; // [left ... mid]
    int n2 = right - mid; // [mid + 1 ... right]

    int *L = util_malloc(n1 * sizeof(int));
    int *R = util_malloc(n2 * sizeof(int));

    for (int i = 0; i < n1; i++) // copy into L
        L[i] = arr[left + i];
    for (int i = 0; i < n2; i++) // copy into R
        R[i] = arr[mid + 1 + i];

    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2) {
        if (L[i] <= R[j])
            arr[k++] = L[i++];
        else
            arr[k++] = R[j++];
    }
    
    while (i < n1)
        arr[k++] = L[i++];
    while (j < n2)
        arr[k++] = R[j++];

    free(L);
    free(R);
}

void merge_sort_r(int arr[], int left, int right) {
    if (left >= right) {
        return;
    }
    int mid = left + (right - left) / 2;
    merge_sort_r(arr, left, mid);
    merge_sort_r(arr, mid + 1, right);
    merge(arr, left, mid, right);
}

void merge_sort_i(int arr[], int n) {
    for (int width = 1; width < n; width *= 2) { // smallest block to highest block, 1, 2, 4, 8...
        for (int left = 0; left < n - 1; left += 2 * width) { // takes two neighboring blocks

            int mid = left + width - 1; // [left ... mid]
            int right = left + 2 * width - 1; // [mid + 1 ... right]
            if (mid >= n - 1) {
                continue;
            }
            if (right >= n) {
                right = n - 1;
            }
            merge(arr, left, mid, right);
        }

    }
}