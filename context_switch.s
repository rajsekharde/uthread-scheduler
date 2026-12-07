.global context_switch
.type context_switch, @function

# void context_switch(struct regs *old_ctx, struct regs *new_ctx)
# %rdi = old_ctx
# %rsi = new_ctx
context_switch:
    # 1. Save outgoing thread state into old_ctx (%rdi)
    movq %rsp, 0(%rdi)
    movq %rbp, 8(%rdi)
    movq %rbx, 16(%rdi)
    movq %r12, 24(%rdi)
    movq %r13, 32(%rdi)
    movq %r14, 40(%rdi)
    movq %r15, 48(%rdi)
    movq (%rsp), %rax        # return address pushed on stack by `call context_switch`
    movq %rax, 56(%rdi)

    # 2. Restore incoming thread state from new_ctx (%rsi)
    movq 8(%rsi), %rbp
    movq 16(%rsi), %rbx
    movq 24(%rsi), %r12
    movq 32(%rsi), %r13
    movq 40(%rsi), %r14
    movq 48(%rsi), %r15

    movq 0(%rsi), %rsp       # switch onto new_ctx's stack
    movq 56(%rsi), %rax      # load target return address
    movq %rax, (%rsp)        # place target return address at top of restored stack

    ret                      # pops %rax from (%rsp) and jumps to it

.section .note.GNU-stack,"",@progbits
