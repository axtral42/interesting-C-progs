/* Function pointers in C. Allows to dynamically choose and apply a function by
 * passing the pointer. can be seen in JS and python as callback functions and
 * in java as virtual functions. Author: Ansh Sharma
 */

#include <stdio.h>

void add(int i, int j, int *r) { *r = i + j; }

void sub(int i, int j, int *r) { *r = i - j; }
void mul(int i, int j, int *r) { *r = i * j; }
void div(int i, int j, int *r) { *r = i / j; }

int main(int argc, char *argv[]) {
  void (*fp)(int, int, int *);
  // treat it like a function declaration. void is the return type, (*fp) is the
  // name and (int,int,int*) are declarations. *fp is used to define that fp is
  // a pointer to a function instead of a name, but if we did void *fp it could
  // be interpreted as void* fp i.e the function returns a void pointer. hence
  // we add () to give *fp precedence (like arithmetic) and thus the argument
  // becomes void (*fp)(args) as the declaration of function pointer. this works
  // as in C function names resolve to pointers (like arrays and strings) and
  // hence writing fp(args) is similar to add(args.)

  int x = 1, y = 2, res, choice;
  scanf("%d", &choice);
  switch (choice) {
  case 1:
    fp = add; // works because by default function names resolve to pointers
    break;

  case 2:
    fp = sub;
    break;

  case 3:
    fp = mul;
    break;

  case 4:
    fp = div;
    break;
  }
  (*fp)(x, y, &res);
  //() for precedence and * to dereference fp and point to the func def
  printf("%d", res);
  fp(x, y, &res);
  printf("%d", res);
  // works the same as above because (args) has higher
  // precedence than * so when the compiler sees (args) i.e
  // function call operator it automatically assumes the thing
  // behind it is a pointer to function name and hence
  // deferences it. basically fp=(*fp) in this context
  return 0;
}
