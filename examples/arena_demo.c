#define ARENA_IMPLEMENTATION
#include <assert.h>
#include <stdalign.h>
#include <stdint.h>
#include <stdio.h>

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

int main() {
  test_initialization();
  test_allocations();
  test_growth();
  test_freeing();

  return 0;
}
