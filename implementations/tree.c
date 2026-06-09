#include <stdio.h>
#include <stdlib.h>

typedef struct tree_node {
    int data;
    struct tree_node* left;
    struct tree_node* right;
} tree_node;

typedef struct queue_node {
    struct tree_node* data;
    struct queue_node* next;
} queue_node;

typedef struct queue {
    queue_node* front;
    queue_node* back;
} queue;

void* util_malloc(size_t size);
tree_node* create_tree_node(int x);
queue_node* create_queue_node(tree_node* x);
queue* create_queue(void);
int is_empty(queue* q);
int enqueue(queue* q, tree_node* val);
tree_node* dequeue(queue* q);
void preorder(tree_node* root);
void inorder(tree_node* root);
void postorder(tree_node* root);
void levelorder(tree_node* root);
tree_node* insert(tree_node* root, int val);
tree_node* find(tree_node* root, int key);
tree_node* bst_insert(tree_node* root, int val);
tree_node* bst_find(tree_node* root, int key);
void free_tree(tree_node* n);
void free_queue(queue* q);


void *util_malloc(size_t size) {
    void *p = malloc(size);
    if (p == NULL) {
        perror("malloc");
        exit(EXIT_FAILURE);
    }
    return p;
}

// CREATE
tree_node* create_tree_node(int x) {
    tree_node* n = util_malloc(sizeof(tree_node));
    n->data = x;
    n->left = NULL;
    n->right = NULL;
    return n;
}

queue_node* create_queue_node(tree_node* x) {
    queue_node* n = util_malloc(sizeof(queue_node));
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

/* QUEUE IMPLEMENTATION */
int is_empty(queue* q) {
    return q == NULL || q->front == NULL;
}

int enqueue(queue* q, tree_node* val) {
    if (q == NULL) {
        return 0;
    }
    queue_node* n = create_queue_node(val);
    if (is_empty(q)) {
        q->front = n;
        q->back = n;
    } else {
        q->back->next = n;
        q->back = n;
    }
    return 1;
}

tree_node* dequeue(queue* q) {
    if (is_empty(q)) {
        return NULL;
    }
    queue_node* old_front = q->front;
    tree_node* n = old_front->data;
    q->front = q->front->next; // new queue
    if (q->front == NULL) {
        q->back = NULL;
    }
    free(old_front);
    return n;
}

void preorder(tree_node* root) {
    if (root == NULL) return;
    printf("%d ", root->data);
    preorder(root->left);
    preorder(root->right);
}

void inorder(tree_node* root) {
    if (root == NULL) return;
    inorder(root->left);
    printf("%d ", root->data);
    inorder(root->right);
}

void postorder(tree_node* root) {
    if (root == NULL) return;
    postorder(root->left);
    postorder(root->right);
    printf("%d ", root->data);
}

void levelorder(tree_node* root) {
    if (root == NULL)
        return;
    queue* q = create_queue();
    if (!enqueue(q, root)) {
        free_queue(q);
        return;
    }
    while (!is_empty(q)) {
        tree_node* curr = dequeue(q);
        printf("%d ", curr->data);
        if (curr->left != NULL) {
            enqueue(q, curr->left);
        }
        if (curr->right != NULL) {
            enqueue(q, curr->right);
        }
    }
    free_queue(q);
}

// INSERT
// inserts level order
tree_node* insert(tree_node* root, int val) {
    tree_node* n = create_tree_node(val);
    if (root == NULL) {
        return n;
    }
    queue* q = create_queue();
    if (!enqueue(q, root)) {
        free_tree(n);
        free_queue(q);
        return root;
    }
    while (!is_empty(q)) {
        tree_node* curr = dequeue(q);
        if (curr->left == NULL) {
            curr->left = n;
            free_queue(q);
            return root;
        } else if (!enqueue(q, curr->left)) {
            free_tree(n);
            free_queue(q);
            return root;
        }
        if (curr->right == NULL) {
            curr->right = n;
            free_queue(q);
            return root;
        } else if (!enqueue(q, curr->right)) {
            free_tree(n);
            free_queue(q);
            return root;
        }
    }
    free_tree(n);
    free_queue(q);
    return root;
}
// inserts BST style
tree_node* bst_insert(tree_node* root, int val) {
    if (root == NULL)
        return create_tree_node(val);

    if (val < root->data) {
        root->left = bst_insert(root->left, val);
    } else {
        root->right = bst_insert(root->right, val);
    }
    return root;
}

tree_node* find(tree_node* root, int key) {
    if (root == NULL) {
        return NULL;
    }
    if (root->data == key) {
        return root;
    }
    tree_node* left_res = find(root->left, key);
    if (left_res != NULL) {
        return left_res;
    }
    return find(root->right, key);
}
tree_node* bst_find(tree_node* root, int key) {
    if (root == NULL) {
        return NULL;
    }
    if (key == root->data) {
        return root;
    } else if (key < root->data) {
        return bst_find(root->left, key);
    } else {
        return bst_find(root->right, key);
    }
}

int count_leaves(tree_node* root) {
    if (root == NULL)
        return 0;
    if (root->left == NULL && root->right == NULL)
        return 1;
    return count_leaves(root->left) + count_leaves(root->right);
}

int height(tree_node* root) {
    if (root == NULL)
        return 0;
    int left_height = height(root->left);
    int right_height = height(root->right);
    if (left_height > right_height)
        return 1 + left_height;
    return 1 + right_height;
}

// FREE
void free_tree(tree_node* n) {
    if (n == NULL)
        return;
    free_tree(n->left);
    free_tree(n->right);
    free(n);
}

void free_queue(queue* q) {
    if (q == NULL)
        return;
    queue_node* curr = q->front;
    while (curr != NULL) {
        queue_node* next = curr->next;
        free(curr);
        curr = next;
    }
    free(q);
}