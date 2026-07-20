#include <stdio.h>
#include <stdlib.h>
#include "vmx.h"

// Simulated Entry Point for the Bare-Metal Hypervisor
int main() {
    printf("====================================================");
    printf("\n  SENTINEL TYPE-1 BARE-METAL HYPERVISOR (C)\n");
    printf("  Intel VT-x Hardware Virtualization Engine\n");
    printf("====================================================\n\n");

    // 1. Hardware Initialization
    if (!vmx_check_support()) {
        printf("[FATAL] Processor does not support Intel VT-x.\n");
        return -1;
    }
    
    vmx_enable();
    vmxon();

    // 2. Setup Virtual Machine Control Structure (VMCS)
    VMCS* guest_vmcs = (VMCS*)malloc(sizeof(VMCS));
    
    printf("\n[Hypervisor] Configuring Guest Virtual Machine (VMCS)...\n");
    vmclear(guest_vmcs);
    vmptrld(guest_vmcs);

    // Simulate writing to VMCS fields (e.g. vmwrite(GUEST_RIP, 0x7C00))
    guest_vmcs->guest_rip = 0x7C00; 
    guest_vmcs->guest_rsp = 0x9000;
    guest_vmcs->host_rip = (uint64_t)&handle_vmexit; // Set the VM-Exit handler
    
    printf("[Hypervisor] VMCS configured. Guest RIP set to 0x%lX\n", guest_vmcs->guest_rip);

    // 3. Launch the Virtual Machine
    vmlaunch();

    // 4. Simulate what happens when the guest executes CPUID
    // The CPU hardware saves guest state, loads host state, and jumps to host_rip
    printf(" Hello (Printed by Guest via INT 0x10)\n");
    printf(" *Guest executes CPUID instruction*\n");
    
    // Hardware triggers VM-Exit
    guest_vmcs->exit_reason = 0x0A; // CPUID exit
    handle_vmexit(guest_vmcs);

    printf("\n[Hypervisor] Shutting down Sentinel.\n");
    free(guest_vmcs);

    return 0;
}
