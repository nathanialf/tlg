/* src/include/tlg_game_names057d5190.h: a question of the soldier's motions
 * (game region; docs/TARGETS.md). */
#ifndef TLG_GAME_NAMES057D5190_H
#define TLG_GAME_NAMES057D5190_H

class Name;

/* whether a motion is one of the two of the table at 0x57d5190, which is the
 * soldier's file's own (func_0045f8f0.cpp). No address of its own: in line in
 * FUN_004315b0 (0x437668), FUN_00ad1cc0 (0xad1e48) and FUN_00ad2030
 * (0xad23c1), where the answer is widened before it is turned round (`movzx
 * eax, al; xor eax, 1` at 0xad23d5): INFERRED: the file that asks did not see the body */
bool isListed057d5190(const Name &name); /* derived name */

#endif
