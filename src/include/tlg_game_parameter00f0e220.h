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
    int handle;            /* +0x0: the handle it was asked of */
    const char *name;      /* +0x8: "" when it has none */
    const char *unknown10; /* +0x10: its second text, "" when it has none */
    u32 flags;             /* +0x18: the item's, the top bit set for one of the second group */
    int value;             /* +0x1c: the item's key (the id sceSndxSetGlobalVariableByIdF takes) */
    u32 unknown20;         /* +0x20: the item's +0x14 */
    u32 unknown24;         /* +0x24: the same */
    u32 unknown28;         /* +0x28: the item's +0x18 */
    u32 unknown2c;         /* +0x2c: the item's +0x1c */
    u64 unknown30;
};

/* derived names: which of a handle's variables FUN_00efce70 counts and hands
 * over ("Invalid variable type (%d)" for any other): those of its first
 * group, of its second, or of both in that order; the shown ones only, or
 * all of them */
enum ParameterKind00f0e220 { /* derived name */
                             kParametersShownFirst = 0,
                             kParametersShownSecond = 1,
                             kParametersShownBoth = 2,
                             kParametersAllFirst = 0x1000,
                             kParametersAllSecond = 0x1001,
                             kParametersAllBoth = 0x1002,
};

/* derived name: the variables of a handle of the `kind`: `count` records
 * from the one at `first` (cleared before anything else) when `parameters`
 * is given; returns how many the handle has of the kind, -7 for an unknown
 * kind, -3 when the runtime is not running */
int FUN_00efce70(int handle, u32 kind, int first, Parameter00f0e220 *parameters,
                 u32 count); /* derived name */

#endif
