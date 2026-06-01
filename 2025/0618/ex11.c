#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Movement directions: 8 possible moves (horizontal, vertical, diagonal)
int dr[] = {-1, -1, -1, 0, 0, 1, 1, 1};
int dc[] = {-1, 0, 1, -1, 1, -1, 0, 1};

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
// Recursive helper function
int search_recursive(char **mat, int n, char *s, int pos, int r, int c, int **visited) {
    // Base case: entire string found
    if (s[pos] == '\0') {
        return 1;
    }
    
    // Check for violation of bounds, if already visited or character mismatch.
    if (r < 0 || r >= n || c < 0 || c >= n || visited[r][c] || mat[r][c] != s[pos]) {
        return 0;
    }
    
    visited[r][c] = 1;
    for (int d = 0; d < 8; d++) {
        int nr = r + dr[d];
        int nc = c + dc[d];
        if (search_recursive(mat, n, s, pos + 1, nr, nc, visited)) {
            return 1;
        }
    }
    
    // Backtrack: unmark current cell
    visited[r][c] = 0;
    return 0;
}

// Allocate and initialize visited matrix
int **alloc_visited(int n) {
    int **visited = (int **)malloc(n * sizeof(int *));
    for (int i = 0; i < n; i++) {
        visited[i] = (int *)calloc(n, sizeof(int));
    }
    return visited;
}

// Free visited matrix
void free_visited(int **visited, int n) {
    for (int i = 0; i < n; i++) {
        free(visited[i]);
    }
    free(visited);
}

// Main function
int word_search(char **mat, int n, char *s) {
    if (s == NULL || s[0] == '\0') {
        return 1;  // Empty string is always found
    }
    
    int **visited = alloc_visited(n);
    
    // Try starting from every cell
    for (int r = 0; r < n; r++) {
        for (int c = 0; c < n; c++) {
            if (mat[r][c] == s[0]) {
                if (search_recursive(mat, n, s, 0, r, c, visited)) {
                    free_visited(visited, n);
                    return 1;
                }
            }
        }
    }
    
    free_visited(visited, n);
    return 0;
}