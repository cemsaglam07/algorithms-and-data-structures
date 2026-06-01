/*

Write the following C function:
int check_isomorphic_tree (tree_t *rootA, tree_t *rootB);
That receives the pointer to the root of two binary trees (rootA and rootB) and checks if they are isomorphic. Notice
that two trees are isomorphic if one can be transformed into the other by swapping some nodes’ left and right children
(and left untouched the children of all other nodes). The function must return one if the two trees are isomorphic,
and zero otherwise. The nodes of the tree include dynamic strings. Report the structure of type tree t (that includes
the two pointers and the dynamic string).
Hints: Use recursion to check if the structure and values match directly or after swapping the left and the right
subtrees. Both subtrees must either be isomorphic or identical at each step.
Write the entire function using standard C libraries, but implement all required personal libraries. Modularize the
function adequately and report a brief description of the data structure and the logic adopted in plain English. Unclear
or awkward code, complex or impossible to understand, will be penalized in terms of the final evaluation.

*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct tree_s {
    char *data;
    struct tree_s *left;
    struct tree_s *right;
} tree_t;

static int strings_equal(const char *s1, const char *s2) {
    if (s1 == NULL && s2 == NULL) {
        return 1;
    }
    if (s1 == NULL || s2 == NULL) {
        return 0;
    }
    return strcmp(s1, s2) == 0;
}

int check_isomorphic_tree(tree_t *rootA, tree_t *rootB) {
    // Base case: both trees are empty
    if (rootA == NULL && rootB == NULL) {
        return 1;
    }
    // Base case: exactly one tree is empty
    if (rootA == NULL || rootB == NULL) {
        return 0;
    }
    // Base case:
    if (!strings_equal(rootA->data, rootB->data)) {
        return 0;
    }
    // Recursive case:
    int direct_match = check_isomorphic_tree(rootA->left, rootB->left) &&
                       check_isomorphic_tree(rootA->right, rootB->right);
    int swapped_match = check_isomorphic_tree(rootA->left, rootB->right) &&
                        check_isomorphic_tree(rootA->right, rootB->left);
    return direct_match || swapped_match;
}