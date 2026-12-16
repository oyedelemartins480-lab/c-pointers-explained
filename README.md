<p align="center"><img src="assets/banner.svg" alt="c-pointers-explained" width="100%"></p>

[![CI](https://github.com/oyedelemartins480-lab/c-pointers-explained/actions/workflows/ci.yml/badge.svg)](https://github.com/oyedelemartins480-lab/c-pointers-explained/actions/workflows/ci.yml) ![C11](https://img.shields.io/badge/C11-a78bfa?style=flat&labelColor=0e131b) ![10 lessons](https://img.shields.io/badge/10%20lessons-a78bfa?style=flat&labelColor=0e131b) ![leak checked](https://img.shields.io/badge/leak%20checked-a78bfa?style=flat&labelColor=0e131b) [![MIT](https://img.shields.io/badge/licence-MIT-8b98a9?style=flat)](LICENSE)

Pointers stop being scary when you can see what they do. These are ten programs of about thirty lines each. Every one starts with a drawing or a plain sentence, runs on its own, and most end with something to break on purpose.

## Start

```bash
git clone https://github.com/oyedelemartins480-lab/c-pointers-explained
cd c-pointers-explained
make
make run N=01
```

You need `gcc` or `clang` and `make`. On Windows, use WSL.

```console
$ make run N=01
age is 19
*p is 19
p holds age's address: yes
after *p = 20, age is 20

$ make run N=08
10 -> 20 -> 30 -> NULL
10 -> 30 -> NULL
30 -> NULL
NULL
```

## The lessons

| | Lesson | What clicks |
| --- | --- | --- |
| 01 | [Address](lessons/01_address.c) | A pointer holds an address. That's all |
| 02 | [Swap](lessons/02_swap.c) | Functions get copies, so why `scanf` needs `&` |
| 03 | [Arithmetic](lessons/03_arithmetic.c) | `a[i]` is `*(a + i)` |
| 04 | [Array decay](lessons/04_array_decay.c) | Why you pass the length too |
| 05 | [Strings](lessons/05_strings.c) | It's an array that ends in zero |
| 06 | [Heap](lessons/06_heap.c) | `malloc`, `free`, and who owns what |
| 07 | [Growing array](lessons/07_growing_array.c) | How Python's `list` works inside |
| 08 | [Linked list](lessons/08_linked_list.c) | Why pointers to pointers are useful |
| 09 | [Function pointers](lessons/09_function_pointers.c) | Callbacks, and how `qsort` sorts anything |
| 10 | [const and void](lessons/10_const_and_void.c) | Reading real header files |

## Break things safely

Normally C does nothing when you read outside an array. It just carries on with nonsense. Every lesson here is compiled with **AddressSanitizer**, which stops and shows you the exact line.

Do the `TRY` at the bottom of a lesson, then `make run N=03` again. Reading the error is half of the lesson.

Add the same flags to your own coursework:

```bash
gcc -Wall -Wextra -g -fsanitize=address,undefined main.c -o main
```

## The whole thing on one card

```c
int  x = 5;
int *p = &x;        // & = address of
*p = 6;             // * = go there
p->field            // same as (*p).field
p + 1               // next item, not next byte
int *a = malloc(n * sizeof *a);
free(a); a = NULL;
```

| Symptom | Usual cause |
| --- | --- |
| Segmentation fault | Used a NULL or uninitialised pointer |
| Works sometimes | Used memory after freeing it, or returned the address of a local |
| Garbage at the end of a string | No room left for the `\0` |
| Memory keeps growing | A `malloc` with no `free` |

`make check` runs every lesson, compares its output and fails on any leak or memory error.

## Licence

MIT. See [LICENSE](LICENSE).

---

Built by [Martins Oyedele](https://wmars.live) in Lagos, Nigeria.
