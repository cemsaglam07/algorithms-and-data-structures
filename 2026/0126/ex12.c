#include <stdio.h>
#include <stdlib.h>

// BST node definition
typedef struct Node {
    int val;
    Node* left;
    Node* right;
} Node; 

void print_tree(Node* root, int depth) {
    if (root == NULL)
        return;

    // Print right subtree
    print_tree(root->right, depth + 1);

    // Print current node
    for (int i = 0; i < depth; i++)
        printf("   ");
    printf("%d\n", root->val);

    // Print left subtree
    print_tree(root->left, depth + 1);
}

// Utility: create a new node
Node* new_node(int val) {
    Node* n = malloc(sizeof(Node));
    if (!n) {
        perror("malloc");
        exit(EXIT_FAILURE);
    }
    n->val = val;
    n->left = n->right = NULL;
    return n;
}

// Insert into a BST
Node* bst_insert(Node* root, int val) {
    if (root == NULL)
        return new_node(val);
    if (val < root->val)
        root->left = bst_insert(root->left, val);
    else
        root->right = bst_insert(root->right, val);
    return root;
}

// Count number of nodes in the BST
int count_nodes(Node* root) {
    if (root == NULL)
        return 0;
    return 1 + count_nodes(root->left) + count_nodes(root->right);
}

// In-order traversal: store values into array
void store_inorder(Node* root, int* arr, int* index) {
    if (root == NULL)
        return;
    store_inorder(root->left, arr, index);
    arr[(*index)++] = root->val;
    store_inorder(root->right, arr, index);
}

// Build a balanced BST from sorted array
Node* build_balanced(int* arr, int start, int end) {
    if (start > end)
        return NULL;
    int mid = (start + end) / 2;
    Node* root = new_node(arr[mid]);
    root->left = build_balanced(arr, start, mid - 1);
    root->right = build_balanced(arr, mid + 1, end);

    return root;
}

// Convert an unbalanced BST into a balanced one
Node* balance_bst(Node* root) {
    int n = count_nodes(root);

    if (n == 0)
        return NULL;

    int* arr = malloc(n*  sizeof(int));

    if (!arr) {
        perror("malloc");
        exit(EXIT_FAILURE);
    }

    int index = 0;
    store_inorder(root, arr, &index);

    Node* balanced_root = build_balanced(arr, 0, n - 1);

    free(arr);

    return balanced_root;
}

// Example usage
int main(void) {
    Node* root = NULL;

    // Deliberately create an unbalanced BST
    int values[] = {60, 20, 10, 40, 50, 30};
    int n = sizeof(values) / sizeof(values[0]);

    for (int i = 0; i < n; i++)
        root = bst_insert(root, values[i]);

    printf("\nOriginal BST structure:\n");
    print_tree(root, 0);
    printf("\n");

    root = balance_bst(root);

    printf("\nBalanced BST structure:\n");
    print_tree(root, 0);
    printf("\n");

    return 0;
}