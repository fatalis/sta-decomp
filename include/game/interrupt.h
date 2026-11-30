/* Interrupt handler code: see "Inline asm policy" in docs/MATCHING.md. */
#ifndef GAME_INTERRUPT_H
#define GAME_INTERRUPT_H

/* what a handler does last (the SDK's ExitHandler) */
#define ExitHandler() asm __volatile__("sync\n ei\n")

#endif
