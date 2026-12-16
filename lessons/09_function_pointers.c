// Functions live at addresses too, so you can pass one to another function.
// That's a callback, and it is how qsort can sort anything.
//
//   int (*cmp)(int, int)     cmp is a pointer to a function taking two ints
//   int  *cmp (int, int)     cmp is a function returning int*. The brackets matter!
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct { const char *name; int score; } Student;

static int by_score(const void *a, const void *b) {
    const Student *x = a, *y = b;
    return (y->score > x->score) - (y->score < x->score);  // y - x could overflow
}

static int by_name(const void *a, const void *b) {
    return strcmp(((const Student *)a)->name, ((const Student *)b)->name);
}

static void show(const char *title, Student *s, size_t n, int (*cmp)(const void *, const void *)) {
    qsort(s, n, sizeof *s, cmp);
    printf("%s:", title);
    for (size_t i = 0; i < n; i++) printf(" %s(%d)", s[i].name, s[i].score);
    printf("\n");
}

int main(void) {
    Student s[] = {{"Tobi", 71}, {"Ada", 88}, {"Musa", 93}, {"Efe", 65}};
    show("by score", s, 4, by_score);
    show("by name", s, 4, by_name);
    return 0;
}
