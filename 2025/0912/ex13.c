#include <stdio.h>
#include <stdlib.h>

/*
Suppose we have a weighted, directed graph represented by an adjacency matrix. The graph represents a network of
cities, and the weights represent the travel costs between cities. Write the C function:
void find_all_paths (int **m, int n, int src_city, int dest_city, int budget);
to find all paths in the graph m of size n, from a given source city (variable src city ∈ [0, n −1]) to a given
destination city (variable dst city ∈[0, n −1]), such that:
•The total travel cost of each path does not exceed a given budget (stored in variable budget).
•Each city is visited at most once in a single path.
The program should output all valid paths and their respective travel costs.

For example, if the adjacency matrix is the following one:
    [0] [1] [2] [3]
[0] 0   10  0   30
[1] 10  0   50  0
[2] 0   50  0   20
[3] 30  0   20  0

the starting city if src city = 0, the destination city dst city = 2, and the budget = 55, there is only one
admissible path:
path 1 : 0 → 3 → 2 ; cost = 50

The function must display this path in a format similar to the one represented in this example.
Write the entire function using standard C libraries but implement all required personal libraries. Modularize the
function adequately and report a brief description of the data structure and the logic adopted in plain English. Unclear
or awkward code, complex or impossible to understand, will be penalized in terms of the final evaluation.
*/

/*
def backtrack(params):
    if base_case_condition:
        save_result
        return

    for choice in choices:
        if violates_constraints:
            continue

        make_choice
        backtrack(updated_params)
        undo_choice  # Backtracking Step
 */

void print_path(int *path, int path_len, int cost) {
    printf("Path: ");
    for (int i = 0; i < path_len; i++) {
        printf("%d", path[i]);
        if (i < path_len - 1) {
            printf(" -> ");
        }
    }
    printf(" ; cost = %d\n", cost);
}

void backtrack(int **m, int n, int current, int dest, int budget, int *visited, int *path,int path_len, int cost) {
    if (current == dest) {
        print_path(path, path_len, cost);
        return;
    }
    // for choice in choices:
    for (int next = 0; next < n; next++) {

        // if violates_constraints: continue
        int edge_cost = m[current][next];
        if (edge_cost == 0 || visited[next] || cost + edge_cost > budget) {
            continue; // Skip if no edge, already visited, or exceeds budget
        }

        // make choice
        visited[next] = 1;
        path[path_len] = next;

        // backtrack with updated params
        backtrack(m, n, next, dest, budget, visited, path, path_len + 1, cost + edge_cost);

        // undo choice
        visited[next] = 0;
    }
}

void find_all_paths(int **m, int n, int src_city, int dest_city, int budget) {
    int* visited = (int*) calloc(n, sizeof(int));
    if (visited == NULL) {
        perror("malloc");
        exit(EXIT_FAILURE);
    }
    
    int* path = (int*) malloc(n * sizeof(int));
    if (path == NULL) {
        perror("malloc");
        free(visited);
        exit(EXIT_FAILURE);
    }

    visited[src_city] = 1;
    path[0] = src_city;
    backtrack(m, n, src_city, dest_city, budget, visited, path, 1, 0);

    free(visited);
    free(path);
}