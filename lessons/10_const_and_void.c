// Two things you'll see in every real header file.
//
// const: read the type from right to left.
//   const int *p        p is a pointer to an int that is const     can't change *p
//   int *const p        p is a const pointer to an int             can't change p
//
// void *: an address with no type. You can't use * on it until you say what it is.
#include <stdio.h>
#include <string.h>

static void swap_any(void *a, void *b, size_t size) {
    unsigned char *x = a, *y = b;  // look at it as raw bytes
    for (size_t i = 0; i < size; i++) {
        unsigned char t = x[i];
        x[i] = y[i];
        y[i] = t;
    }
}

int main(void) {
    double a = 1.5, b = 2.5;
    swap_any(&a, &b, sizeof a);
    printf("doubles: %.1f %.1f\n", a, b);

    char s[6] = "left", t[6] = "right";
    swap_any(s, t, sizeof s);
    printf("strings: %s %s\n", s, t);

    int n = 5, m = 9;
    const int *look = &n;   // may move, may not change what it sees
    int *const fixed = &n;  // may change n, may not move
    *fixed = 6;
    printf("through look: %d\n", *look);
    look = &m;
    printf("look moved: %d\n", *look);
    return 0;
}
