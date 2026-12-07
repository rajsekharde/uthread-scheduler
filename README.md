# User-space thread scheduler

A lightweight user-space thread scheduler and state manager built in C to explore fast context switching, custom scheduling policies, and low-overhead concurrency without kernel intervention. Similar to goroutines used in Go, in a smaller scale.

Features:
- State and context management using a Thread Control Block (TCB)
- Ready queue, scheduling algorithms (preemptive & non-preemptive)
- Safe, lightweight context switch by saving and restoring CPU register values
- Low stack size (few KBs) and fast creation and cleanup

## Planned timeline

- Replace get_regs with a two-way context switch: write a context switching function that saves register values of current function and loads register values of new function. Test between main and a helper function.
- Allocate stack space and create thread frames: Allocate a dedicated stack space per thread sized as a multiple of 4096 bytes.
- Build a ready queue and round-robin scheduler: Circular queue / doubly linked list of TCBs, and a function to move a thread to back of the queue and context switch to the next thread in the queue.
- Add thread creation, joining and basic blocking. Implement thread_create(), thread_join(tid, &retval) (blocking the caller in BLOCKED state until the target thread finishes)
- Add preemption using signals or timer ticks.
- Add additional scheduling policies and thread diagnostics.

## Project status

Research + experimental phase

This version stores register values for main thread as main_ctx, updates a stack variable, copies register values to alt_ctx and performs a context switch from main_ctx to alt_ctx. Since both main and alt ctx point to the same stack and return address, the thread runs main function again, prints updated value of stack variable and exits.

Call & argument passing:
- Under the System V AMD64 ABI (standard on Linux), the first integer or pointer argument is passed in the %rdi register, and second argument in %rsi register.
- When main executes store_registers(&r), the CPU loads the memory address of r into %rdi.
- When main executes context_switch(&main_ctx, %alt_ctx), the CPU loads the memory address of main_ctx into %rdi, and the memory address of alt_ctx into %rsi.
- The call instruction: When main calls get_regs, the CPU pushes the address of the next instruction in main (the return address) onto the stack and decrements %rsp by 8 bytes, then jumps to store_registers:.

Execution inside store_registers.s:
- movq %rsp, 0(%rdi) through movq %r15, 48(%rdi): Copies 64-bit (q = quadword) register values into memory at (%rdi + offset)
- movq (%rsp), %rax and movq %rax, 56(%rdi): Dereferences %rsp to read the return address saved on the stack and stores it in r.ret_addr
- ret: Pops the return address off the stack back into %rip (the instruction pointer), returning control to main right after store_registers(&r)

Execution inside context_switch.s:
- Save outgoing context (%rdi = main_ctx):
    - Writes %rsp, %rbp, %rbx, %r12, %r13, %r14, and %r15 into offsets 0 through 48 of main_ctx.
    - Reads (%rsp) (the return address pushed by call context_switch) into %rax and stores it at offset 56 (ret_addr) of main_ctx.
- Restore incoming context (%rsi = alt_ctx):
    - Loads saved callee-saved registers (%rbp, %rbx, %r12–%r15) from alt_ctx.
    - Sets %rsp to 0(%rsi) (alt_ctx.rsp), loads 56(%rsi) (alt_ctx.ret_addr) into %rax, writes %rax to (%rsp), and executes ret.
- Jump on ret:
    - ret pops the 8-byte address from (%rsp) (incrementing %rsp by 8) and jumps execution to that address—which is right after context_switch(&main_ctx, &alt_ctx) in main().