#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Helper function to expand around a center and return the length
int expandAroundCenter(char* s, int left, int right, int n) {
    while (left >= 0 && right < n && s[left] == s[right]) {
        left--;
        right++;
    }
    // Length is (right - 1) - (left + 1) + 1
    return right - left - 1;
}

char* longestPalindrome(char* s) {
    int n = strlen(s);
    if (n < 1) return "";

    int start = 0, maxLen = 0;

    for (int i = 0; i < n; i++) {
        // Case 1: Odd length (e.g., "aba")
        int len1 = expandAroundCenter(s, i, i, n);
        // Case 2: Even length (e.g., "bb")
        int len2 = expandAroundCenter(s, i, i + 1, n);

        int currentMax = (len1 > len2) ? len1 : len2;

        if (currentMax > maxLen) {
            maxLen = currentMax;
            // Calculate the starting index of the palindrome
            start = i - (currentMax - 1) / 2;
        }
    }

    // Allocate memory for the result (+1 for null terminator)
    char* result = (char*)malloc((maxLen + 1) * sizeof(char));
    strncpy(result, s + start, maxLen);
    result[maxLen] = '\0';

    return result;
}