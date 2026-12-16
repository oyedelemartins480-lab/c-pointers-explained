// A pointer is a variable that holds an address. That's all it is.
//
//      age                 p
//   +------+           +--------+
//   |  19  |  <------- |  &age  |
//   +------+           +--------+
//
//   &age   "where does age live?"
//   *p     "what is at the address in p?"
#include <stdio.h>

int main(void) {
    int age = 19;
    int *p = &age;

    printf("age is %d\n", age);
    printf("*p is %d\n", *p);
    printf("p holds age's address: %s\n", p == &age ? "yes" : "no");

    *p = 20;  // go to that address and change what is there
    printf("after *p = 20, age is %d\n", age);
    return 0;
}

// TRY: print the address itself with printf("%p\n", (void *)p);
//      Run it twice. Why is it different each time?
