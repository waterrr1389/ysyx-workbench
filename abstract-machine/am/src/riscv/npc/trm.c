#include <am.h>
#include <klib-macros.h>
#include <riscv/riscv.h>
#define trap(code) asm volatile("mv a0, %0; ebreak" : :"r"(code))

extern char _heap_start;
int main(const char *args);

extern char _pmem_start;
// Must match the SRAM window NPC decodes (SRAM_SIZE in npc/vsrc/Xbar.sv) and
// PMEM_SIZE in npc/include/sim/pmem.h; the heap ends at the top of it.
#define PMEM_SIZE (32 * 1024 * 1024)
#define PMEM_END  ((uintptr_t)&_pmem_start + PMEM_SIZE)

#define SERIAL_PORT 0x10000000

Area heap = RANGE(&_heap_start, PMEM_END);
static const char mainargs[MAINARGS_MAX_LEN] = MAINARGS_PLACEHOLDER; // defined in CFLAGS

void putch(char ch) {
  outb(SERIAL_PORT, ch);
}

void halt(int code) {
  trap(code);

  // should not reach here
  while (1);
}

void _trm_init() {
  int ret = main(mainargs);
  halt(ret);
}
