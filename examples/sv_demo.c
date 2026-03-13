#define SV_IMPLEMENTATION
#include "../sv.h"
#include <assert.h>
#include <stdio.h>

void test_passed(const char *name) { printf("%s passed\n", name); }

void test_initialization() {
  SV msg = SV("This is a message");

  char arr[] = {'H', 'i'};
  SV msg2 = sv_from_str(arr, sizeof(arr));

  assert(msg.count == sizeof("This is a message") - 1);
  assert(sv_equals(msg2, SV("Hi")));

  test_passed("test_initialization");
}

void test_comparisons() {
  // Equals
  SV a = SV("Hi");
  SV b = SV("Hi");
  SV c = SV("Hello");
  SV d = SV("Ai");

  assert(sv_equals(a, b));
  assert(!sv_equals(a, c));
  assert(!sv_equals(a, d));

  // Starts with
  a = SV("This is a message");
  b = SV("This is a");
  c = SV("This is not");
  d = SV("This is a larger message");

  assert(sv_starts_with(a, b));
  assert(!sv_starts_with(a, c));
  assert(!sv_starts_with(a, d));

  // Ends with
  a = SV("This is a message");
  b = SV("message");
  c = SV("not a message");
  d = SV("This is a larger message");

  assert(sv_ends_with(a, b));
  assert(!sv_ends_with(a, c));
  assert(!sv_ends_with(a, d));

  test_passed("test_comparisons");
}

void test_slicings() {
  SV a = SV("This is a message");

  SV b = SV("This");
  SV c = sv_slice(a, 0, 4);
  assert(sv_equals(b, c));

  SV d = SV("is");
  SV e = sv_slice(a, 5, 2);
  assert(sv_equals(d, e));

  SV f = SV("is a");
  SV g = sv_slice(a, 5, 4);
  assert(sv_equals(f, g));

  test_passed("test_slicings");
}

int main() {
  test_initialization();
  test_comparisons();
  test_slicings();

  return 0;
}
