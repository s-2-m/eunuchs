global kbd_irq_stub
global pit_irq_stub

extern kbdint
extern pit_handler

kbd_irq_stub:
 pusha
 call kbdint
 mov al, 0x20 ; signal EOI and restore ax
 out 0x20, al
 popa
 iret

pit_irq_stub:
 pusha
 cld
 call pit_handler
 mov al, 0x20
 out 0x20, al
 popa
 iret
