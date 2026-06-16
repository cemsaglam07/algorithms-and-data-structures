#include <stdio.h>
#include <string.h>
#include <stdlib.h>


void copy_arr(int *src, int *dst, int n) {
	for (int i = 0; i < n; i++)
		src[i] = dst[i];
}

void assign_partitions(int *vet, int n, int k, int *partitions, int *best_partitions) {
	// just a wrapper to the recursive call
	float best_var = -1; // an impossible value, no mark that there is no best_var at the moment
	find_best_r(vet, n, k, partitions, best_partitions, &best_var, 0);
}

int is_valid(int* sol, int n, int k) {
	int min = n / k;
	int max = n / k + 1;
	for (int i = 1; i <= k; i++) {
		int count = 0;
		for (int j = 0; j < n; j++) {
			if (sol[j] == i)
				count++;
		}
		if (count < min || count > max)
			return 0;
	}
	return 1;
}

float variance(int *vet, int *partitions, int n, int k) {
	int p, i;
	// let's compute k sums (starting with index 1)
	int* sums = calloc(k + 1, sizeof(int));
	// let's collect the sum for each partition index
	for (p = 1; p <= k; p++) {
		for (i = 0; i < n; i++) {
			if (partitions[i] == p)
				sums[p] += vet[i];
		}
	}
	// let's compute the average
	float average = 0;
	for (p = 1; p <= k; p++)
		average += sums[p];
	average = average / k; // float / int is promoted to float / float
	// now the variance
	float variance = 0;
	for (p = 1; p <= k; p++) {
		float delta = sums[p] - average;
		delta *= delta;
		variance += delta;
	}
	variance = variance / (k - 1);
	return variance;
}

void find_best_r(int pos, int k, int n, int *val, int *sol, int *best, float *best_value) {
	if (pos == n) {
		if (is_valid(sol, n, k) == 1) {
			float value = variance(val, sol, n, k);
			if (*best_value == -1 || value < *best_value) {
				copy_partitions(sol, best, n);
				*best_value = value;
			}
		}
		return;
	}
	for (int i = 1; i <= k; i++) {
		sol[pos] = i;
		find_best_r(pos + 1, k, n, val, sol, best, best_value);
	}
}



int main() {
	int vet[] = {1, 2, 3, 4, 5};
	partition(vet, 5, 4);
	int* partitions = (int *) calloc(5, sizeof(int));
	int* best_partitions = (int*) calloc(5, sizeof(int));
	assign_partitions(vet, 5, 4, partitions, best_partitions);
	// show the result
	for (int p = 1; p <= 4; p++) {
		printf(" partition %d: ", p);
		for (int i = 0; i < 5; i++) {
			if (best_partitions[i] == p)
				printf(" %d", vet[i]);
		}
		printf("\n");
	}
	return 0;
}