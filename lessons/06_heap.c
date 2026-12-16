// Local variables vanish when their function returns. malloc gives you memory
// that stays until you free it. Three rules:
//
//   1. Check it. malloc returns NULL when there is none.
//   2. Free it exactly once.
//   3. Don't touch it afterwards.
#include <stdio.h>
#include <stdlib.h>

static int *squares(size_t n) {
    int *a = malloc(n * sizeof *a);  // sizeof *a stays right if the type changes
    if (!a) return NULL;
    for (size_t i = 0; i < n; i++) a[i] = (int)(i * i);
    return a;  // the caller owns it now, and must free it
}

int main(void) {
    size_t n = 6;
    int *a = squares(n);
    if (!a) return 1;

    for (size_t i = 0; i < n; i++) printf("%d ", a[i]);
    printf("\n");

    free(a);
    a = NULL;  // a later mistake now crashes at once, not somewhere random
    printf("freed\n");
    return 0;
}

// TRY: delete the free() and run it. Then put back two of them.
