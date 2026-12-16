// How Python's list works underneath: when it's full, get a bigger block and
// move in. Doubling keeps the moves rare, so each push is cheap on average.
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int *items;
    size_t count, capacity;
} Vec;

static int vec_push(Vec *v, int value) {
    if (v->count == v->capacity) {
        size_t bigger = v->capacity ? v->capacity * 2 : 2;
        // Into a temporary first. If realloc fails it returns NULL and the old
        // block is still yours. v->items = realloc(...) would lose it.
        int *moved = realloc(v->items, bigger * sizeof *moved);
        if (!moved) return 0;
        v->items = moved;
        v->capacity = bigger;
        printf("grew to %zu\n", bigger);
    }
    v->items[v->count++] = value;  // v->count is short for (*v).count
    return 1;
}

int main(void) {
    Vec v = {0};
    for (int i = 1; i <= 9; i++)
        if (!vec_push(&v, i * 10)) { free(v.items); return 1; }

    printf("%zu items, room for %zu, last is %d\n", v.count, v.capacity, v.items[v.count - 1]);
    free(v.items);
    return 0;
}
