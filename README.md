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

In this version, main allocates a chunk of memory to act as worker_fn's private stack, writes the address of worker_fn onto the top of that new stack, and records that stack pointer and entry address inside worker_tcb.

When main calls context_switch(&main_tcb.registers, &worker_tcb.registers), the CPU saves main's current registers and stack pointer (%rsp) into main_tcb, swaps %rsp over to worker_fn's new stack, and executes ret. That ret pops worker_fn's address off the new stack and jumps straight into worker_fn with its own local variable local_val = 42 safely on its own stack. When worker_fn calls context_switch back, it saves worker_tcb and restores main_tcb, landing right after the context_switch call in main.

