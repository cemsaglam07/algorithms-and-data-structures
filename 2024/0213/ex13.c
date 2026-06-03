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

void print_solution(int *best, int best_len, float best_value, float best_weight) {
    printf("Selected parcels: ");

    for (int i = 0; i < best_len; i++) {
        printf("%d ", best[i]);
    }

    printf("\nTotal value: %.2f euros\n", best_value);
    printf("Total weight: %.2f kg\n", best_weight);
}
 
void find_best_r(int pos, int k, int n, float *weight, float *value,
                float load, int *sol, float curr_weight, float curr_value,
                int *best, int *best_len, float *best_value, float *best_weight) {
    if (pos >= n) {
        if (curr_value > *best_value) {
            *best_value = curr_value;
            *best_weight = curr_weight;
            *best_len = k;
            copy_arr(sol, best, k);
        }
        return;
    }

    find_best_r(pos + 1, k, n, weight, value, load, sol,
                curr_weight, curr_value,
                best, best_len,best_value, best_weight);

    if (curr_weight + weight[pos] <= load) {
        sol[k] = pos;
        find_best_r(pos + 1, k + 1, n, weight, value, load, sol,
                    curr_weight + weight[pos], curr_value + value[pos],
                    best, best_len, best_value, best_weight);
    }
}

void load_truck(float *weight, float *value, int n, float load) {
    int *sol = util_malloc(n * sizeof(int));
    int *best = util_malloc(n * sizeof(int));

    int best_len = 0;
    float best_value = 0.0f;
    float best_weight = 0.0f;

    find_best_r(0, 0, n, weight, value, load, sol, 0.0f, 0.0f, best, &best_len, &best_value, &best_weight);

    print_solution(best, best_len, best_value, best_weight);

    free(sol);
    free(best);
}

int main(void) {
    float weight[] = {10.0f, 15.0f, 25.5f, 39.5f, 17.0f};
    float value[] = {19.99f, 9.50f, 15.00f, 27.50f, 11.40f};

    int n = 5;
    float load = 50.0f;

    load_truck(weight, value, n, load);

    return 0;
}