; Minimal 16-bit Real Mode Guest OS
; This code runs INSIDE the virtual machine.

[BITS 16]
[ORG 0x7C00]

start:
    ; Print "Hello from Guest VM" using BIOS interrupts
    ; (In a real VM, the Hypervisor would trap these IN/OUT instructions and emulate the VGA text buffer)
    
    mov ah, 0x0E ; BIOS teletype function
    mov al, 'H'
    int 0x10
    mov al, 'e'
    int 0x10
    mov al, 'l'
    int 0x10
    mov al, 'l'
    int 0x10
    mov al, 'o'
    int 0x10
    
    ; Trigger a CPUID to force a VM-Exit trap to the hypervisor
    mov eax, 1
    cpuid

    hlt ; Halt CPU

times 510-($-$$) db 0
dw 0xAA55 ; Boot signature
