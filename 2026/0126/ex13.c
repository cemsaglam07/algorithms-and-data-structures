#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>
#include <limits.h>

int minCostFrom(int pos, int m, int r, int n, int positions[], int costs[]) {
    // Base case: Going there directly with full battery
    if (m - pos <= r) {
        return 0;
    }
    int minCost = INT_MAX;
    for (int i = 0; i < n; i++) {
        // Next station that is reachable (else skip)
        if (positions[i] > pos && positions[i] - pos <= r) {
            int remainingCost = minCostFrom(positions[i], m, r, n, positions, costs);
            if (remainingCost != INT_MAX) { // If rest is reachable
                int totalCost = costs[i] + remainingCost;
                if (totalCost < minCost) {
                    minCost = totalCost;
                }
            }
        }
    }
    return minCost;
}

int findMinReplacementsCost(int M, int R, int n, int positions[], int costs[]) {
    int result = minCostFrom(0, M, R, n, positions, costs);
    if (result == INT_MAX) { // Impossible
        return -1;
    }
    return result;
}