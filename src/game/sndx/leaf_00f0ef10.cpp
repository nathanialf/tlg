/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_game_memory.h"
#include "tlg_sndx_arena.h"
#include "tlg_sndx_lock.h"
#include "tlg_types.h"

struct Node05ace480 { /* derived name: a node (32 bytes), the next free one at +0x0 */
    Node05ace480 *next;
    u8 unknown8[0x18];
};

/* derived names: the 32-byte record the pointer at 0x5ace480 holds: a list
 * of free nodes, a count FUN_00f0ef40 lowers and the lock word over both */
struct Record05ace480 {      /* derived name */
    Node05ace480 *freeNodes; /* +0x0 */
    Node05ace480 *nodes;     /* +0x8: all of them (FUN_00f0ed90) */
    u32 capacity;            /* +0x10 */
    s32 count;               /* +0x14 */
    s32 lock;                /* +0x18: sndxSpinLock's */
    u8 unknown1c[0x4];
};

extern Record05ace480 *D_5ace480;

extern const char D_15c4e45[]; /* "maxAutomations" */

static const u32 kMaxAutomations = 0xffff; /* derived name */

/* derived names: an entry of the setup table: the record at 0x5ace480 and
 * its nodes from the arena, their count from the configuration (256 by
 * default, at least 1, at most 65535), every node put on the free list, none
 * counted, the lock free; returns 0 (FUN_00f0cf70's twin, leaf_00f0d0f0.cpp) */
// NONMATCHING: 382 bytes for 378, 76/110: FUN_00f0cf70's residual exactly (the last node's address
// split into a `lea` before the loop and `add rcx, -32` after it; the loop's registers follow).
// Round 1214B, one compile.
int FUN_00f0ed90(SndxArena *arena, void *config) /* derived name */
{
    u32 count;
    FUN_00ed3190(config, D_15c4e45, 256, &count);
    count = count != 0 ? (count <= kMaxAutomations ? count : kMaxAutomations) : 1;
    Record05ace480 *record =
        static_cast<Record05ace480 *>(sndxArenaTake(arena, sizeof(Record05ace480)));
    Node05ace480 *nodes =
        static_cast<Node05ace480 *>(sndxArenaTake(arena, count * sizeof(Node05ace480)));
    if (record) {
        if (count != 0) {
            /* the last node heads the free list once every node is put on it */
            Node05ace480 *const last = nodes + count - 1;
            Node05ace480 *free = record->freeNodes;
            for (u32 i = 0; i < count; ++i) {
                nodes[i].next = free;
                free = &nodes[i];
            }
            record->freeNodes = last;
        }
        record->nodes = nodes;
        record->capacity = count;
        record->lock = 0;
        D_5ace480 = record;
    }
    return 0;
}

/* derived name: the record released when there is one: zeroed and the
 * pointer cleared; returns 0 */
int FUN_00f0ef10() /* derived name */
{
    if (D_5ace480 != 0) {
        clearMemory(D_5ace480, sizeof(Record05ace480));
        D_5ace480 = 0;
    }
    return 0;
}

/* derived name: gives a node back to the free list under the lock, one
 * fewer counted */
void FUN_00f0ef40(Node05ace480 *node) /* derived name */
{
    sndxSpinLock(&D_5ace480->lock);
    Record05ace480 *record = D_5ace480;
    node->next = record->freeNodes;
    record->freeNodes = node;
    --record->count;
    sndxSpinUnlock(&D_5ace480->lock);
}
