#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

// This function checks whether the currently selected hospitals cover every district.
int covers_all(int** coverage_matrix, int num_districts, int selected_hospitals[], int k) {
    // Traverse every district
    for (int d = 0; d < num_districts; d++) {
        // Flag to check if the current district is covered by any of the selected hospitals
        int covered = 0;
        for (int i = 0; i < k; i++) {
            int h = selected_hospitals[i];
            if (coverage_matrix[d][h] == 1) {
                covered = 1;
                break;
            }
        }
        if (!covered)
            return 0;
    }
    return 1;
}

int combinations(int pos, int k, int n, int start, int** coverage_matrix, int num_districts, int* selected_hospitals, int *count) {
    // Base case: we have selected k hospitals
    if (pos == k) {
        // Check whether this combination covers all districts
        if (valid_solution(coverage_matrix, num_districts, selected_hospitals, k)) {
            // Store the final answer size
            *count = k;
            return 1;
        }
        return 0;
    }
    // Try each hospital from start to N-1.
    // We use i + 1 in the recursive call so that hospitals are not repeated,
    // and combinations such as {0, 2} and {2, 0} are not both generated.
    for (int i = start; i < n; i++) {
        selected_hospitals[pos] = i;
        if (combinations(pos+1, k, n, i+1, coverage_matrix, num_districts, selected_hospitals, count)) {
            return 1;
        }
    }
    return 0;
}

int minimize_hospital_count(int** coverage_matrix, int num_districts, int num_of_hospitals, int* selected_hospitals, int* count) {
    *count = 0;
    // Try all subset sizes in increasing order.
    // The first valid solution found must therefore be minimum.
    for (int k = 1; k <= num_of_hospitals; k++) {
        if (combinations(0, k, num_of_hospitals, 0, coverage_matrix, num_districts, selected_hospitals, count))
            return 1;
    }
    return 0;
}