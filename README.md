# Sentinel-Hypervisor-VMM 🛡️🖥️

![Architecture](https://img.shields.io/badge/Architecture-Type--1%20Hypervisor-blue)
![Language](https://img.shields.io/badge/Core-C%20/%20Assembly-orange)
![License](https://img.shields.io/badge/License-MIT-green)

A **Type-1 Bare-Metal Hypervisor** (Virtual Machine Monitor) leveraging Intel VT-x hardware virtualization.

Sentinel is a systems programming masterpiece that operates at **Ring -1**, below the host operating system. It configures the CPU's Virtual Machine Control Structure (VMCS) and uses hardware-level instructions (`VMXON`, `VMLAUNCH`, `VMRESUME`) to run multiple isolated Guest Operating Systems natively on the CPU.

## 🚀 System Architecture

```mermaid
graph TD
    subgraph Ring 3 - User Space
        App1[Guest App 1]
        App2[Guest App 2]
    end
    
    subgraph Ring 0 - Guest OS Kernel
        Guest1[Guest Linux VM]
        Guest2[Guest Windows VM]
    end
    
    subgraph Ring -1 - VMX Root Mode
        Sentinel[Sentinel Hypervisor VMM]
        VMCS[Intel VMCS State Memory]
        Handler[VM-Exit Trap Handler]
    end
    
    subgraph Hardware
        CPU[Intel CPU VT-x]
    end
    
    App1 --> Guest1
    App2 --> Guest2
    
    Guest1 -->|VMLAUNCH| CPU
    Guest2 -->|VMLAUNCH| CPU
    
    CPU -->|VM-Exit CPUID, I/O, HLT| Handler
    Handler --> Sentinel
    Sentinel --> VMCS
    VMCS -->|VMRESUME| CPU
```

### Core Components
1. **VMX Operations (`src/vmx.c`):** Handles the raw Intel VT-x assembly instructions. Checks for hardware support and enables VMX mode in the CR4 control register.
2. **VMCS Configuration:** Sets up the highly complex memory region that dictates how the Guest VM behaves. Defines what CPU state is loaded upon entry (`guest_rip`), and where the CPU jumps to when it traps a privileged instruction (`host_rip`).
3. **VM-Exit Handler:** The heart of the Hypervisor. When the Guest VM attempts an unauthorized action (like reading raw hardware ports, executing CPUID, or modifying control registers), the hardware automatically pauses the Guest and traps execution back to this handler for emulation.

## 🛠️ Build & Run

```bash
make
./sentinel
```

## 👨‍💻 Author
**Abdulkadir Turan** - Hypervisor & Systems Engineer

## 📜 License
MIT License.
