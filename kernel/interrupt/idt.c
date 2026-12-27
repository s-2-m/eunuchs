#ifndef _STDINT_H
#include <stdint.h>
#endif

#define IDT_MAX 64

typedef struct {
  uint16_t  lower;
  uint16_t  seg;
  uint8_t   rsvd;
  uint8_t   attr;
  uint16_t  upper;
} __attribute__((packed)) idt_entry_t;

typedef struct {
  uint16_t  size;
  uint32_t  base;
} __attribute__((packed)) idtr_t;

extern void *isr_stub_table[];

// _idt, set table, idtr struct
__attribute__((aligned(0x10))) static idt_entry_t _idt[IDT_MAX];
static bool vectors[IDT_MAX];
static idtr_t _idtr;

void idt_set_descriptor(uint8_t vector, void *isr, uint8_t flags)
{
  idt_entry_t *descriptor = &_idt[vector];
  descriptor->lower = (uint32_t) isr & 0xffff;
  descriptor->seg = 0x08;
  descriptor->attr = flags;
  descriptor->upper = (uint32_t) isr >> 16;
  descriptor->rsvd = 0;
}

void idtinit()
{
  _idtr.base = (uintptr_t)&_idt[0];
  _idtr.size = (uint16_t)sizeof(idt_entry_t) * IDT_MAX - 1;

  for (uint8_t vector = 0; vector < IDT_MAX; vector++) {
    idt_set_descriptor(vector, isr_stub_table[vector], 0x8e);
    vectors[vector] = true;
  }

  __asm__ volatile ("lidt %0" : : "m"(_idtr)); // load the new IDT
}

