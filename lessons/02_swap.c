// C copies arguments. A function gets photocopies, not the originals.
// To change the original, hand over its address.
#include <stdio.h>

static void broken_swap(int a, int b) {
    int t = a;
    a = b;
    b = t;  // swaps two photocopies, then throws them away
    (void)a; (void)b;
}

static void swap(int *a, int *b) {
    int t = *a;
    *a = *b;
    *b = t;
}

int main(void) {
    int x = 1, y = 2;

    broken_swap(x, y);
    printf("broken_swap: x=%d y=%d\n", x, y);

    swap(&x, &y);
    printf("swap:        x=%d y=%d\n", x, y);
    return 0;
}

// This is why scanf needs the &: it has to write into your variable.
