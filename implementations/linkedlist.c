#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct node {
    int data;
    struct node* next;
} node;

void *util_malloc(size_t size) {
    void *p = malloc(size);
    if (p == NULL) {
        perror("malloc");
        exit(EXIT_FAILURE);
    }
    return p;
}

node* create_node(int x) {
    node* n = (node*) util_malloc(sizeof(node));
    n->data = x;
    n->next = NULL;
    return n;
}

void free_node(node* n) {
    if (n == NULL)
        return;
    free(n);
}

void traverse(node* head) {
    node* curr = head;
    while (curr != NULL) {
        printf("%d ", curr->data);
        curr = curr->next;
    }
    printf("\n");
}

node* insert_begin(node* head, int val) {
    node* n = create_node(val);
    n->next = head;
    return n;
}

node* insert_end(node* head, int val) {
    node* n = create_node(val);
    if (head == NULL) return n;
    node* curr = head;
    while (curr->next != NULL) {
        curr = curr->next;
    }
    curr->next = n;
    return head;
}

node* insert(node* head, int val, int pos) {
    if (pos < 0)
        return head;
    if (pos == 0)
        return insert_begin(head, val);
    node* curr = head;
    int count = 0;
    while (curr != NULL && count < pos - 1) {
        curr = curr->next;
        count++;
    }
    if (curr == NULL) 
        return head; // out-of-bounds pos
    node* n = create_node(val);
    n->next = curr->next;
    curr->next = n;
    return head;
}

node* find(node* head, int val) {
    node* curr = head;
    while (curr != NULL) {
        if (curr->data == val) {
            return curr;
        } 
        curr = curr->next;
    }
    return NULL;
}

node* delete_begin(node* head) {
    if (head == NULL) return NULL;
    node* n = head;
    head = head->next;
    free_node(n);
    return head;
}

node* delete_end(node* head) {
    if (head == NULL) return NULL;
    if (head->next == NULL) {
        free_node(head);
        return NULL;
    }
    node* n = head;
    while (n->next->next != NULL) {
        n = n->next;
    }
    free_node(n->next);
    n->next = NULL;
    return head;
}

node* delete_at(node* head, int pos) {
    if (head == NULL || pos < 0)
        return head;
    if (pos == 0)
        return delete_begin(head);

    node* curr = head;
    int count = 0;

    while (curr != NULL && count < pos - 1) {
        curr = curr->next;
        count++;
    }
    if (curr == NULL || curr->next == NULL) {
        return head;
    }
    node* tmp = curr->next;
    curr->next = tmp->next;
    free_node(tmp);
    return head;
}

node* reverse(node* head) {
    node* prev = NULL;
    node* curr = head;
    node* next;
    while (curr != NULL) {
        next = curr->next;
        curr->next = prev;
        prev = curr;
        curr = next;
    }
    return prev;
}

node* reverse_rec(node* head) {
    if (head == NULL || head->next == NULL) {
        return head;
    }
    node* n = reverse_rec(head->next);
    head->next->next = head;
    head->next = NULL;
    return n;
}