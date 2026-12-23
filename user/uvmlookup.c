#include "kernel/types.h"
#include "user/user.h"

// Accept optional 0x, reject incomplete, overflowing or trailing input.
static int
hexaddr(char *s, uint64 *value)
{
  if(s[0]=='0' && (s[1]=='x' || s[1]=='X'))
    s += 2;
  if(!*s)
    return -1;
  *value = 0;
  for(; *s; s++){
    int d;
    if(*s >= '0' && *s <= '9') d = *s - '0';
    else if(*s >= 'a' && *s <= 'f') d = *s - 'a' + 10;
    else if(*s >= 'A' && *s <= 'F') d = *s - 'A' + 10;
    else return -1;
    if(*value >> 60)
      return -1;
    *value = (*value << 4) | d;
  }
  return 0;
}

int
main(int argc, char **argv)
{
  uint64 va;
  if(argc != 2 || hexaddr(argv[1], &va) < 0){
    fprintf(2, "usage: uvmlookup <virtual_address>\n");
    exit(1);
  }
  printf("=== OUC uvmlookup ===\nquery VA: %p\n", (void *)va);
  exit(vmlookup(va) < 0);
}
