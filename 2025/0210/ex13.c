/*
Given a 2D grid representing a sensor network in which each sensor covers a specific range of grid cells, we must find
the minimum number of sensors that cover all cells (if possible). To do so, write the following C function:
int maximize_sensor_coverage (
int **grid, int r, int c, int *sensors, int *count
);
The input parameters are the following: The matrix grid represents the areas covered by all sensors (i.e., each element
is 1 if the corresponding cell is covered), and variables r and c are the size of this matrix. The output parameters
are the following: The array sensors stores the selected sensors to cover all the cells, and count is the size of this
array. The function returns 1 if it there exists a set of sensors covering all the cells, and zero otherwise.

For example, if grid represents five sensors (numbered from zero to four) covering (one) or not covering (zero) seven
cells (numbered from zero to six):

cells       0 1 2 3 4 5 6

sensor 0    1 1 0 0 0 0 1
sensor 1    0 0 1 1 1 0 0
sensor 2    1 0 0 1 0 1 1
sensor 3    0 1 0 1 0 1 0
sensor 4    0 0 1 1 1 1 1

All cells (columns, from zero to six) can be covered with sensors (rows, from zero to four) 0, 1, and 2 but also with
sensors 0 and 4. Thus, the function must set sensors = {0, 4}, count = 2, and return 1.
Write the entire function using standard C libraries but implement all required personal libraries. Modularize the
function adequately and report a brief description of the data structure and the logic adopted in plain English. Unclear
or awkward code, complex or impossible to understand, will be penalized in terms of the final evaluation.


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

// This function checks whether the currently selected sensors cover every cell.
int covers_all(int **grid, int r, int c, int *sensors, int count) {
    // Traverse every cell
    for (int cell = 0; cell < c; cell++) {
        // Flag to check if the current district is covered by any of the selected hospitals
        int covered = 0;
        for (int i = 0; i < count; i++) {
            int sensor = sensors[i];
            if (grid[sensor][cell] == 1) {
                covered = 1;
                break;
            }
        }
        if (!covered)
            return 0;
    }

    return 1;
}

int backtrack(int** grid, int r, int c, int* sensors, int* count, int start, int depth, int target_size) {
    // Base case: we have selected target_size sensors
    if (depth == target_size) {
        // Check whether this combination covers all cells
        if (covers_all(grid, r, c, sensors, target_size)) {
            // Store the final answer size
            *count = target_size;
            return 1;
        }
        return 0;
    }

    // Try each sensor from start to R - 1 (number of sensors - 1)
    // We use s + 1 in the recursive call so that sensors are not repeated,
    // and combinations such as {0, 2} and {2, 0} are not both generated.
    for (int s = start; s < r; s++) {
        sensors[depth] = s;
        if (backtrack(grid, r, c, sensors, count, s + 1, depth + 1, target_size)) {
            return 1;
        }     
    }
    return 0;
}

int maximize_sensor_coverage(int** grid, int r, int c, int* sensors, int* count) {
    *count = 0;
    for (int size = 1; size <= r; size++) {
        if (backtrack(grid, r, c, sensors, count, 0, 0, size))
            return 1;
    }
    return 0;
}