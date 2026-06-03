/*
Write the function
char *merge_string (char *s1, char *s2);
which receives in input two strings s1 and s2, including only small alphabetic characters (a−z). The function must
verify that the strings include only alphabetical characters sorted in ascending order. Moreover, it must apply the
merge algorithm to generate a new string including all characters of s1 and s2 alphabetically sorted. The function
must dynamically allocate the newly generated string and return its pointer.
For example, if s1 = ‘‘abcdxyz’’ and s2 = ‘‘abcdefgh’’ the function must generate the string ‘‘aabbccddefghxyz’’
and return its pointer.
*/

#include <stdlib.h>
#include <string.h>

char *merge_string(char *s1, char *s2) {
    if (s1 == NULL || s2 == NULL) {
        return NULL;
    }
    
    // Check that s1 contains only lowercase letters and is sorted */
    int len1 = strlen(s1);
    for (int i = 0; i < len1; i++) {
        if (s1[i] < 'a' || s1[i] > 'z' || (i > 0 && s1[i] < s1[i - 1])) {
            return NULL;
        }
    }

    // Check that s2 contains only lowercase letters and is sorted */
    int len2 = strlen(s2);
    for (int i = 0; i < len2; i++) {
        if (s2[i] < 'a' || s2[i] > 'z' || (i > 0 && s2[i] < s2[i - 1])) {
            return NULL;
        }
    }

    char* result = malloc((len1 + len2 + 1) * sizeof(char));
    if (result == NULL) {
        return NULL;
    }

    int i = 0, j = 0, k = 0;

    while (i < len1 && j < len2) {
        if (s1[i] <= s2[j]) {
            result[k++] = s1[i++];
        } else {
            result[k++] = s2[j++];
        }
    }
    while (i < len1) {
        result[k++] = s1[i++];
    }
    while (j < len2) {
        result[k++] = s2[j++];
    }
    result[k] = '\0';
    return result;
}