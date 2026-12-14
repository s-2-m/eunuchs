[org 0x7c00]
 mov [DRIVE_NUMBER], dl 

 call loadSectors
 jmp protected_mode_setup

loadSectors:
; load sector into address 0x10000 [es:bx]
 mov ax, 0x1000
 mov es, ax
 mov bx, 0x0000 
 mov ah, 0x02
; Cylinder (0), head (0), Sector (2)
 mov cl, 2
 mov dh, 0
 mov ch, 0
 ; Read x Sectors
 mov al, 4
 mov dl, [DRIVE_NUMBER]
 int 0x13
 ret

_clear_screen:
 mov ah, 0x00
 mov al, 0x03
 int 0x10
 ret

%include "gdt.inc"

protected_mode_setup:
 call _clear_screen
 ; fast A20 right before
 ;inb al, [0x92]
 ;or al, 0x02
 ;outb [0x92], al
 cli
 lgdt [gdtr]
 mov eax, cr0
 or eax, 0x1            
 mov cr0, eax
 ; done: long jump now
 jmp code_seg:_protected_mode

[bits 32]
_protected_mode:
 mov ax, data_seg
 mov ds, ax
 mov ss, ax
 mov es, ax
 mov fs, ax
 mov gs, ax
_entry:
 ; set stack ptr and jump to kernel
 mov ebp, 0x90000
 mov esp, ebp
 jmp 0x10000


DRIVE_NUMBER:
 db 0

 times 510 - ($-$$) db 0
 dw 0xaa55
; END OF SECTOR 1
