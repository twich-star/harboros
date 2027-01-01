# HarborOS Roadmap

This roadmap keeps the project focused on small, understandable milestones.

## Milestone 0 — Bootstrap (current)
- [x] Multiboot entry and boot assembly
- [x] Minimal kernel entry point
- [x] VGA text console output
- [x] Basic build system and linker script

## Milestone 1 — Core kernel
- [ ] GDT (Global Descriptor Table)
- [ ] IDT (Interrupt Descriptor Table) and ISR handlers
- [ ] PIC/PIT timer interrupts
- [ ] Keyboard input (PS/2)

## Milestone 2 — Memory
- [ ] Physical memory manager (bitmap/buddy)
- [ ] Paging and virtual memory
- [ ] Kernel heap allocator

## Milestone 3 — Unix-like foundations
- [ ] Process/task structures
- [ ] Basic scheduler
- [ ] System call interface
- [ ] Simple VFS layer

## Milestone 4 — Userland
- [ ] Minimal libc subset
- [ ] Init process
- [ ] Basic shell
- [ ] Simple utilities

## Notes

HarborOS is a learning-oriented project. Clarity and correctness come before feature count.
