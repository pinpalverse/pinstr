#include "../include/pinstr/pinstr.h"

#include <pinlog/pinlog.h>
#include <pinmem/pinmem.h>
#include <string.h>

/*
 * For now this is not independent of the GCC string.h
 * As strlen as strncpy are still used
 * Later, if there is a need for such feature, I will implement it
 */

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
char* string_strip(char* str) { return string_rstrip(string_lstrip(str)); }

char* string_lstrip(char* str) {
  int to_strip = 0;
  for (int i = 0; i <= strlen(str); i++) {
    if (str[i] == ' ')
      to_strip++;
    else
      break;
  }
  return &str[to_strip];
}

char* string_rstrip(char* str) {
  int to_strip = 0;
  int i = strlen(str);
  do {
    if (str[i--] == ' ') to_strip++;
  } while (i > 0);
  char* tmp = (char*)pmalloc(strlen(str) - to_strip + 1);
  strncpy(tmp, str, strlen(str) - to_strip);
  tmp[strlen(str) - to_strip] = '\0';
  return tmp;
}
