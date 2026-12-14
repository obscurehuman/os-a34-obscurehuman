#include "kernel/types.h"
#include "user/user.h"
#include "user/uthread.h"
static struct mutex lock;
static int count;
static void worker(void *arg) {
  for(int i = 0; i < 10; i++) {
    mutex_lock(&lock);
    int n = count;
    thread_yield();
    count = n+1;
    mutex_unlock(&lock);
    thread_yield();
  }
}
int main(void) {
  thread_init();
  int a = thread_create(worker, 0), b = thread_create(worker, 0);
  printf("Thread A: %d, Thread B: %d\n", a, b);
    int ja = thread_join(a);
    printf("Join A: %d\n", ja);
    int jb = thread_join(b);
    printf("Join B: %d\n", jb);
    printf("Count: %d\n", count);
    if(a != 1 || b != 2 || ja || jb || count != 20) {
        printf("threadtest failed\n");
        exit(1);
    }
  printf("threadtest passed\n");
  exit(0);
}
