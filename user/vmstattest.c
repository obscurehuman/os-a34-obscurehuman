#include "kernel/types.h"
#include "kernel/vmstat.h"
#include "user/user.h"
int main(void) {
  struct vmstat s;
  if(vmstat(&s) || s.resident+s.lazy != (s.sz+4095)/4096) exit(1);
  printf("vmstattest passed\n");
  exit(0);
}
