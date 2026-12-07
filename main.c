#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>

#define STACK_SIZE 8192

// Stores register values
struct regs
{
    uint64_t rsp;      // stack pointer at entry to get_regs
    uint64_t rbp;      // base pointer of the caller
    uint64_t rbx;      // callee-saved general-purpose register RBX
    uint64_t r12;      // callee-saved general-purpose register R12
    uint64_t r13;      // callee-saved general-purpose register R13
    uint64_t r14;      // callee-saved general-purpose register R14
    uint64_t r15;      // callee-saved general-purpose register R15
    uint64_t ret_addr; // Return address sitting on top of the stack when store_registers begins
};

// Thread state values
typedef enum
{
    READY,
    RUNNING,
    BLOCKED,
    TERMINATED
} thread_state_t;

// Thread control block
typedef struct user_tcb
{
    int tid;               // thread id
    thread_state_t state;  // current thread state
    void *stack_base;      // base pointer of the allocated stack buffer
    size_t stack_size;     // stack size in bytes
    struct regs registers; // register values
} user_tcb;

extern void store_registers(struct regs *out);
extern void context_switch(struct regs *old_ctx, struct regs *new_ctx);

static user_tcb main_tcb;
static user_tcb worker_tcb;

void printRegs(user_tcb *tcb);

void init_thread(user_tcb *tcb, int tid, void (*entry)(void), size_t stack_size)
{
    void *mem = aligned_alloc(16, stack_size);
    if (!mem)
    {
        perror("aligned_alloc");
        exit(1);
    }

    uint8_t *sp = (uint8_t *)mem + stack_size;
    sp = (uint8_t *)((uintptr_t)sp & ~(uintptr_t)0xFULL);
    sp -= 8; // leaves %rsp 16-byte aligned after `ret` pops the 8-byte return address
    *(uint64_t *)sp = (uint64_t)(uintptr_t)entry;

    tcb->tid = tid;
    tcb->state = READY;
    tcb->stack_base = mem;
    tcb->stack_size = stack_size;

    tcb->registers.rsp = (uint64_t)(uintptr_t)sp;
    tcb->registers.rbp = 0;
    tcb->registers.rbx = 0;
    tcb->registers.r12 = 0;
    tcb->registers.r13 = 0;
    tcb->registers.r14 = 0;
    tcb->registers.r15 = 0;
    tcb->registers.ret_addr = (uint64_t)(uintptr_t)entry;
}

void worker_fn(void)
{
    int local_val = 42;
    printf("[worker] Started on separate stack! local_val = %d\n", local_val);
    printf("[worker] Switching back to main...\n");

    worker_tcb.state = READY;
    main_tcb.state = RUNNING;
    context_switch(&worker_tcb.registers, &main_tcb.registers);

    // If switched back to worker later, execution resumes right here
    printf("[worker] Resumed again! local_val = %d\n", local_val);

    // Important: Do NOT simply `return` from worker_fn unless a return address/trampoline
    // is set up to handle thread exit; otherwise `ret` would pop 0 and segfault.
    for (;;)
    {
    }
}

int main()
{
    main_tcb.tid = 0;
    main_tcb.state = RUNNING;
    main_tcb.stack_base = NULL;
    main_tcb.stack_size = 0;

    init_thread(&worker_tcb, 1, worker_fn, STACK_SIZE);

    printf("[main] Switching to worker_fn...\n");
    main_tcb.state = READY;
    worker_tcb.state = RUNNING;
    context_switch(&main_tcb.registers, &worker_tcb.registers);

    printf("[main] Back in main after worker yielded!\n");

    free(worker_tcb.stack_base);
    return 0;
}

void printRegs(user_tcb *tcb)
{
    printf("RSP      = 0x%016llx\n", (unsigned long long)tcb->registers.rsp);
    printf("RBP      = 0x%016llx\n", (unsigned long long)tcb->registers.rbp);
    printf("RBX      = 0x%016llx\n", (unsigned long long)tcb->registers.rbx);
    printf("R12      = 0x%016llx\n", (unsigned long long)tcb->registers.r12);
    printf("R13      = 0x%016llx\n", (unsigned long long)tcb->registers.r13);
    printf("R14      = 0x%016llx\n", (unsigned long long)tcb->registers.r14);
    printf("R15      = 0x%016llx\n", (unsigned long long)tcb->registers.r15);
    printf("RET_ADDR = 0x%016llx\n", (unsigned long long)tcb->registers.ret_addr);
}