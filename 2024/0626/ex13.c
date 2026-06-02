#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORD 1024

void* util_malloc(size_t size) {
    void *p = malloc(size == 0 ? 1 : size);
    if (p == NULL) {
        perror("malloc");
        exit(EXIT_FAILURE);
    }
    return p;
}

char* copy_string(char *src) {
    char *dst = util_malloc(strlen(src) + 1);
    strcpy(dst, src);
    return dst;
}

int valid_acronym(char *sol) {
    int previous_type = -1;
    int letter_case = 0;
    int has_letter = 0;
    int has_digit = 0;

    /*
        type:
        0 = digit
        1 = letter

        letter_case:
        0 = no letter seen yet
        1 = lowercase letters
        2 = uppercase letters
    */

    for (int i = 0; sol[i] != '\0'; i++) {
        char ch = sol[i];
        int current_type;
        if (isdigit(ch)) {
            current_type = 0;
            has_digit = 1;
        } else if (islower(ch)) {
            current_type = 1;
            has_letter = 1;
            if (letter_case == 2)
                return 0;
            letter_case = 1;
        } else if (isupper(ch)) {
            current_type = 1;
            has_letter = 1;
            if (letter_case == 1)
                return 0;
            letter_case = 2;
        } else {
            return 0;
        }
        if (previous_type == current_type)
            return 0;
        previous_type = current_type;
    }
    return has_letter && has_digit;
}

// Implement cartesian product, equivalent to a nested for-loop:
void cartesian_product(int pos, int num_sets, int *set_sizes, char **sets, char *sol, FILE *fout, int *count) {
    if (pos >= num_sets) {
        sol[pos] = '\0';
        if (valid_acronym(sol)) {
            if (*count > 0)
                fprintf(fout, ", ");
            fprintf(fout, "%s", sol);
            (*count)++;
        }
        return;
    }
    for (int i = 0; i < set_sizes[pos]; i++) {
        sol[pos] = sets[pos][i];
        cartesian_product(pos + 1, num_sets, set_sizes, sets, sol, fout, count);
    }
}

void acronym(char *nameI, char *nameO) {
    FILE *fin = fopen(nameI, "r");
    if (fin == NULL) {
        perror(nameI);
        exit(EXIT_FAILURE);
    }
    FILE *fout = fopen(nameO, "w");
    if (fout == NULL) {
        perror(nameO);
        fclose(fin);
        exit(EXIT_FAILURE);
    }

    int n;
    if (fscanf(fin, "%d", &n) != 1 || n < 0) {
        printf("Invalid input file\n");
        fclose(fin);
        fclose(fout);
        exit(EXIT_FAILURE);
    }

    char** sets = util_malloc(n * sizeof(*sets));
    int* set_sizes = util_malloc(n * sizeof(*set_sizes));

    char buffer[MAX_WORD];
    for (int i = 0; i < n; i++) {
        if (fscanf(fin, "%1023s", buffer) != 1) {
            printf("Invalid input file\n");
            for (int j = 0; j < i; j++)
                free(sets[j]);
            free(sets);
            free(set_sizes);
            fclose(fin);
            fclose(fout);
            exit(EXIT_FAILURE);
        }
        sets[i] = copy_string(buffer);
        set_sizes[i] = strlen(sets[i]);
    }

    char *sol = util_malloc((n + 1) * sizeof(*sol));
    int count = 0;

    cartesian_product(0, n, set_sizes, sets, sol, fout, &count);
    printf("\n");

    free(sol);
    for (int i = 0; i < n; i++)
        free(sets[i]);
    free(sets);
    free(set_sizes);
    fclose(fin);
    fclose(fout);
}

int main(int argc, char **argv) {
    if (argc != 3) {
        printf("Usage: %s <input_file> <output_file>\n", argv[0]);
        return EXIT_FAILURE;
    }
    acronym(argv[1], argv[2]);
    return EXIT_SUCCESS;
}
