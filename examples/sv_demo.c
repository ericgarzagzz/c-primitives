#define SV_IMPLEMENTATION
#include "../sv.h"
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
    printf("ERROR(test_comparisons): a and c should NOT be equal.\n");
  }

  if (sv_equals(a, d)) {
    printf("ERROR(test_comparisons): a and d should NOT be equal.\n");
  }

  // Starts with
  a = SV("This is a message");
  b = SV("This is a");
  c = SV("This is not");
  d = SV("This is a larger message");

  if (!sv_starts_with(a, b)) {
    printf("ERROR(test_comparisons): a should start with b.\n");
  }

  if (sv_starts_with(a, c)) {
    printf("ERROR(test_comparisons): a should NOT start with c.\n");
  }

  if (sv_starts_with(a, d)) {
    printf("ERROR(test_comparisons): a should NOT start with d.\n");
  }

  // Ends with
  a = SV("This is a message");
  b = SV("message");
  c = SV("not a message");
  d = SV("This is a larger message");

  if (!sv_ends_with(a, b)) {
    printf("ERROR(test_comparisons): a should end with b.\n");
  }

  if (sv_ends_with(a, c)) {
    printf("ERROR(test_comparisons): a should NOT end with c.\n");
  }

  if (sv_ends_with(a, d)) {
    printf("ERROR(test_comparisons): a should NOT end with d.\n");
  }
}

void test_slicings() {
  SV a = SV("This is a message");

  SV b = SV("This");
  SV c = sv_slice(a, 0, 4);
  if (!sv_equals(b, c)) {
    printf("ERROR(test_slicings): expected \"" SV_FORMAT
           "\" but got \"" SV_FORMAT "\"\n",
           SV_ARG(b), SV_ARG(c));
  }

  SV d = SV("is");
  SV e = sv_slice(a, 5, 2);
  if (!sv_equals(d, e)) {
    printf("ERROR(test_slicings): expected \"" SV_FORMAT
           "\" but got \"" SV_FORMAT "\"\n",
           SV_ARG(d), SV_ARG(e));
  }

  SV f = SV("is a");
  SV g = sv_slice(a, 5, 4);
  if (!sv_equals(f, g)) {
    printf("ERROR(test_slicings): expected \"" SV_FORMAT
           "\" but got \"" SV_FORMAT "\"\n",
           SV_ARG(f), SV_ARG(g));
  }
}

int main() {
  test_initialization();
  test_comparisons();
  test_slicings();

  return 0;
}
