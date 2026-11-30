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

extern void get_regs(struct regs *out);

int main() {
    // initializes all fields with value 0 on main's stack
    struct regs r = {0};
    get_regs(&r);

    printf("RSP      = 0x%016llx\n", (unsigned long long)r.rsp);
    printf("RBP      = 0x%016llx\n", (unsigned long long)r.rbp);
    printf("RBX      = 0x%016llx\n", (unsigned long long)r.rbx);
    printf("R12      = 0x%016llx\n", (unsigned long long)r.r12);
    printf("R13      = 0x%016llx\n", (unsigned long long)r.r13);
    printf("R14      = 0x%016llx\n", (unsigned long long)r.r14);
    printf("R15      = 0x%016llx\n", (unsigned long long)r.r15);
    printf("RET_ADDR = 0x%016llx\n", (unsigned long long)r.ret_addr);

    return 0;
}

/*
%016llx: Format placeholder:

    %: Starts a format specifier.

    0: Pad with leading zeros instead of spaces (so a smaller number prints with leading 0s rather than blank spaces).

    16: Minimum width of 16 characters. A 64-bit value has 16 hex digits (0–9, a–f), so this keeps every address/register aligned to 16 digits.

    ll: Length modifier meaning long long (64-bit integer type).

    x: Print in lowercase hexadecimal (a–f).

%llx expects an unsigned long long. r.rsp is type-casted from uint64_t to unsigned long long.
*/