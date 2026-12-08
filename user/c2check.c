#include "kernel/types.h"
#include "kernel/riscv.h"
#include "kernel/memlayout.h"
#include "user/user.h"

static void
check(int ok, const char *what)
{
  if(!ok){
    printf("c2check FAIL: %s\n", what);
    exit(1);
  }
}

int
main(void)
{
  volatile char *p = sbrklazy(4 * PGSIZE);
  check(p != SBRK_ERROR && (uint64)p % PGSIZE == 0, "reserve aligned pages");
  check(p[17] == 0, "load fault and zero fill");
  p[17] = 73;
  check(p[17] == 73, "write after the first load");
  printf("c2check PASS: load fault, zero fill, and later write\n");

  int fd[2];
  check(pipe(fd) == 0, "create pipe");
  check(write(fd[1], (const char *)p + PGSIZE, 1) == 1, "lazy copyin");
  check(read(fd[0], (char *)p + 2 * PGSIZE, 1) == 1, "lazy copyout");
  check(p[2 * PGSIZE] == 0, "pipe transfers the zero byte");
  printf("c2check PASS: copyin and copyout on untouched pages\n");

  int pid = fork();
  check(pid >= 0, "fork with a page still untouched");
  if(pid == 0){
    if(p[3 * PGSIZE] != 0)
      exit(2);
    volatile char *q = sbrklazy(PGSIZE);
    if(q == SBRK_ERROR)
      exit(3);
    if(write(fd[1], "R", 1) != 1)
      exit(4);
    q[PGSIZE] = 99;
    exit(5);
  }
  close(fd[1]);
  char marker;
  int status;
  check(read(fd[0], &marker, 1) == 1 && marker == 'R', "child reached the boundary check");
  close(fd[0]);
  check(wait(&status) == pid && status == -1, "kernel rejected the exact upper boundary");
  printf("c2check PASS: sparse fork and beyond-break child exit status -1\n");

  pid = fork();
  check(pid >= 0, "fork for the read-only mapping check");
  if(pid == 0){
    *(volatile char *)USYSCALL = 0;
    exit(6);
  }
  check(wait(&status) == pid && status == -1, "kernel rejected write to USYSCALL");
  printf("c2check PASS: read-only USYSCALL child exit status -1\n");

  check(sbrklazy(-4 * PGSIZE) == (char *)p + 4 * PGSIZE, "shrink sparse heap");
  check(sbrklazy(4 * PGSIZE) == (char *)p && p[17] == 0, "reallocate a cleared page");
  printf("c2check PASS: shrink and regrow a sparse heap\n");
  printf("=== c2check finished ===\n");
  exit(0);
}
