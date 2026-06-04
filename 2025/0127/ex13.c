/*
Write a C function that given a set of tasks, each one with a time duration and a priority, selects the subset of those
tasks whose total duration time is less or equal to a given threshold while maximizing the sum of the priorities. The
prototype of the function is the following:
void opt_task (int n, int *time, int *priority, int th, int *best, int *l, int *max);
In the prototype, the following are input parameters: Variable n is the number of tasks, time the array expresses
their duration (in hours), and priority the array indicates their priorities (or their rewards, once solved). In the
prototype, the output parameters are the following: The array best specifies the selected tasks (their indices in the
time and priority arrays), the number of tasks assigned and stored into best, l, and the variable max storing
the sum of the tasks’ priorities (i.e., the total reward obtained from their selection).
For example, let us suppose that n = 4, times = {2, 3, 4, 5}, priority = {3, 4, 5, 8}, and th = 7.
The function should select tasks 0 and 3 whose times are 2 and 5, have a sum 2 + 5 = 7 ≤ th, and a total priority
(reward) of 3 + 8 = 11. Thus, it should return best = {0, 3}, l = 2, and max = 11.
Function opt task can be considered a wrapper defining other objects (such as the current solution array and size)
and calling the actual recursive function (e.g., opt task r).
Write the entire function using standard C libraries but implement all required personal libraries. Modularize the
function adequately and report a brief description of the data structure and the logic adopted in plain English. Unclear
or awkward code, complex or impossible to understand, will be penalized in terms of the final evaluation.
*/

#include <stdio.h>
#include <stdlib.h>

void *util_malloc(size_t size) {
    void *p = malloc(size);
    if (p == NULL) {
        perror("malloc");
        exit(EXIT_FAILURE);
    }
    return p;
}

void copy_arr(int* src, int *dst, int n) {
    for (int i = 0; i < n; i++) {
        dst[i] = src[i];
    }
}

void print_solution(int *best, int best_len, int best_reward, int best_time) {
    printf("Selected tasks: ");
    for (int i = 0; i < best_len; i++) {
        printf("%d ", best[i]);
    }
    printf("\nTotal reward: %d\n", best_reward);
    printf("Total time: %d\n", best_time);
}

void find_best_r(int pos, int k, int n, int* time, int* priority,
                int th, int* sol, int curr_time, int curr_reward,
                int* best, int* best_len, int* best_reward, int* best_time) {
    if (pos >= n) {
        if (curr_reward > *best_reward) {
            *best_reward = curr_reward;
            *best_time = curr_time;
            *best_len = k;
            copy_arr(sol, best, k);
        }
        return;
    }

    find_best_r(pos + 1, k, n, time, priority, th, sol,
                curr_time, curr_reward,
                best, best_len, best_reward, best_time);
    if (curr_time + time[pos] <= th) {
        sol[k] = pos;
        find_best_r(pos + 1, k + 1, n, time, priority, th, sol,
                    curr_time + time[pos], curr_reward + priority[pos],
                    best, best_len, best_reward, best_time);
    }
}

void opt_task (int n, int *time, int *priority, int th, int *best, int *l, int *max) {
    int *sol = util_malloc(n * sizeof(int));

    *l = 0;
    *max = 0;
    int best_time = 0;
    find_best_r(0, 0, n, time, priority, th, sol, 0, 0, best, l, max, &best_time);
    print_solution(best, *l, *max, best_time);
    free(sol);
}