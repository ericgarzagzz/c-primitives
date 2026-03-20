#define ARENA_IMPLEMENTATION
#include <assert.h>
#include <stdalign.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "../arena.h"

struct TestStruct {
  char a;
  double b;
  int c;
};

void test_passed(const char* name) { printf("%s passed\n", name); }

void test_initialization() {
  struct Arena arena;

  arena_init(&arena, 64);

  assert(arena.first == NULL);
  assert(arena.current == NULL);
  assert(arena.default_block_size == 64);

  test_passed("test_initialization");
}

void test_allocations() {
  struct Arena arena;
  arena_init(&arena, 64);

  // Alignment
  char* c = arena_alloc(&arena, sizeof(char));
  int* i = arena_alloc(&arena, sizeof(int));
  double* d = arena_alloc(&arena, sizeof(double));
  struct TestStruct* s = arena_alloc(&arena, sizeof(struct TestStruct));

  assert(c != NULL);
  assert(i != NULL);
  assert(d != NULL);
  assert(s != NULL);

  assert(((uintptr_t)c % alignof(char)) == 0);
  assert(((uintptr_t)i % alignof(int)) == 0);
  assert(((uintptr_t)d % alignof(double)) == 0);
  assert(((uintptr_t)s % alignof(struct TestStruct)) == 0);

  // Writes
  *c = 'A';
  *i = 42;
  *d = 3.25;
  s->a = 'Z';
  s->b = 9.5;
  s->c = 7;

  assert(*c == 'A');
  assert(*i == 42);
  assert(*d == 3.25);
  assert(s->a == 'Z');
  assert(s->b == 9.5);
  assert(s->c == 7);

  arena_free(&arena);
  test_passed("test_allocations");
}

void test_growth() {
  struct Arena arena;
  arena_init(&arena, 32);

  void* first = arena_alloc(&arena, 24);
  void* second = arena_alloc(&arena, 24);

  assert(first != NULL);
  assert(second != NULL);
  assert(arena.first != NULL);
  assert(arena.current != NULL);
  assert(arena.first != arena.current);
  assert(arena.first->next == arena.current);

  arena_free(&arena);
  assert(arena.first == NULL);
  assert(arena.current == NULL);

  test_passed("test_growth");
}

void test_freeing() {
  struct Arena arena;
  arena_init(&arena, 32);

  // Resets state
  for (size_t i = 0; i < 8; ++i) {
    void* ptr = arena_alloc(&arena, 24);
    assert(ptr != NULL);
  }

  struct ArenaBlock* first = arena.first;
  assert(first != NULL);
  assert(first->next != NULL);

  arena_free(&arena);

  assert(arena.first == NULL);
  assert(arena.current == NULL);

  // Allows reuse
  void* ptr = arena_alloc(&arena, 24);
  assert(ptr != NULL);
  arena_free(&arena);

  void* second = arena_alloc(&arena, 24);
  assert(second != NULL);
  assert(arena.first != NULL);
  assert(arena.current == arena.first);

  arena_free(&arena);
  test_passed("test_freeing");
}

void test_marks() {
  struct Arena arena;

  // Resets within a block
  arena_init(&arena, 64);

  int* a = arena_alloc(&arena, sizeof(int));
  assert(a != NULL);
  *a = 10;

  struct ArenaMark mark = arena_mark(&arena);

  int* b = arena_alloc(&arena, sizeof(int));
  assert(b != NULL);
  *b = 20;

  arena_reset(&arena, mark);

  int* c = arena_alloc(&arena, sizeof(int));
  assert(c != NULL);
  assert(c == b);
  *c = 30;
  assert(*a == 10);
  assert(*c == 30);

  arena_free(&arena);

  // Resets across blocks
  arena_init(&arena, 32);

  void* first = arena_alloc(&arena, 24);
  assert(first != NULL);

  struct ArenaMark growth_mark = arena_mark(&arena);
  struct ArenaBlock* marked_block = arena.current;

  void* second = arena_alloc(&arena, 24);
  assert(second != NULL);
  assert(arena.current != marked_block);

  arena_reset(&arena, growth_mark);

  assert(arena.current == marked_block);
  assert(arena.current->next == NULL);

  void* third = arena_alloc(&arena, 24);
  assert(third != NULL);
  assert(arena.current != marked_block);

  arena_free(&arena);

  // Resets empty arena
  arena_init(&arena, 32);

  struct ArenaMark empty_mark = arena_mark(&arena);
  void* ptr = arena_alloc(&arena, 24);
  assert(ptr != NULL);

  arena_reset(&arena, empty_mark);

  assert(arena.first == NULL);
  assert(arena.current == NULL);

  ptr = arena_alloc(&arena, 24);
  assert(ptr != NULL);
  assert(arena.first != NULL);
  assert(arena.current == arena.first);

  arena_free(&arena);
  test_passed("test_marks");
}

void test_large_allocations() {
  struct Arena arena;
  arena_init(&arena, 32);

  char* first = arena_alloc(&arena, 64);
  assert(first != NULL);
  assert(arena.first != NULL);
  assert(arena.current == arena.first);
  assert(arena.first->next == NULL);
  assert(arena.current->capacity >= 64);

  for (size_t i = 0; i < 64; ++i) {
    first[i] = (char)i;
  }

  for (size_t i = 0; i < 64; ++i) {
    assert(first[i] == (char)i);
  }

  char* second = arena_alloc(&arena, 80);
  assert(second != NULL);
  assert(arena.first != arena.current);
  assert(arena.current->capacity >= 80);

  for (size_t i = 0; i < 80; ++i) {
    second[i] = (char)(i + 1);
  }

  for (size_t i = 0; i < 80; ++i) {
    assert(second[i] == (char)(i + 1));
  }

  arena_free(&arena);
  test_passed("test_large_allocations");
}

