# User-space thread scheduler

A lightweight user-space thread scheduler and state manager built in C to explore fast context switching, custom scheduling policies, and low-overhead concurrency without kernel intervention.

Features:
- State and context management using a Thread Control Block (TCB)
- Ready queue, scheduling algorithms (preemptive & non-preemptive)
- Safe, lightweight context switch by saving and restoring CPU register values
- Low stack size (few KBs) and fast creation and cleanup

## Project status

Research + experimental phase

This initial prototype captures live x86-64 CPU registers (RSP, RBP, callee-saved registers, and the return address) from C using an assembly program linked during compilation. It validates C-to-assembly ABI interoperability and implements the state-saving half of a user-space Thread Control Block (TCB) context switch.

Memory layout of struct regs: On x86-64 Linux, each uint64_t is 8 bytes (64 bits), and natural alignment puts each field at an exact multiple of 8 bytes from the start of r (&r).

Call & argument passing:
- extern void get_regs(struct regs *out); tells the C compiler that get_regs is defined externally (in get_regs.s) and follows the C calling convention.
- Passing &r: Under the System V AMD64 ABI (standard on Linux), the first integer or pointer argument is passed in the %rdi register. When main executes get_regs(&r), the CPU loads the memory address of r into %rdi.
- The call instruction: When main calls get_regs, the CPU pushes the address of the next instruction in main (the return address) onto the stack and decrements %rsp by 8 bytes, then jumps to get_regs:.

Execution inside get_regs.s:
- movq %rsp, 0(%rdi) through movq %r15, 48(%rdi): Copies 64-bit (q = quadword) register values into memory at (%rdi + offset)
- movq (%rsp), %rax and movq %rax, 56(%rdi): Dereferences %rsp to read the return address saved on the stack and stores it in r.ret_addr
- ret: Pops the return address off the stack back into %rip (the instruction pointer), returning control to main right after get_regs(&r)
