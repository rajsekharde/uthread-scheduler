# exports the get_regs symbol so the linker (ld) can connect main.c's call to this label
.global get_regs

# .type get_regs, @function marks the symbol as a function in the ELF object metadata
.type get_regs, @function

# void get_regs(struct regs *out)
# %rdi holds the pointer to 'out'
get_regs:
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
