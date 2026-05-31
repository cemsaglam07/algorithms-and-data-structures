#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

typedef struct {
    int position;
    int cost;
} Stop;

int compareStops(const void *a, const void *b) {
    const Stop* s1 = a;
    const Stop* s2 = b;
    if (s1->position < s2->position)
        return -1;
    if (s1->position > s2->position)
        return 1;
    return 0;
}

void addStop(Stop stops[], int* count, int position, int cost) {
    stops[*count].position = position;
    stops[*count].cost = cost;
    (*count)++;
}

Stop* buildStops(int M, int n, int positions[], int costs[], int *count) {
    Stop* stops = malloc((n + 2) * sizeof(Stop));
    if (stops == NULL) {
        perror("malloc");
        exit(EXIT_FAILURE);
    }
    *count = 0;
    // Point S (start)
    addStop(stops, count, 0, 0); 
    // Stops
    for (int i = 0; i < n; i++) {
        if (positions[i] > 0 && positions[i] < M) { 
            addStop(stops, count, positions[i], costs[i]);
        }
    }
    addStop(stops, count, M, 0); // Destination (final goal, hence cost = 0)
    qsort(stops, *count, sizeof(Stop), compareStops);
    return stops;
}

long long computeMinCost(Stop stops[], int count, int R) {
    long long INF = LLONG_MAX / 4;
    long long *dp = malloc(count * sizeof(long long));
    if (dp == NULL) {
        perror("malloc");
        exit(EXIT_FAILURE);
    }
    for (int i = 0; i < count; i++) {
        dp[i] = INF;
    }
    dp[0] = 0;
    for (int i = 1; i < count; i++) {
        for (int j = 0; j < i; j++) {
            if (stops[j].position - stops[i].position <= R && dp[j] != INF) {
                long long res = dp[j] + stops[j].cost;
                if (res < dp[i]) {
                    dp[i] = res;
                }
            }
        }
    }
    long long answer = dp[count - 1];
    free(dp);
    if (answer == INF) return -1;
    return answer;
}

int findMinRechargingCost(int M, int R, int n, int positions[], int costs[]) {
    if (R <= 0 || n < 0 || positions == NULL || costs == NULL ) return -1;
    if (M <= 0) return 0; // No travel needed if destination is before start
    if (M <= R) return 0; // No travel needed if battery never dies out.
    int count = 0;
    Stop *stops = buildStops(M, n, positions, costs, &count);
    long long answer = computeMinCost(stops, count, R);
    free(stops);
    if (answer < 0 || answer > INT_MAX) return -1; // Unreachable
    return (int) answer;
}