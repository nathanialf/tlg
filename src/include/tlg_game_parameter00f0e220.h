/* src/include/tlg_game_parameter00f0e220.h: one parameter of a sound as the
 * sound runtime hands it over (game region; docs/TARGETS.md). Every name here
 * is derived. */
#ifndef TLG_GAME_PARAMETER00F0E220_H
#define TLG_GAME_PARAMETER00F0E220_H

#include "tlg_types.h"

/* derived names: one parameter of a sound as FUN_00efce70 hands it over,
 * 0x38 bytes (`imul rax, 0x38` at 0xefcea6); read by FUN_00f0e220 and
 * FUN_00ebe2a0. No byte array in it: FUN_00ebe2a0's frame has it below
 * the API lock's pair (rbp-0x70), where the stack protector puts an
 * address-taken record that holds no array (cookbook 3440) */
struct Parameter00f0e220 { /* derived name */
    u64 unknown0;
    const char *name; /* +0x8 */
    u64 unknown10;
    int unknown18;
    int value; /* +0x1c */
    u64 unknown20;
    u64 unknown28;
    u64 unknown30;
};

/* derived name: the parameters of a handle, not traced (their count when the
 * records are null) */
int FUN_00efce70(int handle, u32 kind, int first, Parameter00f0e220 *parameters,
                 u32 count); /* derived name */

#endif
