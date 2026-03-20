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

int main() {
  test_initialization();
  test_allocations();
  test_growth();
  test_freeing();
  test_marks();
  test_large_allocations();

  return 0;
}
