#define SV_IMPLEMENTATION
#include "../sv.c"
#include <stdio.h>

void test_initialization() {
  SV msg = SV("This is a message");
  printf(SV_FORMAT "\n", SV_ARG(msg));

  char arr[] = {'H', 'i'};
  SV msg2 = sv_from_str(arr, sizeof(arr));
  printf(SV_FORMAT "\n", SV_ARG(msg2));
}

void test_comparisons() {
  // Equals
  SV a = SV("Hi");
  SV b = SV("Hi");
  SV c = SV("Hello");
  SV d = SV("Ai");

  if (!sv_equals(a, b)) {
    printf("ERROR(test_comparisons): a and b should be equal.\n");
  }

  if (sv_equals(a, c)) {
    printf("ERROR(test_comparisons): a and c should NOT be equal.");
  }

  if (sv_equals(a, d)) {
    printf("ERROR(test_comparisons): a and d should NOT be equal.");
  }
}

int main() {
  test_initialization();
  test_comparisons();

  return 0;
}
