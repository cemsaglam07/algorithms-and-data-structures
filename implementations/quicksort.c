void swap(int *i, int *j) {
    int tmp = *i;
    *i = *j;
    *j = tmp;
}

int partition(int arr[], int low, int high) {
    int i = low - 1, j = high, pivot = arr[high];
    while (i < j) {
        while (arr[++i] < pivot);
        while (j > low && arr[--j] >= pivot);
        if (i < j)
            swap(&arr[i], &arr[j]);
    }
    swap(&arr[i], &arr[j]);
    return i;
}

void quickSortRec(int arr[], int low, int high) {
    if (high <= low)
        return;
    int c = partition(arr, low, high);
    quickSortRec(arr, low, c - 1);
    quickSortRec(arr, c + 1, high);
}

void quickSort(int arr[], int n) {
    quickSortRec(arr, 0, n - 1);
}