void test_strndup() {
  struct Arena arena;

  // Copies empty strings
  arena_init(&arena, 32);

  struct ArenaMark empty_mark = arena_mark(&arena);
  char* empty = arena_strndup(&arena, "banana", 0);
  assert(empty != NULL);
  assert(strcmp(empty, "") == 0);
  assert(empty[0] == '\0');
  assert(arena.current->used - empty_mark.used == 1);

  arena_free(&arena);

  // Copies a prefix
  arena_init(&arena, 32);

  struct ArenaMark prefix_mark = arena_mark(&arena);
  char* prefix = arena_strndup(&arena, "banana", 3);
  assert(prefix != NULL);
  assert(strcmp(prefix, "ban") == 0);
  assert(prefix[3] == '\0');
  assert(arena.current->used - prefix_mark.used == 4);

  arena_free(&arena);

  // Copies shorter strings when n is larger
  arena_init(&arena, 32);

  struct ArenaMark longer_mark = arena_mark(&arena);
  char* longer = arena_strndup(&arena, "banana", 20);
  assert(longer != NULL);
  assert(strcmp(longer, "banana") == 0);
  assert(longer[6] == '\0');
  assert(arena.current->used - longer_mark.used == 7);

  arena_free(&arena);

  // Stops at the first null byte
  arena_init(&arena, 32);

  struct ArenaMark short_mark = arena_mark(&arena);
  char short_src[] = {'h', 'i', '\0', 'x', 'y'};
  char* short_copy = arena_strndup(&arena, short_src, sizeof(short_src));
  assert(short_copy != NULL);
  assert(strcmp(short_copy, "hi") == 0);
  assert(short_copy[2] == '\0');
  assert(arena.current->used - short_mark.used == 3);

  arena_free(&arena);

  // Reuses storage after reset
  arena_init(&arena, 32);

  struct ArenaMark reset_mark = arena_mark(&arena);
  char* before_reset = arena_strndup(&arena, "banana", 6);
  assert(before_reset != NULL);
  assert(strcmp(before_reset, "banana") == 0);

  arena_reset(&arena, reset_mark);

  char* after_reset = arena_strndup(&arena, "apple", 5);
  assert(after_reset != NULL);
  assert(after_reset == before_reset);
  assert(strcmp(after_reset, "apple") == 0);

  arena_free(&arena);

  // Frees grown tail blocks after reset
  arena_init(&arena, 8);

  char* base = arena_strndup(&arena, "a", 1);
  assert(base != NULL);
  struct ArenaMark grown_mark = arena_mark(&arena);

  char big_src[40];
  for (size_t i = 0; i < sizeof(big_src) - 1; ++i) {
    big_src[i] = 'a' + (char)(i % 26);
  }
  big_src[sizeof(big_src) - 1] = '\0';

  char* grown = arena_strndup(&arena, big_src, sizeof(big_src) - 1);
  assert(grown != NULL);
  assert(arena.first != arena.current);

  arena_reset(&arena, grown_mark);

  assert(arena.current == grown_mark.block);
  assert(arena.current->next == NULL);

  char* grown_again = arena_strndup(&arena, big_src, sizeof(big_src) - 1);
  assert(grown_again != NULL);
  assert(strcmp(grown_again, big_src) == 0);
  assert(arena.first != arena.current);

  arena_free(&arena);

  // Handles null inputs
  arena_init(&arena, 32);

  struct ArenaMark null_mark = arena_mark(&arena);
  char* null_empty = arena_strndup(&arena, NULL, 0);
  assert(null_empty != NULL);
  assert(strcmp(null_empty, "") == 0);
  assert(arena.current->used - null_mark.used == 1);

  struct ArenaMark null_fail_mark = arena_mark(&arena);
  char* null_copy = arena_strndup(&arena, NULL, 4);
  assert(null_copy == NULL);
  assert(arena.current == null_fail_mark.block);
  assert(arena.current->used == null_fail_mark.used);

  arena_free(&arena);

  // Grows for large strings
  arena_init(&arena, 8);

  char large_src[40];
  for (size_t i = 0; i < sizeof(large_src) - 1; ++i) {
    large_src[i] = 'a' + (char)(i % 26);
  }
  large_src[sizeof(large_src) - 1] = '\0';

  char* large_copy = arena_strndup(&arena, large_src, sizeof(large_src) - 1);
  assert(large_copy != NULL);
  assert(strcmp(large_copy, large_src) == 0);
  assert(arena.current == arena.first);
  assert(arena.current->capacity >= sizeof(large_src));

  arena_free(&arena);

  // Rejects overflow-sized requests
  arena_init(&arena, 8);

  struct ArenaMark overflow_mark = arena_mark(&arena);
  char* overflow = arena_strndup(&arena, "a", SIZE_MAX);
  assert(overflow == NULL);
  assert(arena.current == overflow_mark.block);
  assert(arena.first == NULL);
  assert(arena.current == NULL);

  arena_free(&arena);
  test_passed("test_strndup");
}

int main() {
  test_initialization();
  test_allocations();
  test_growth();
  test_freeing();
  test_marks();
  test_large_allocations();
  test_strndup();

  return 0;
}
