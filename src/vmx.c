#include "vmx.h"
#include <stdio.h>
#include <stdlib.h>

// Global simulated CPU state
uint64_t cr0 = 0, cr3 = 0, cr4 = 0, rflags = 0, rsp = 0, rip = 0;

bool vmx_check_support() {
    // In reality: execute CPUID instruction and check ECX bit 5
    printf("[CPU] CPUID executed. Intel VT-x (VMX) is supported by processor.\n");
    return true;
}

void vmx_enable() {
    // In reality: Set CR4.VMXE (bit 13) to 1
    cr4 |= (1 << 13);
    printf("[CPU] CR4.VMXE enabled. Hardware virtualization active.\n");
}

void vmxon() {
    // In reality: Allocate VMXON region and execute VMXON instruction
    printf("[VMX] VMXON executed. Entering VMX Root Operation (Ring -1).\n");
}

void vmclear(VMCS* vmcs) {
    printf("[VMX] VMCLEAR executed. Initializing VMCS state.\n");
}

void vmptrld(VMCS* vmcs) {
    printf("[VMX] VMPTRLD executed. Loaded VMCS pointer.\n");
}

void vmlaunch() {
    printf("\n[VMX] VMLAUNCH executed. Entering Guest VM (VMX Non-Root Operation)...\n");
    printf("==================== GUEST VM OUTPUT ====================\n");
}

// The Hypervisor Intercept Handler
void handle_vmexit(VMCS* vmcs) {
    printf("=========================================================\n");
    printf("\n[Hypervisor] VM-Exit Trap Triggered!\n");
    printf("[Hypervisor] Exit Reason: 0x%X (e.g. CPUID, IN/OUT, HLT)\n", vmcs->exit_reason);
    
    // Simulate handling an I/O port read/write (e.g., printing to screen)
    if (vmcs->exit_reason == 0x0A) { // CPUID intercept example
        printf("[Hypervisor] Emulating CPUID for guest OS...\n");
        // Emulate instruction and advance guest RIP
        vmcs->guest_rip += 2;
        printf("[Hypervisor] Resuming Guest Execution (VMRESUME)...\n");
    } else {
        printf("[Hypervisor] Unhandled VM-Exit. Terminating Guest.\n");
    }
}
