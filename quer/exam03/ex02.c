#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct node_s {
    int data;
    struct node_s* left;
    struct node_s* right;
} node_t;

node_t* create_node(int key) {
    node_t* n = malloc(sizeof(node_t));
    if (n == NULL) {
        perror("malloc");
        exit(EXIT_FAILURE);
    }
    n->data = key;
    n->left = NULL;
    n->right = NULL;
    return n;
}
void list_insert(node_t** left, node_t** right, int key, int leftRight) {
    node_t* n = create_node(key);
    
    if (leftRight == 0) {

        if (*left == NULL)
            return n;
        n->right = *left;
        (*left)->left = n;
        *left = n;
        if (right == NULL)
            *right = n;

    } else if (leftRight == 1) {

        if (*right == NULL)
            return n;
        n->left = *right;
        (*right)->left = n;
        *right = n;
        if (left == NULL)
            *left = n;

    }
}

void left_write(node_t* left, node_t* right, int leftRight) {
    if (leftRight == 0) {
        node_t* curr = left;
        while (curr->right != NULL) {
            printf("%d ", curr->data);
            curr = curr->right;
        }
        printf("\n");
    } else {
        node_t* curr = right;
        while (curr->left != NULL) {
            printf("%d ", curr->data);
            curr = curr->left;
        }
        printf("\n");
    }
}