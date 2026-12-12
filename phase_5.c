#include <assert.h>
#include <stdio.h>

int f(int a1, int a2) {
  assert(a1 >= a2);
  if (a2 == 0 || a1 == a2) {
    return 1;
  }
  return f(a1 - 1, a2 - 1) + f(a1 - 1, a2);
}

int main(int argc, char *argv[]) {
  for (int a1 = 0; a1 <= 0x14; ++a1) {
    for (int a2 = 0; a2 <= a1; ++a2) {
      if (f(a1, a2) == 0x1f48) {
        printf("ans: a1 = %d, a2 = %d", a1, a2);
        return 0;
      }
    }
  }
  printf("No ans found");
  return 0;
}
