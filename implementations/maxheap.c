#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int* data;
    int size;
    int capacity;
} max_heap;

void *util_malloc(size_t size) {
    void *p = malloc(size);
    if (p == NULL) {
        perror("malloc");
        exit(EXIT_FAILURE);
    }
    return p;
}
void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

int parent(int i) {
    return (i - 1) / 2;
}
int left_child(int i) {
    return 2 * i + 1;
}
int right_child(int i) {
    return 2 * i + 2;
}
int is_empty(max_heap* h) {
    return h == NULL || h->size == 0;
}
int is_full(max_heap* h) {
    return h->size == h->capacity;
}

max_heap* create_heap(int capacity) {
    max_heap *h = util_malloc(sizeof(max_heap));
    h->data = util_malloc(sizeof(int) * capacity);
    h->size = 0;
    h->capacity = capacity;
    return h;
}

void free_heap(max_heap *h) {
    if (h == NULL)
        return;
    free(h->data);
    free(h);
}

void heapify_up(max_heap *heap, int index) {
    while (index > 0 && heap->data[parent(index)] < heap->data[index]) {
        swap(&heap->data[parent(index)], &heap->data[index]);
        index = parent(index);
    }
}

void heapify_down(max_heap *heap, int index) {
    while (1) {
        int largest = index;
        int left = left_child(index);
        int right = right_child(index);
        if (left < heap->size && heap->data[left] > heap->data[largest])
            largest = left;
        if (right < heap->size && heap->data[right] > heap->data[largest])
            largest = right;
        if (largest == index)
            break;
        swap(&heap->data[index], &heap->data[largest]);
        index = largest;
    }
}

void heapify_down_array(int *arr, int n, int index) {
    while (1) {
        int largest = index;
        int left = 2 * index + 1;
        int right = 2 * index + 2;
        if (left < n && arr[left] > arr[largest])
            largest = left;
        if (right < n && arr[right] > arr[largest])
            largest = right;
        if (largest == index)
            break;
        swap(&arr[index], &arr[largest]);
        index = largest;
    }
}

int insert(max_heap *h, int val) {
    if (is_full(h))
        return 0;
    h->data[h->size] = val;
    heapify_up(h, h->size++);
    return 1;
}

int peek(max_heap *h, int *out) {
    if (is_empty(h))
        return 0;
    *out = h->data[0];
    return 1;
}

int extract_max(max_heap *h, int *out) {
    if (h->size == 0)
        return 0;
    *out = h->data[0];
    h->data[0] = h->data[--h->size];
    heapify_down(h, 0);
    return 1;
}

void print_heap(max_heap *heap) {
    for (int i = 0; i < heap->size; i++) {
        printf("%d ", heap->data[i]);
    }
    printf("\n");
}

void heapsort(int *arr, int n) {
    if (arr == NULL || n <= 1)
        return;
    // Build max heap
    for (int i = parent(n - 1); i >= 0; i--) {
        heapify_down_array(arr, n, i);
    }
    for (int end = n - 1; end > 0; end--) {
        swap(&arr[0], &arr[end]);
        heapify_down_array(arr, end, 0);
    }
}