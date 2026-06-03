#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

#define WHITE 0
#define BLACK 1
#define NO_EDGE 0

static void* util_malloc(size_t size) {
    void *p = malloc(size);
    if (p == NULL) {
        perror("malloc");
        exit(EXIT_FAILURE);
    }
    return p;
}

static void* util_calloc(size_t n, size_t size) {
    void *p = calloc(n, size);
    if (p == NULL) {
        perror("calloc");
        exit(EXIT_FAILURE);
    }
    return p;
}

/* ---------- Topological sort ---------- */

static int topological_sort_kahn(int **g, int n, int *order) {
    int *indeg = util_calloc(n, sizeof(int));
    int *queue = util_malloc(n * sizeof(int));

    // Compute in-degree of every vertex
    for (int u = 0; u < n; u++) {
        for (int v = 0; v < n; v++) {
            if (g[u][v] != NO_EDGE) {
                indeg[v]++;
            }
        }
    }
    // Add all in-degree to the queue
    int head = 0, tail = 0;
    for (int i = 0; i < n; i++) {
        if (indeg[i] == 0) {
            queue[tail++] = i;
        }
    }

    int count = 0;
    while (head < tail) {
        int u = queue[head++]; // popped the u
        order[count++] = u; // add to result
        for (int v = 0; v < n; v++) { // update each in-degree
            if (g[u][v] != NO_EDGE) {
                indeg[v]--;
                if (indeg[v] == 0) {
                    queue[tail++] = v;
                }
            }
        }
    }
    free(indeg);
    free(queue);
    return count == n;
}

/* ---------- Print path using predecessor array ---------- */

static void print_path_r(int v, int *pred, char **vertex_id) {
    if (v == -1) {
        return;
    }

    print_path_r(pred[v], pred, vertex_id);
    printf("%s ", vertex_id[v]);
}

void longest_weight_path(int **g, int *color, char **vertex_id, int n) {
    int* order = util_malloc(n * sizeof(int));
    kahn(g, n, order);

    int* dp = util_malloc(n * sizeof(int));
    int* pred = util_malloc(n * sizeof(int));

    for (int i = 0; i < n; i++) {
        dp[i] = 0;      // self-loop (path containing only vertex i) has weight 0
        pred[i] = -1;   // no predecessor (previous path)
    }

    for (int i = 0; i < n; i++) {
        int u = order[i]; 
        for (int v = 0; v < n; v++) {
            if (g[u][v] != NO_EDGE && color[u] != color[v]) {
                // add prev + next path
                int new_value = dp[u] + g[u][v];
                if (new_value > dp[v]) {
                    dp[v] = new_value;
                    pred[v] = u;
                }
            }
        }
    }

    // find longest path
    int best = 0;
    for (int i = 1; i < n; i++) {
        if (dp[i] > dp[best]) {
            best = i;
        }
    }

    printf("Maximum weight: %d\n", dp[best]);
    printf("Path: ");
    print_path_r(best, pred, vertex_id);
    printf("\n");

    free(order);
    free(dp);
    free(pred);
}