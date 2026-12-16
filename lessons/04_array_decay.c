// Passing an array to a function passes only a pointer to the first item.
// The size is lost, so you have to send it along.
#include <stdio.h>

static double mean(const int *a, size_t n) {
    long sum = 0;
    for (size_t i = 0; i < n; i++) sum += a[i];
    return n ? (double)sum / (double)n : 0.0;
}

int main(void) {
    int marks[] = {60, 70, 80, 90, 100};
    size_t n = sizeof marks / sizeof marks[0];  // works here, where marks is a real array

    printf("items: %zu\n", n);
    printf("mean:  %.1f\n", mean(marks, n));
    return 0;
}

// TRY: move the sizeof trick inside mean(). It gives the size of a pointer,
//      and modern compilers warn you about it.
