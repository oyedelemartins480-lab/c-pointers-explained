// p + 1 doesn't mean "one byte later". It means "the next item",
// however big an item is. The compiler multiplies for you.
//
//   scores:  | 70 | 85 | 62 | 91 |
//              ^    ^
//              p   p+1          4 bytes apart for int
//
// And a[i] is just another way to write *(a + i).
#include <stdio.h>

int main(void) {
    int scores[] = {70, 85, 62, 91};
    int *p = scores;  // an array's name turns into a pointer to its first item

    printf("scores[2] = %d, *(p + 2) = %d\n", scores[2], *(p + 2));
    printf("ints are %zu bytes, and p + 1 is %td bytes after p\n", sizeof *p, (char *)(p + 1) - (char *)p);

    int total = 0;
    int *end = scores + 4;  // one past the last. Fine to hold, never to read.
    for (int *q = scores; q < end; q++) total += *q;
    printf("total = %d\n", total);
    return 0;
}

// TRY: change the loop to q <= end and run it. The checker catches you reading
//      outside the array. Without it, this bug can stay hidden for months.
