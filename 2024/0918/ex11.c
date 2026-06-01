#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*
Exercise 11 (3.0 points)
Write the function
char *reorder_string (char *s1, int *v);
which receives a string s1 and an array of integer v as parameters. The function must allocate a new string s2 of the
same length as s1 and copy all characters from s1 into s2 moving each character into the position specified by the
array v.
For example, if s1 = ‘‘abcdefgh’’ and v = {7, 4, 3, 0, 1, 2, 5, 6}, function reorder string must
generate s2 = ‘‘defcbgha’’ and return its pointer. The function must also verify the correctness of the array v
as far as values out of bound are concerned. For example, the values 8 (or −2) should not be included in v as they
do not indicate correct characters within string s1. In this case, the function should generate a warning and return a
NULL string. All other possible errors (e.g., duplicated or absent values must not be verified).
*/

char* reorder_string(char *s1, int *v) {
    if (s1 == NULL || v == NULL) {
        return NULL;
    }
    
    int len = strlen(s1);
    for (int i = 0; i < len; i++) {
        if (v[i] < 0 || v[i] >= len) {
            printf("Error: index v[%d] = %d is out of bounds [0, %d]\n",  i, v[i], len - 1);
            exit(EXIT_FAILURE);
        }
    }
    
    char* s2 = (char *) malloc((len + 1) * sizeof(char));
    if (s2 == NULL) {
        perror("malloc");
        exit(EXIT_FAILURE);
    }
    
    for (int i = 0; i < len; i++) {
        s2[v[i]] = s1[i];
    }
    
    s2[len] = '\0';
    return s2;
}
