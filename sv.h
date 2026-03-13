#ifndef SV_H
#define SV_H

#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <string.h>

#define SV(sv) sv_from_cstr((sv))
#define SV_FORMAT "%.*s"
#define SV_ARG(sv) (int)(sv).count, (sv).data

typedef struct {
  const char *data;
  size_t count;
} SV;

/* initializers */
SV sv_from_cstr(const char *cstr);
SV sv_from_str(const char *str, size_t str_size);

/* comparison */
bool sv_equals(SV a, SV b);
bool sv_starts_with(SV sv, SV prefix);
bool sv_ends_with(SV sv, SV suffix);

/* slicing */
SV sv_slice(SV s, size_t pos, size_t len);

/* chopping */
bool sv_chop_prefix(SV *s, SV prefix);
bool sv_chop_suffix(SV *s, SV suffix);

/* searching */
size_t sv_find_substring(SV haystack, SV needle, size_t start);
size_t sv_find(SV haystack, SV needle);

#endif // SV_H

#ifdef SV_IMPLEMENTATION

SV sv_from_cstr(const char *cstr) {
  SV sv = {
      .data = cstr,
      .count = strlen(cstr),
  };
  return sv;
}

SV sv_from_str(const char *str, size_t str_size) {
  SV sv = {
      .data = str,
      .count = str_size,
  };
  return sv;
}

bool sv_equals(SV a, SV b) {
  return a.count == b.count && memcmp(a.data, b.data, a.count) == 0;
}

bool sv_starts_with(SV sv, SV prefix) {
  return sv.count >= prefix.count &&
         memcmp(sv.data, prefix.data, prefix.count) == 0;
}

bool sv_ends_with(SV sv, SV suffix) {
  if (sv.count < suffix.count)
    return false;

  const char *offset = sv.data + sv.count - suffix.count;
  return memcmp(offset, suffix.data, suffix.count) == 0;
}

SV sv_slice(SV s, size_t pos, size_t len) {
  assert(pos < s.count);
  assert(len < s.count);
  assert(pos + len <= s.count);

  SV sv = {
      .data = s.data + pos,
      .count = len,
  };
  return sv;
}

bool sv_chop_prefix(SV *s, SV prefix) {
  if (!sv_starts_with(*s, prefix))
    return false;

  s->data += prefix.count;
  s->count -= prefix.count;

  return true;
}

bool sv_chop_suffix(SV *s, SV suffix) {
  if (!sv_ends_with(*s, suffix))
    return false;

  s->count -= suffix.count;

  return true;
}

size_t sv_find_substring(SV haystack, SV needle, size_t start) {
  if (start > haystack.count)
    return (size_t)-1;

  if (needle.count > haystack.count - start)
    return (size_t)-1;

  const size_t last = haystack.count - needle.count;

  for (size_t i = start; i <= last; i++) {
    if (memcmp(haystack.data + i, needle.data, needle.count) == 0)
      return i;
  }

  return (size_t)-1;
}

size_t sv_find(SV haystack, SV needle) {
  return sv_find_substring(haystack, needle, 0);
}

#endif
