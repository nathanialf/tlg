/* src/include/tlg_game_object016b1c18.h: the class whose vtable is at
 * 0x16b1c18 (game region; docs/TARGETS.md): the save record, the object at
 * +0x108 of the object the pointer at 0x57c9390 holds. */
#ifndef TLG_GAME_OBJECT016B1C18_H
#define TLG_GAME_OBJECT016B1C18_H

#include "tlg_types.h"
#include "tlg_game_block.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016ce240.h"
#include "tlg_game_object016ce308.h"

/* derived name: the class whose vtable is at 0x16b1c18
 * (config/vtables.derived.base.txt, stored by its creator FUN_00a1cfe0 and
 * its destructor FUN_00a25d80), derived from Object016b9108: its slots 2 to
 * 4 are the base's. The executable registers it as "SaveData", 0x68 bytes
 * (the type at 0x58270e0, registered by FUN_00a1d2d0 at 0xa25bd7; the
 * creator's `mov edi, 0x68` at 0xa1cff8), with three fields, whose
 * registered names are the members' names here: "GameConfig" at +0x28,
 * "PerpetualData" at +0x30 (registered with 0x368 bytes: Object016ce308) and
 * "GameProgress" at +0x38 (registered with 0x328 bytes: Object016ce240).
 * The destructor FUN_00a25d80 (leaf_00a25d80.cpp) releases the three as
 * counted references, last first (+0x38 at 0xa25dd5, +0x30 at 0xa25e52: the
 * pointer cleared, `cmp dword [r+8], 0xdeadc0de`, the count dropped), and
 * the block at +0x40 before them (0xa25d97). The class of "GameConfig"
 * (registered with 0x88 bytes) has no model yet: it is held as the root
 * class. */
class Object016b1c18 : public Object016b9108 /* derived name */
{
  public:
    virtual ~Object016b1c18();

    u8 unknown24[0x4];
    Ref00503fb0<Object016b9108> GameConfig;    /* +0x28 */
    Ref00503fb0<Object016ce308> PerpetualData; /* +0x30 */
    Ref00503fb0<Object016ce240> GameProgress;  /* +0x38 */
    /* +0x40: an owned block, released by the destructor (`mov rax, [r15+0x40]; ... cmp ecx, 0xa`) */
    OwnedBlock05943280 block40;
    u8 unknown48[0x14];
    /* +0x5c: set to 1 by the script function "LoadProgress" (FUN_001b2ef0, 0x1b2f0f) */
    int unknown5c;
    u8 unknown60[0x8];
};

static_assert(sizeof(Object016b1c18) == 0x68 &&
                  __builtin_offsetof(Object016b1c18, unknown5c) == 0x5c,
              "Object016b1c18's registered size");

#endif
