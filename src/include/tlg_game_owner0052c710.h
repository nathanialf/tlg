/* src/include/tlg_game_owner0052c710.h: the owner FUN_0052c710 hands its
 * tasks to and its lists (game region; docs/TARGETS.md). Every name here is
 * derived. */
#ifndef TLG_GAME_OWNER0052C710_H
#define TLG_GAME_OWNER0052C710_H

#include "tlg_types.h"
#include "tlg_game_array.h"
#include "tlg_game_node.h"

/* derived names: a task of the owner's lists, counted: its delay at +0xc,
 * the key the lists are sorted by (FUN_0139e960). FUN_0052c710's
 * Task0052c710 classes are of this layout. */
class Task00be8900 : public Counted00c14bc0 /* derived name */
{
  public:
    int delay; /* +0xc */
};

/* derived names: the owner: lists of counted references to tasks from
 * +0x3a40, 0x18 bytes each, picked by an unsigned index (`mov eax, edx;
 * lea r15, [rax+rax*2]` at 0xbe890e); its class is not traced */
struct Owner0052c710 { /* derived name */
    u8 unknown0[0x3a40];
    Array05943280<Ref00503fb0<Task00be8900>> lists[1]; /* +0x3a40: as many as the owner has */
};

/* the task added to the list `kind` (leaf_00be8900.cpp) */
void FUN_00be8900(Owner0052c710 *owner, void *task, unsigned kind); /* derived name */

#endif
