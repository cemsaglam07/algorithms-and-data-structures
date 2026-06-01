#include <stdio.h>

// This function checks whether the currently selected hospitals cover every district.
int covers_all(int** coverage_matrix, int num_districts, int selected_hospitals[], int count) {
    // Traverse every district
    for (int d = 0; d < num_districts; d++) {
        // Flag to check if the current district is covered by any of the selected hospitals
        int covered = 0;
        for (int i = 0; i < count; i++) {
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

// Combinations of hospitals using backtracking
int backtrack(int **coverage_matrix, int num_districts, int num_hospitals, int selected_hospitals[],
              int *count, int start, int depth, int target_size) {
    // Base case: we have selected target_size hospitals
    if (depth == target_size) {
        // Check whether this combination covers all districts
        if (covers_all(coverage_matrix, num_districts, selected_hospitals, target_size)) {
            // Store the final answer size
            *count = target_size;
            return 1;
        }
        return 0;
    }
    // Try each hospital from start to num_hospitals - 1.
    // We use h + 1 in the recursive call so that hospitals are not repeated,
    // and combinations such as {0, 2} and {2, 0} are not both generated.
    for (int h = start; h < num_hospitals; h++) {
        selected_hospitals[depth] = h;
        if (backtrack(coverage_matrix, num_districts, num_hospitals, selected_hospitals,
                      count, h + 1, depth + 1, target_size))
            return 1;
    }

    return 0;
}

int minimize_hospital_count(int **coverage_matrix, int num_districts, int num_hospitals,
                            int *selected_hospitals, int *count) {
    *count = 0;
    // Try all subset sizes in increasing order.
    // The first valid solution found must therefore be minimum.
    for (int size = 1; size <= num_hospitals; size++) {
        if (backtrack(coverage_matrix, num_districts, num_hospitals, selected_hospitals, count, 0, 0, size))
            return 1;
    }
    return 0;
}