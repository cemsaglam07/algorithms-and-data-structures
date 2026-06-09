#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

typedef struct node {
    int data;
    struct node* next;
} node;

typedef struct stack {
    node* top;
    int size;
} stack;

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

stack* create_stack() {
    stack* s = malloc(sizeof(stack));
    s->top = NULL;
    s->size = 0;
    return s;
}

int is_empty(stack* s) {
    return s == NULL || s->top == NULL;
}

int push(stack* s, int val) {
    if (s == NULL)
        return 0;
    node* n = create_node(val);
    n->next = s->top;
    s->top = n;
    s->size++;
    return 1;
}

// val will store the popped value
int pop(stack* s, int* out) {
    if (is_empty(s))
        return 0;
    node* n = s->top;
    if (out != NULL) {
        *out = n->data;
    }
    s->top = s->top->next;
    free(n);
    s->size--;
    return 1;
}

// val will store the peeked value
int peek(stack* s, int* out) {
    if (is_empty(s))
        return 0;
    if (out != NULL)
        *out = s->top->data;
    return 1;
}

int stack_size(stack* s) {
    if (s == NULL)
        return 0;
    return s->size;
}

void free_stack(stack* s) {
    if (s == NULL)
        return;
    node* curr = s->top;
    while (curr != NULL) {
        node* tmp = curr;
        curr = curr->next;
        free(tmp);
    }
    free(s);
}