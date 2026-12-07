# exports the store_registers symbol so the linker (ld) can connect main.c's call to this label
.global store_registers

# .type store_registers, @function marks the symbol as a function in the ELF object metadata
.type store_registers, @function

# void store_registers(struct regs *out)
# %rdi holds the pointer to 'out'
store_registers:
    movq %rsp, 0(%rdi)      # save stack pointer
    movq %rbp, 8(%rdi)      # save frame pointer
    movq %rbx, 16(%rdi)     # save RBX
    movq %r12, 24(%rdi)     # save R12
    movq %r13, 32(%rdi)     # save R13
    movq %r14, 40(%rdi)     # save R14
    movq %r15, 48(%rdi)     # save R15
    movq (%rsp), %rax       # caller's return address (where it resumes)
    movq %rax, 56(%rdi)     # save return address
    ret

.section .note.GNU-stack,"",@progbits
