/*
Exercise 12 (5.0 points)
Write the following C function:
tree_t *fill (tree_t *root, char *s);
That receives the root pointer to a binary tree and a string. The binary tree includes nodes storing dynamic strings
and (like a heap) maintains level-order completeness, i.e., all levels are fully filled from left to right. The function
must insert the new string s on a new node linked as the leftmost non-existing element of the first tree level not yet
completed. In other words, each new insertion must be placed on the last incomplete level, trying to complete it from
left to right.
Define the type tree t to implement the tree using a definition adopting typedef.
Suggestion: Notice that trees can be visited using a BFS strategy not just a DFS approach.
Write the entire function using standard C libraries but implement all required personal libraries. Modularize the
function adequately and report a brief description of the data structure and the logic adopted in plain English. Unclear
or awkward code, complex or impossible to understand, will be penalized in terms of the final evaluation
*/

