# Theory of user space threads

User-space threads are threads of execution created, scheduled, and managed entirely in user space by a program rather than by the operating system kernel.

It is created by adding lightweight execution state inside that process's user memor. It includes:
- Thread Control Block (TCB): Stores the thread's saved CPU registers (instruction pointer, stack pointer, general-purpose registers), thread ID, priority/state flags, and scheduling metadata.
- Private stack: Each user thread gets its own stack region in heap memory so local variables and call frames stay isolated. The private stack can start with a few KB and grow dynamically, compared to traditional OS threads having an 8 MB stack.
- Scheduler: Maintains a run queue in user memory. Switching from Thread A to Thread B saves Thread A's registers to its user-space TCB, loads Thread B's registers, and updates the stack pointer, without crossing the privilege boundary into kernel mode.

Advantages over kernel threads:
- Low context-switch overhead: Switching threads stays in user mode, avoiding mode transitions, kernel stack saves, and heavy kernel scheduler paths.
- Tiny memory footprint: Millions of lightweight user threads or tasks can coexist in a single process when stacks are small and allocated in user space.
- Custom scheduling policies: Applications can tailor scheduling to workload needs, such as priority queues, deadline-aware dispatch, or cache-friendly work stealing without modifying the OS kernel.
- Predictable, fast creation/destruction: Allocating a user stack and TCB is just memory management inside the process rather than a kernel object allocation.


## Thread Control Block

Stores id, state, context of a user space thread

```bash
// Stores register values
struct regs {
    uint64_t rsp; // stack pointer at entry to get_regs
    uint64_t rbp; // base pointer of the caller (main)
    uint64_t rbx; // callee-saved general-purpose register RBX
    uint64_t r12; // callee-saved general-purpose register R12
    uint64_t r13; // callee-saved general-purpose register R13
    uint64_t r14; // callee-saved general-purpose register R14
    uint64_t r15; // callee-saved general-purpose register R15
    uint64_t ret_addr; // Return address sitting on top of the stack when get_regs begins
};

// Thread state values
typedef enum {
    READY,
    RUNNING,
    BLOCKED,
    TERMINATED
} thread_state_t;

// Thread control block
typedef struct user_tcb {
    int tid; // thread id
    thread_state_t state; // current thread state
    size_t stack_size; // stack size
    struct regs registers; // register values
} user_tcb;
```