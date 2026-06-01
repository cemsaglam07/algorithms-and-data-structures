#include <stdio.h>
#include <string.h>

/*
Write the following C function:
void lcp (char** string, int n);
To find the Longest Common Prefix among strings. The function receives an array of pointers to strings (string); n
indicates the number of strings. Each string has a maximum length of 20 characters. The function finds the longest
common prefix among the strings.
For example, if the input strings are the following {‘‘flower’’, ‘‘flow’’, ‘‘flight’’}, the function must
display (on the standard output) ‘‘fl’’.
*/

int isCommonChar(char **string, int n, int pos, char c) {
    for (int i = 0; i < n; i++) {
        if (string[i][pos] == '\0' || string[i][pos] != c) {
            return 0;
        }
    }
    return 1;
}

// PREFIX!!
void lcp(char** string, int n) {
    if (n <= 0 || string == NULL) {
        printf("\n");
        return;
    }

    int prefixLen = 0;
    // For each character position i in the first string:
    for (int pos = 0; string[0][pos] != '\0'; pos++) {
        // Check if all other strings have the same character at position i
        if (isCommonChar(string, n, pos, string[0][pos])) {
            prefixLen++;
        } else {
            break;
        }
    }

    for (int pos = 0; pos < prefixLen; pos++) {
        printf("%c", string[0][pos]);
    }
    printf("\n");
}