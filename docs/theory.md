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
    uint64_t rsp; # Stack pointer: Tracks the top of the thread's stack so local variables, spilled registers, and return addresses stay tied to that thread.

    uint64_t rbp; # Base/frame pointer: Marks a fixed reference point in a function's stack frame when frame pointers are enabled (-fno-omit-frame-pointer), and acts as a callee-saved register across calls.

    uint64_t rbx; # Callee-saved general register: Any called function (store_registers or context_switch) must preserve rbx if it uses it, so saving/restoring it keeps the caller's value intact across a switch.

    uint64_t r12; # Callee-saved general register: Works like rbx—used by compiled C code for long-lived local values across function calls, so it must survive a thread switch.

    uint64_t r13; # Callee-saved general register: Same as r12; preserved across calls so a resumed thread sees the exact value it had before switching out.
    uint64_t r14; # callee-saved general-purpose register R14
    uint64_t r15; # callee-saved general-purpose register R15

    uint64_t ret_addr; # Return address: Holds the instruction address where execution should resume ((%rsp) on entry to store_registers / context_switch), or the entry wrapper address for a newly created thread.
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
    int tid; # Thread ID: Unique identifier for a thread so you can tell threads apart in logs, debugging, or future operations like join or lookup.

    thread_state_t state; # Lifecycle state: Records whether the thread is READY to run, currently RUNNING, BLOCKED waiting on something, or TERMINATED after finishing.

    size_t stack_size; # Stack size: Stores how many bytes were allocated for the thread's stack (helpful for bounds checks, debugging, and freeing memory later).
    
    struct regs registers; # Saved register snapshot: Holds the struct regs values for this specific thread so the scheduler can save and restore its execution state.
} user_tcb;
```

## %016llx: Format placeholder:
```bash
    %: Starts a format specifier.

    0: Pad with leading zeros instead of spaces (so a smaller number prints with leading 0s rather than blank spaces).

    16: Minimum width of 16 characters. A 64-bit value has 16 hex digits (0–9, a–f), so this keeps every address/register aligned to 16 digits.

    ll: Length modifier meaning long long (64-bit integer type).

    x: Print in lowercase hexadecimal (a–f).

%llx expects an unsigned long long. r.rsp is type-casted from uint64_t to unsigned long long.
```