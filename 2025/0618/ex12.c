#include <stdio.h>
#include <stdlib.h>

typedef struct tree_s {
    int key;
    struct tree_s *left;
    struct tree_s *right;
} tree_t;

int count_nodes(tree_t *root) {
    if (root == NULL)
        return 0;
    return 1 + count_nodes(root->left) + count_nodes(root->right);
}

void inorder_fill(tree_t *root, int *arr, int *index) {
    if (root == NULL)
        return;
    inorder_fill(root->left, arr, index);
    arr[(*index)++] = root->key;
    inorder_fill(root->right, arr, index);
}

tree_t* build_heap(int *arr, int i, int n) {
    if (i >= n)
        return NULL;
    
    tree_t *node = malloc(sizeof(tree_t));
    node->key = arr[i];
    node->left = build_heap(arr, 2 * i + 1, n);
    node->right = build_heap(arr, 2 * i + 2, n);
    return node;
}

void free_tree(tree_t *root) {
    if (root == NULL) return;
    free_tree(root->left);
    free_tree(root->right);
    free(root);
}

tree_t *convert_bst_to_min_heap(tree_t *root) {
    if (root == NULL)
        return NULL;
    int n = count_nodes(root);
    int* arr = malloc(n * sizeof(int));
    int index = 0;
    inorder_fill(root, arr, &index);
    tree_t* heap_root = build_heap_recursive(arr, 0, n);
    free(arr);
    free_tree(root);
    return heap_root;
}