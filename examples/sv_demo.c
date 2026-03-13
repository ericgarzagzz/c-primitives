#define SV_IMPLEMENTATION
#include "../sv.c"
#include <stdio.h>

int main() {
  SV msg = SV("This is a message");
  printf(SV_FORMAT "\n", SV_ARG(msg));

  char arr[] = {'H', 'i'};
  SV msg2 = sv_from_str(arr, sizeof(arr));
  printf(SV_FORMAT "\n", SV_ARG(msg2));

  return 0;
}
