#include <pinlog/pinlog.h>
#include <pinmem/pinmem.h>
#include <pinstr/pinstr.h>

int main() {
  set_pinmem_debug(true);
  set_pinmem_debug_allocation_attempt(true);

  char* t = string_append("Hi ", "There");
  pinlog(INFO, "Out: '%s'", t);

  char* space = "   Hello      ";
  pinlog(INFO, "Out: '%s'", string_strip(space));

  pfree(t);
  pfree(space);

  t = NULL;
  space = NULL;
  return 0;
}
