#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct note {
    int value;
    char *text;
    struct note *left;
    struct note *right;
} note_t;

int is_leaf(note_t *node) {
    return node != NULL && node->left == NULL && node->right == NULL;
}

void print_node(note_t *node) {
    if (node == NULL)
        return;
    printf(", %d %s", node->value, node->text);
}

void print_left_boundary(note_t *node) {
    while (node != NULL) {
        if (!is_leaf(node))
            print_node(node);
        if (node->left != NULL)
            node = node->left;
        else
            node = node->right;
    }
}

void print_leaves(note_t *node) {
    if (node == NULL)
        return;
    if (is_leaf(node)) {
        print_node(node);
        return;
    }
    print_leaves(node->left);
    print_leaves(node->right);
}

void print_right_boundary(note_t *node) {
    if (node == NULL || is_leaf(node))
        return;
    if (node->right != NULL)
        print_right_boundary(node->right);
    else
        print_right_boundary(node->left);

    print_node(node);
}

void silhouette(note_t **root) {
    if (root == NULL || *root == NULL)
        return;
    printf("%d %s", (*root)->value, (*root)->text);
    if (!is_leaf(*root)) {
        print_left_boundary((*root)->left);
        print_leaves(*root);
        print_right_boundary((*root)->right);
    }
    printf("\n");
}