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
 mov al, BLKS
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

 ; detect ram banks
 mov ax, 0x07e0
 mov es, ax
 xor ebx, ebx
 mov edx, 0x534d4150
 mov di, 0x0004
l1:
 mov eax, 0xe820
 mov ecx, 0x18
 int 0x15
 inc [es:0000]
 jc short failed
 mov edx, 0x534d4150
 cmp eax, edx
 jne short failed
 test ebx, ebx
 je short failed
 ;loop
 add di, 0x18
 jmp short l1
failed:

 ; fast A20 right before p-mode
 in al, 0x92
 or al, 0x02
 out 0x92, al

 ; gdt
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

; fill + signature
 times 510 - ($-$$) db 0
 dw 0xaa55
; END OF SECTOR 1
