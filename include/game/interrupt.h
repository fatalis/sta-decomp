/* Interrupt handler code: see "Inline asm policy" in docs/MATCHING.md. */
#ifndef GAME_INTERRUPT_H
#define GAME_INTERRUPT_H

/* what a handler does last (the SDK's ExitHandler) */
/* PORTING: EE inline asm (sync; ei). A host has no interrupt handlers to leave; make it a no-op. */
#define ExitHandler() asm __volatile__("sync\n ei\n")

#endif
