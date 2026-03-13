#ifndef SV_H
#define SV_H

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

SV sv_from_cstr(const char *cstr);
SV sv_from_str(const char *str, size_t str_size);
bool sv_equals(SV a, SV b);
bool sv_starts_with(SV sv, SV prefix);
bool sv_ends_with(SV sv, SV suffix);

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

#endif
