#include "../include/pinstr/pinstr.h"

#include <pinlog/pinlog.h>
#include <pinmem/pinmem.h>

char* string_append(const char* src, const char* str) {
  int s1, s2;
  s1 = strlen(src);
  s2 = strlen(str);
  // Allocating a new string to avoid the case where src might not be malloc-ated
  char* t = (char*)pmalloc(s1 + s2 + 1);

  strncpy(t, src, s1);
  strncpy(&t[s1], str, s2);
  t[s1 + s2] = '\0';

  return t;
}
