/* src/include/tlg_debug_break.h: the break of a failed check, `int 0x41`,
 * the console's debugger trap, written as assembly. The base tells it from
 * `__builtin_debugtrap()`, which emits the same instruction: a live-out copy
 * or constant stands ahead of the trap where nothing after it in the block
 * touches memory (0x149a185, 0x149a1b6, 0x13236ce), because an assembly
 * statement has no latency and no memory operand where the builtin's
 * instruction loads with a latency of 100; and two equal traps before one
 * block are not merged (FUN_01303570), because the compiler ends a common
 * tail at an assembly statement (LLVM 3.7.1 lib/CodeGen/BranchFolding.cpp:360).
 * With a "memory" clobber the copies go after the trap again. */
#ifndef TLG_DEBUG_BREAK_H
#define TLG_DEBUG_BREAK_H

#define DEBUG_BREAK() __asm__ __volatile__("int $0x41") /* derived name */

#endif
