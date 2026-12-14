#include "kernel/types.h"
#include "user/user.h"
#include "user/uthread.h"
struct context { uint64 ra, sp, s[12]; };
extern void thread_switch(struct context *, struct context *);
enum { FREE, RUNNABLE, RUNNING, ZOMBIE };
static struct thread {
  struct context ctx;
  int state;
  void (*fn)(void *);
  void *arg;
  char stack[8192] __attribute__((aligned(16)));
} threads[8];
static int current;
static void start(void) {
  threads[current].fn(threads[current].arg);
  thread_exit();
}
void thread_init(void) {
  memset(threads, 0, sizeof(threads));
    for(int i = 0; i < 8; i++) {
        threads[i].state = FREE;
        threads[i].fn = 0;
        threads[i].arg = 0;
    }
  current = 0;
  threads[0].state = RUNNING;
}
int thread_create(void (*fn)(void *), void *arg) {
  for(int i = 1; i < 8; i++) {
    if(threads[i].state != FREE) continue;
    memset(&threads[i].ctx, 0, sizeof(struct context));
    threads[i].fn = fn;
    threads[i].arg = arg;
    threads[i].ctx.ra = (uint64)start;
    threads[i].ctx.sp = (uint64)(threads[i].stack + 8192);
    threads[i].state = RUNNABLE;
    return i;
  }
  return -1;
}
static int next(void) {
  for(int k = 1; k < 8; k++) {
    int i = (current+k)%8;
    if(threads[i].state == RUNNABLE) return i;
  }
  return -1;
}
static void schedule(int n) {
  int old = current;
  current = n;
  threads[n].state = RUNNING;
  thread_switch(&threads[old].ctx, &threads[n].ctx);
}
void thread_yield(void) {
  int n = next();
  if(n < 0) return;
  threads[current].state = RUNNABLE;
  schedule(n);
}
void thread_exit(void) {
  threads[current].state = ZOMBIE;
  int n = next();
  if(n >= 0) schedule(n);
  exit(0);
}
int thread_join(int tid) {
  if(tid < 0 || tid >= 8 || tid == current || threads[tid].state == FREE) return -1;
  while(threads[tid].state != ZOMBIE) {
    if(threads[tid].state == FREE) return -1;
    thread_yield();
  }
  threads[tid].state = FREE;
  return 0;
}
int thread_self(void) { return current; }
void mutex_lock(struct mutex *m) {
  while(__sync_lock_test_and_set(&m->locked, 1)) thread_yield();
}
void mutex_unlock(struct mutex *m) { __sync_lock_release(&m->locked); }
