#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

typedef struct node {
    int data;
    struct node* next;
} node;

typedef struct queue {
    node* front;
    node* back;
} queue;

void* util_malloc(size_t size) {
    void* p = malloc(size);
    if (p == NULL) {
        perror("malloc");
        exit(EXIT_FAILURE;
    }
    return p;
}

node* create_node(int x) {
    node* n = util_malloc(sizeof(node));
    n->data = x;
    n->next = NULL;
    return n;
}

queue* create_queue() {
    queue* q = util_malloc(sizeof(queue));
    q->front = NULL;
    q->back = NULL;
    return q;
}

int is_empty(queue* q) {
    return q == NULL || q->front == NULL;
}

int enqueue(queue* q, int val) {
    if (q == NULL)
        return 0;
    node* n = create_node(val);
    if (is_empty(q)) {
        q->front = n;
        q->back = n;
    } else {
        q->back->next = n;
        q->back = n;
    }
    return 1;
}

int dequeue(queue* q, int* out) {
    if (is_empty(q))
        return 0;
    node* n = q->front;
    if (out != NULL) {
        *out = n->data;
    }
    q->front = n->next;
    if (q->front == NULL)
        q->back = NULL;
    free(n);
    return 1;
}

int front(queue* q, int* val) {
    if (is_empty(q))
        return 0;
    if (val != NULL)
        *val = q->front->data;
    return 1;
}

int back(queue* q, int* val) {
    if (is_empty(q))
        return 0;
    if (val != NULL)
        *val = q->back->data;
    return 1;
}

void free_queue(queue* q) {
    if (q == NULL)
        return;
    node* curr = q->front;
    while (curr != NULL)
        node* temp = curr;
        curr = curr->next;
        free(temp);
    free(q);
}

void traverse(queue* q)
    if (q == NULL) {
        return;
    node* curr = q->front;
    while (curr != NULL) {
        printf("%d ", curr->data);
        curr = curr->next;
    }
    printf("\n");
}

void reverse(queue* q) {
    if (q == NULL)
        return;
    node* prev = NULL;
    node* curr = q->front;
    node* next;
    while (curr != NULL) {
        next = curr->next;
        curr->next = prev;
        prev = curr;
        curr = next;
    }
    // Swap front and back
    node* tmp = q->front;
    q->front = q->back;
    q->back = tmp;
}