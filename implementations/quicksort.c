void swap(int *i, int *j) {
    int tmp = *i;
    *i = *j;
    *j = tmp;
}

int partition(int A[], int low, int high) {
    int i = low - 1, j = high, pivot = A[high];
    while (i < j) {
        while (A[++i] < pivot);
        while (j > low && A[--j] >= pivot);
        if (i < j)
            swap(&A[i], &A[j]);
    }
    swap(&A[i], &A[j]);
    return i;
}

void quickSortRec(int A[], int low, int high) {
    if (high <= low)
        return;
    int c = partition(A, low, high);
    quickSortRec(A, low, c - 1);
    quickSortRec(A, c + 1, high);
}

void quickSort(int A[], int n) {
    quickSortRec(A, 0, n - 1);
}

