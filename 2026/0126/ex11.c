void transform(char *s, char **mat1, char **mat2, int n) {
    // Initialize mat1 and mat2, both square matrices of size n
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            mat1[i][j] = '-';
            mat2[i][j] = '-';
        }
    }
    // Fill mat1
    int k = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (s[k] != '\0') {
                mat1[i][j] = s[k++];
            }
        }
    }
    // Fill mat2
    int k = 0;
    for (int j = n - 1; j >= 0; j--) {
        for (int i = n - 1; i >= 0; i--) {
            if (s[k] != '\0') {
                mat2[i][j] = s[k++];
            }
        }
    }
}