#ifndef ARENA_H
#define ARENA_H

#include <assert.h>
#include <stdalign.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>

struct ArenaBlock {
  uint8_t* data;
  size_t capacity;
  size_t used;
  struct ArenaBlock* next;
};

struct Arena {
  struct ArenaBlock* first;
  struct ArenaBlock* current;
  size_t default_block_size;
};

void arena_init(struct Arena* arena, size_t default_block_size);
void* arena_alloc(struct Arena* arena, size_t size);
void arena_free(struct Arena* arena);

static struct ArenaBlock* arena_block_create(size_t capacity);
static size_t align_up(size_t n, size_t align);

#endif  // ARENA_H

#ifdef ARENA_IMPLEMENTATION

void arena_init(struct Arena* arena, size_t default_block_size) {
  arena->first = NULL;
  arena->current = NULL;
  arena->default_block_size = default_block_size;
}

void* arena_alloc(struct Arena* arena, size_t size) {
  assert(arena != NULL);
  assert(size > 0 && size <= SIZE_MAX);

  if (arena->first == NULL) {
    arena->first = arena_block_create(arena->default_block_size);
    if (arena->first == NULL) {
      return NULL;
    }
    arena->current = arena->first;
  }

  struct ArenaBlock* block = arena->current;
  assert(block != NULL);

  size_t align = alignof(max_align_t);
  size_t start = align_up(block->used, align);

  if ((start + size) > block->capacity) {
    assert(block->next == NULL);
    size_t new_capacity = arena->default_block_size;
    // NOTE: Block starts with used = 0, but check alignment anyways in case
    // that changes over time
    if (new_capacity < (size + align - 1)) {
      new_capacity = size + align - 1;
    }
    struct ArenaBlock* new_block = arena_block_create(new_capacity);
    if (new_block == NULL) return NULL;

    block->next = new_block;
    arena->current = new_block;
    block = new_block;
    start = align_up(block->used, align);
  }

  void* ptr = block->data + start;
  block->used = start + size;

  return ptr;
}

void arena_free(struct Arena* arena) {
  assert(arena != NULL);

  struct ArenaBlock* block = arena->first;
  while (block != NULL) {
    struct ArenaBlock* next = block->next;  // Save before prev is freed
    free(block);
    block = next;
  }

  arena->first = NULL;
  arena->current = NULL;
}

static struct ArenaBlock* arena_block_create(size_t capacity) {
  size_t align = alignof(max_align_t);
  size_t header_size = align_up(sizeof(struct ArenaBlock), align);
  struct ArenaBlock* block = malloc(header_size + capacity);
  if (block == NULL) return NULL;

  block->data = (uint8_t*)block + header_size;

  block->capacity = capacity;
  block->used = 0;
  block->next = NULL;
  return block;
}

static size_t align_up(size_t n, size_t align) {
  return (n + align - 1) & ~(align - 1);
}

#endif
