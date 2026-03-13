#define SV_IMPLEMENTATION
#include <assert.h>
#include <stdio.h>

#include "../sv.h"

void test_passed(const char* name) { printf("%s passed\n", name); }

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

void test_chopping() {
  SV a = SV("This is a message");

  assert(sv_chop_prefix(&a, SV("This ")));
  assert(sv_equals(a, SV("is a message")));

  assert(!sv_chop_prefix(&a, SV("That ")));
  assert(sv_equals(a, SV("is a message")));

  assert(sv_chop_suffix(&a, SV(" message")));
  assert(sv_equals(a, SV("is a")));

  assert(!sv_chop_suffix(&a, SV(" missing")));
  assert(sv_equals(a, SV("is a")));

  SV b = SV("prefix");
  assert(sv_chop_prefix(&b, SV("prefix")));
  assert(b.count == 0);

  SV c = SV("suffix");
  assert(sv_chop_suffix(&c, SV("suffix")));
  assert(c.count == 0);

  test_passed("test_chopping");
}

void test_searching() {
  SV a = SV("bananas");

  assert(sv_find(a, SV("ban")) == 0);
  assert(sv_find(a, SV("ana")) == 1);
  assert(sv_find(a, SV("nas")) == 4);
  assert(sv_find(a, SV("apple")) == (size_t)-1);

  assert(sv_find_substring(a, SV("ana"), 2) == 3);
  assert(sv_find_substring(a, SV("ana"), 4) == (size_t)-1);
  assert(sv_find_substring(a, SV("s"), a.count + 1) == (size_t)-1);

  assert(sv_find(a, SV("")) == 0);
  assert(sv_find_substring(a, SV(""), 4) == 4);
  assert(sv_find_substring(a, SV(""), a.count) == a.count);

  test_passed("test_searching");
}

int main() {
  test_initialization();
  test_comparisons();
  test_slicings();
  test_chopping();
  test_searching();

  return 0;
}
