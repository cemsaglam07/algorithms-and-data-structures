void swap(int *i, int *j) {
    int tmp = *i;
    *i = *j;
    *j = tmp;
}

int partition(int arr[], int left, int right) {
    int i = left - 1, j = right, pivot = arr[right];
    while (i < j) {
        while (arr[++i] < pivot);
        while (j > left && arr[--j] >= pivot);
        if (i < j)
            swap(&arr[i], &arr[j]);
    }
    swap(&arr[i], &arr[right]);
    return i;
}

void quicksort(int arr[], int left, int right) {
    if (right <= left)
        return;
    int pivot = partition(arr, left, right);
    quicksort(arr, left, pivot - 1);
    quicksort(arr, pivot + 1, right);
}

