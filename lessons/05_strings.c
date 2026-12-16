// A string is a char array that ends in a zero byte. No length is stored
// anywhere. Every string function walks until it meets that zero.
//
//   | L | a | g | o | s | \0 |      5 letters, 6 bytes
#include <stdio.h>
#include <string.h>

static size_t length(const char *s) {
    const char *p = s;
    while (*p) p++;
    return (size_t)(p - s);  // subtracting pointers counts the items between them
}

static void reverse(char *s) {
    if (!*s) return;
    for (char *a = s, *b = s + length(s) - 1; a < b; a++, b--) {
        char t = *a;
        *a = *b;
        *b = t;
    }
}

int main(void) {
    char city[] = "Lagos";          // your own copy, safe to change
    const char *fixed = "Lagos";    // points at read-only text

    printf("length: %zu (strlen agrees: %zu), size: %zu bytes\n", length(city), strlen(city), sizeof city);
    reverse(city);
    printf("reversed: %s\n", city);
    printf("literal: %s\n", fixed);
    return 0;
}

// TRY: drop the const and call reverse() on the literal. It crashes: the text
//      lives in memory you aren't allowed to write to.
