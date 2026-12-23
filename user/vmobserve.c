#include "kernel/types.h"
#include "user/user.h"

int global_var = 123;

int
main(void)
{
  int local_var = 456;

  printf("\n===OUC===c1: address analysis ===\n");
  // Each 4 KiB table holds 512 entries, hence 9 bits per index.
  uint64 va = (uint64)&local_var;
  printf("stack address : 0x%lx\n", va);
  for(int i = 2; i >= 0; i--)
    printf("VPN[%d]       : %lu\n", i, (va >> (12 + 9*i)) & 511);
  printf("offset       : 0x%lx\n", va & 4095);

  printf("\n===OUC===c1: address analysis Done ===\n");

  // calling vmprint() to print the current process's page table
  printf("\n===OUC===c1: vmprint() ===\n");
  if(vmprint() < 0){
    printf("vmprint failed\n");
    exit(1);
  }
  printf("\n===OUC===c1: vmprint() Done ===\n");



  exit(0);
}
