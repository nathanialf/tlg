/* src/include/tlg_game_object016b1c18.h: the class whose vtable is at
 * 0x16b1c18 (game region; docs/TARGETS.md): the save record, the object at
 * +0x108 of the object the pointer at 0x57c9390 holds. */
#ifndef TLG_GAME_OBJECT016B1C18_H
#define TLG_GAME_OBJECT016B1C18_H

#include "tlg_types.h"
#include "tlg_libc.h"
#include "tlg_game_block.h"
#include "tlg_game_creation.h"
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
    /* inlined in the creator FUN_00a1cfe0 (0xa1d0e8 to 0xa1d263): the save
     * image (0xffff8 bytes) and the two buffers (0x20000 and 0x80000) taken
     * from the thread's heap at an alignment of 32, each stored as it comes;
     * the image's first 16 bytes cleared (`vmovdqu [rax], xmm0` at
     * 0xa1d22b), the buffers cleared, the flags and +0x60 cleared, then the
     * image's first word set to 0xd0000009 (0xa1d263) */
    Object016b1c18(const Name &name) : Object016b9108(name)
    {
        block40.set(allocateBlock(0xffff8, 0x20));
        unknown48 = allocateBlock(0x20000, 0x20);
        unknown50 = allocateBlock(0x80000, 0x20);
        memset(block40.get(), 0, 16);
        memset(unknown48, 0, 0x20000);
        memset(unknown50, 0, 0x80000);
        unknown58 = 0;
        unknown5c = 0;
        syncDelay = 0;
        *static_cast<u32 *>(block40.get()) = 0xd0000009;
    }

    virtual ~Object016b1c18();

    /* +0x24: taken around each save (FUN_00a26000, FUN_00a26130,
     * FUN_00a26540: `lock cmpxchg [r14+0x24], r13d` with r13d 1 at
     * 0xa2602a, given back with `mov eax, 1; lock cmpxchg` of 0 at 0xa260fa) */
    Lock059458a4 lock24;
    Ref00503fb0<Object016b9108> GameConfig;    /* +0x28 */
    Ref00503fb0<Object016ce308> PerpetualData; /* +0x30 */
    Ref00503fb0<Object016ce240> GameProgress;  /* +0x38 */
    /* +0x40: an owned block, released by the destructor (`mov rax, [r15+0x40]; ... cmp ecx, 0xa`) */
    OwnedBlock05943280 block40;
    /* +0x48: 0x20000 bytes from the constructor, cleared */
    void *unknown48;
    /* +0x50: 0x80000 bytes copied into the block at +0x72000 before the
     * perpetual data is saved (FUN_00a26130, 0xa26213) */
    void *unknown50;
    /* +0x58: set to 1 before the progress is saved (FUN_00a26540, 0xa2661e) */
    int unknown58;
    /* +0x5c: set to 1 by the script function "LoadProgress" (FUN_001b2ef0, 0x1b2f0f) */
    int unknown5c;
    /* +0x60: the seconds left before the save memory is synced: 0 from the
     * constructor, half a second after a save (FUN_00a26280, 0xa26481),
     * counted down by the frame's time in FUN_00201c00 (0x2024c3 to 0x2024dd),
     * which calls sceSaveDataSyncSaveDataMemory when it runs out (0x20251a) */
    float syncDelay; /* derived name */
};

/* derived names: the save of one of the record's three objects at a kind
 * and a place in the image (FUN_00a26280, leaf_00a26280.cpp), each under the
 * lock at +0x24, its answer returned: "GameConfig" (kind 0, at 0x10),
 * "PerpetualData" (1, at 0x2000) and "GameProgress" (3, at 0x12000); the
 * script functions "SaveConfig", "SavePerpetual" and "SaveProgress" call the
 * three (leaf_00a26000.cpp), "SaveOldData" FUN_00a26680 with an object of its
 * own (kind 1, at 0x42000) */
int FUN_00a26280(Object016b1c18 *record, Object016b9108 *data, int kind, u32 offset);
int FUN_00a26000(Object016b1c18 *record);
int FUN_00a26130(Object016b1c18 *record);
int FUN_00a26540(Object016b1c18 *record);
int FUN_00a26680(Object016b1c18 *record, Object016b9108 *data);

static_assert(sizeof(Object016b1c18) == 0x68 &&
                  __builtin_offsetof(Object016b1c18, unknown5c) == 0x5c,
              "Object016b1c18's registered size");

#endif
