#include <pinlog/pinlog.h>
#include <pinmem/pinmem.h>
#include <pinstr/pinstr.h>

int main() {
  set_pinmem_debug(true);
  set_pinmem_debug_allocation_attempt(true);
  char* t = string_append("Hi ", "There");
  pinlog(INFO, "Out: '%s'", t);

  pfree(t);
  return 0;
}
