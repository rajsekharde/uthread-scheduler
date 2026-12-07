#include <stdio.h>
#include <stdint.h>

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

extern void store_registers(struct regs *out);
extern void context_switch(struct regs *old_ctx, struct regs *new_ctx);

void printRegs(user_tcb *tcb);

int main() {
    // declare main and alt context structs with default values
    struct regs main_ctx = {0};
    struct regs alt_ctx = {0};
    int phase = 0; // initialize stack variable

    // store register values of main function in main_ctx
    store_registers(&main_ctx);

    // false for alt_ctx
    if(phase == 0) {
        phase = 1; // update stack variable for main_ctx
        
        alt_ctx = main_ctx; // main and alt ctx point to the same stack and return address
        printf("Switching from main (phase 0 -> 1)\n");

        // switch from main to alt ctx
        context_switch(&main_ctx, &alt_ctx);
    }

    // continue in alt ctx
    printf("Back in main (phase = %d)\n", phase);

    return 0;
}

void printRegs(user_tcb *tcb) {
    printf("RSP      = 0x%016llx\n", (unsigned long long)tcb->registers.rsp);
    printf("RBP      = 0x%016llx\n", (unsigned long long)tcb->registers.rbp);
    printf("RBX      = 0x%016llx\n", (unsigned long long)tcb->registers.rbx);
    printf("R12      = 0x%016llx\n", (unsigned long long)tcb->registers.r12);
    printf("R13      = 0x%016llx\n", (unsigned long long)tcb->registers.r13);
    printf("R14      = 0x%016llx\n", (unsigned long long)tcb->registers.r14);
    printf("R15      = 0x%016llx\n", (unsigned long long)tcb->registers.r15);
    printf("RET_ADDR = 0x%016llx\n", (unsigned long long)tcb->registers.ret_addr);
}