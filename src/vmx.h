#ifndef VMX_H
#define VMX_H

#include <stdint.h>
#include <stdbool.h>

// Simulated CPU and VMX Registers for the sake of the C simulation
extern uint64_t cr0, cr3, cr4, rflags, rsp, rip;

// Virtual Machine Control Structure (VMCS)
typedef struct {
    uint32_t revision_id;
    uint32_t abort_indicator;
    // Hundreds of specific control fields...
    uint64_t guest_rip;
    uint64_t guest_rsp;
    uint64_t host_rip;
    uint64_t host_rsp;
    uint32_t exit_reason;
    uint64_t exit_qualification;
} VMCS;

bool vmx_check_support();
void vmx_enable();
void vmxon();
void vmclear(VMCS* vmcs);
void vmptrld(VMCS* vmcs);
void vmlaunch();
void handle_vmexit(VMCS* vmcs);

#endif // VMX_H
