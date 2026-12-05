#include <stdlib.h>
#include <string.h>

static void expandAroundCenter(const char *s, int n, int left, int right,
                               int *bestStart, int *bestMaxLen) {
    while (left >= 0 && right < n && s[left] == s[right]) {
        left--;
        right++;
    }

    int currentLen = right - left - 1;
    if (currentLen > *bestMaxLen) {
        *bestMaxLen = currentLen;
        *bestStart = left + 1;
    }
}

char* longestPalindrome(char* s) {
    if (s == NULL) {
        return NULL;
    }

    int n = (int)strlen(s);
    if (n == 0) {
        char *empty = (char *)malloc(1);
        if (empty != NULL) {
            empty[0] = '\0';
        }
        return empty;
    }

    int bestStart = 0;
    int bestMaxLen = 1;

    for (int i = 0; i < n; i++) {
        // Odd-length palindrome centered at i
        expandAroundCenter(s, n, i, i, &bestStart, &bestMaxLen);
        // Even-length palindrome centered between i and i + 1
        expandAroundCenter(s, n, i, i + 1, &bestStart, &bestMaxLen);
    }

    char *result = (char *)malloc((size_t)bestMaxLen + 1);
    if (result != NULL) {
        memcpy(result, s + bestStart, (size_t)bestMaxLen);
        result[bestMaxLen] = '\0';
    }

    return result;
}