# User-space thread scheduler

A lightweight user-space thread scheduler and state manager built in C to explore fast context switching, custom scheduling policies, and low-overhead concurrency without kernel intervention.

Features:
- State and context management using a Thread Control Block (TCB)
- Ready queue, scheduling algorithms (preemptive & non-preemptive)
- Safe, lightweight context switch by saving and restoring CPU register values
- Low stack size (few KBs) and fast creation and cleanup