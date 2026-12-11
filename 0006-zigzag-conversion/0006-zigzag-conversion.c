#include <stdlib.h>
#include <string.h>

char* convert(char* s, int numRows) {
    int n = strlen(s);
    
    // Edge case: no zigzag needed
    if (numRows == 1 || numRows >= n) {
        char* res = (char*)malloc((n + 1) * sizeof(char));
        strcpy(res, s);
        return res;
    }

    // Allocate a buffer for each row and an array to track each row's length
    char** rows = (char**)malloc(numRows * sizeof(char*));
    int* rowLen = (int*)calloc(numRows, sizeof(int));
    for (int i = 0; i < numRows; i++) {
        rows[i] = (char*)malloc((n + 1) * sizeof(char));
    }

    int currRow = 0;
    int goingDown = 0;

    // Distribute characters into their respective rows
    for (int i = 0; i < n; i++) {
        rows[currRow][rowLen[currRow]++] = s[i];

        // Reverse direction at the top or bottom row
        if (currRow == 0 || currRow == numRows - 1) {
            goingDown = !goingDown;
        }
        currRow += goingDown ? 1 : -1;
    }

    // Concatenate all rows into the final result string
    char* result = (char*)malloc((n + 1) * sizeof(char));
    int idx = 0;
    for (int i = 0; i < numRows; i++) {
        memcpy(result + idx, rows[i], rowLen[i]);
        idx += rowLen[i];
        free(rows[i]); // Clean up row memory
    }
    result[n] = '\0';

    free(rows);
    free(rowLen);
    return result;
}