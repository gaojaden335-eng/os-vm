#include "kernel/types.h"
#include "kernel/riscv.h"
#include "kernel/memlayout.h"
#include "user/user.h"

int
main(void)
{
  int pid = fork();
  if(pid < 0)
    exit(1);
  if(pid == 0){
    // Confirm that this is the child's page before attempting a store.
    if(ugetpid() != getpid())
      exit(2);
    *(volatile int *)USYSCALL = 0;
    exit(3);
  }
  int st;
  if(wait(&st) != pid || st != -1 || ugetpid() != getpid()){
    printf("rocheck FAIL\n");
    exit(1);
  }
  printf("rocheck PASS: child status -1, parent PID intact\n");
  exit(0);
}
