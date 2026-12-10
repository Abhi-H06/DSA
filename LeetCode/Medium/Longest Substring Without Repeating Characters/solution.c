#include <string.h>
#include <math.h>

#define MAX(a, b) ((a) > (b) ? (a) : (b))

int lengthOfLongestSubstring(char * s) {
    int n = strlen(s);
    int max_len = 0;
    int left = 0;
    
    // last_indices stores the last seen position of each character.
    // Initialize all values to -1.
    int last_indices[128];
    for (int i = 0; i < 128; i++) {
        last_indices[i] = -1;
    }

    for (int right = 0; right < n; right++) {
        unsigned char current_char = s[right];

        // If the character was seen before AND it's inside the current window
        if (last_indices[current_char] >= left) {
            // Move the left pointer past the previous occurrence
            left = last_indices[current_char] + 1;
        }

        // Update the last seen index for the character
        last_indices[current_char] = right;

        // Update the maximum length found
        max_len = MAX(max_len, right - left + 1);
    }

    return max_len;
}