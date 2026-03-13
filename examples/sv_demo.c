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
}

void test_filters() {
  // Starts with
  SV a = SV("This is a message");
  SV b = SV("This is a");
  SV c = SV("This is not");
  SV d = SV("This is a larger message");

  if (!sv_starts_with(a, b)) {
    printf("ERROR(test_filters): a should start with b.\n");
  }

  if (sv_starts_with(a, c)) {
    printf("ERROR(test_filters): a should NOT start with c.\n");
  }

  if (sv_starts_with(a, d)) {
    printf("ERROR(test_filters): a should NOT start with d.\n");
  }

  // Ends with
  a = SV("This is a message");
  b = SV("message");
  c = SV("not a message");
  d = SV("This is a larger message");

  if (!sv_ends_with(a, b)) {
    printf("ERROR(test_filters): a should end with b.\n");
  }

  if (sv_ends_with(a, c)) {
    printf("ERROR(test_filters): a should NOT end with c.\n");
  }

  if (sv_ends_with(a, d)) {
    printf("ERROR(test_filters): a should NOT end with d.\n");
  }
}

int main() {
  test_initialization();
  test_comparisons();
  test_filters();

  return 0;
}
