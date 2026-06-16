/*
Write the following C function:
int word_search (char **mat, int n, char *s);
That searches the string s into the square matrix mat of size n. The string must be stored in the matrix on contiguous
characters, moving horizontally, vertically, or diagonally (again, only in consecutive positions). The function must
return one (true) if the string is present, and zero (false) otherwise. For example, let us suppose that the input matrix
mat of size four is the following:
a b c e
x e c s
t d e f
x y v w
If s = "see" is the string to search, it is present in the matrix in elements [1,3], [2,2], and [1,1]; thus, the
function must return one.
*/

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
    
    // make choice
    visited[r][c] = 1;
    
    // update params and backtrack
    for (int d = 0; d < 8; d++) {
        int nr = r + dr[d];
        int nc = c + dc[d];
        if (search_recursive(mat, n, s, pos + 1, nr, nc, visited)) {
            return 1;
        }
    }
    // undo choice
    visited[r][c] = 0;
    return 0;
}

int** alloc_visited(int n) {
    int **visited = (int **)malloc(n * sizeof(int *));
    for (int i = 0; i < n; i++) {
        visited[i] = (int *)calloc(n, sizeof(int));
    }
    return visited;
}

void free_visited(int **visited, int n) {
    for (int i = 0; i < n; i++) {
        free(visited[i]);
    }
    free(visited);
}

int word_search(char **mat, int n, char *s) {
    if (s == NULL || s[0] == '\0') {
        return 1;  // Empty string is always found
    }
    int **visited = alloc_visited(n);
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