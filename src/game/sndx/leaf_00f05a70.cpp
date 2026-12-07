/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_sndx_arena.h"
#include "tlg_types.h"

/* derived names: the runtime's parts, each a four-character tag, its
 * initialize function (the arena and the two arguments FUN_00f05a70 was
 * given) and its shutdown function; the table at 0x57ad9a0 ends with a null
 * initialize ("CORE" FUN_00f05610 to "PLYR" FUN_00edbb70, twelve of them) */
struct Part057ad9a0 { /* derived name */
    char tag[4];
    u8 unknown4[0x4];
    int (*initialize)(SndxArena *arena, void *unknown1, void *unknown2); /* +0x8 */
    void (*shutdown)();                                                  /* +0x10 */
};

/* derived names: what heads each part's memory in the arena: its tag, the
 * bytes up to the next part's, itself and the part before (the list at
 * 0x5a8e168); 16-byte aligned */
struct Chunk05a8e168 { /* derived name */
    char tag[4];
    u32 size;            /* +0x4 */
    Chunk05a8e168 *self; /* +0x8 */
    Chunk05a8e168 *next; /* +0x10 */
};

extern Part057ad9a0 D_57ad9a0[];
extern Chunk05a8e168 *D_5a8e168; /* derived name: the last part's chunk */
extern void *D_5a8e158;          /* derived name: the "SNDH" mark before the parts */
extern void *D_5a8e160;          /* derived name: the "SNDF" mark after them */
extern const char D_152254e[];   /* "SNDH" */
extern const char D_1522552[];   /* "SNDF" */

void FUN_00ed1a40(void *buffer, const void *data, u64 size); /* derived name (leaf_00f170d0.cpp) */

/* derived name: `bytes` of the arena at `align` as they are: null while it
 * only measures (sndxArenaTake without the zeroing) */
static inline void *takeBytes(SndxArena *arena, u64 bytes, u64 align) /* derived name */
{
    u64 at = 0;
    if (arena) {
        const u64 size = (arena->size + align - 1) & ~(align - 1);
        if (arena->cursor) {
            at = (arena->cursor + align - 1) & ~(align - 1);
            arena->cursor = at + bytes;
        }
        arena->size = size + bytes;
        if (arena->alignment < align)
            arena->alignment = align;
    }
    return reinterpret_cast<void *>(at);
}

/* derived name: `bytes` of the arena at `align`, zeroed (sndxArenaTake at
 * any alignment) */
static inline void *takeZeroed(SndxArena *arena, u64 bytes, u64 align) /* derived name */
{
    u64 at = 0;
    if (arena) {
        const u64 size = (arena->size + align - 1) & ~(align - 1);
        if (arena->cursor) {
            at = (arena->cursor + align - 1) & ~(align - 1);
            arena->cursor = at + bytes;
            if (bytes)
                memset(reinterpret_cast<void *>(at), 0, bytes);
        }
        arena->size = size + bytes;
        if (arena->alignment < align)
            arena->alignment = align;
    }
    return reinterpret_cast<void *>(at);
}

/* derived name: the runtime's parts initialized in the arena in turn, each
 * headed by a chunk, between an "SNDH" and an "SNDF" mark; when one fails
 * (negative) and the arena has memory, the parts before it are shut down
 * last first and its result returned, else 0 */
// NONMATCHING: 23/157 single-unit, 621 bytes for 596 (round 1481S, two compiles): the arena's
// loads in the base's order with size first (kept); this build unswitches the parts' loop on a
// null arena (a second copy calling with rdi 0), the base keeps one loop, its chunk's size
// read from the null arena's cursor on the dead path (`cmp qword [8], 0`); the base reloads the
// part's initialize after the chunk's zeroing (`call [rax]`, the table reachable from it), this
// build keeps the loaded pointer; the shutdown loop counts up to the last part's index (kept at
// rbp-0x30 through the loop, i - 1), this build counts i down. Next: what makes the table
// escape in the base's module and the loop too large to unswitch.
int FUN_00f05a70(SndxArena *arena, void *unknown1, void *unknown2) /* derived name */
{
    void *head = takeBytes(arena, 8, 8);
    if (head) {
        FUN_00ed1a40(head, D_152254e, 8);
        D_5a8e158 = head;
    }
    for (u32 i = 0; D_57ad9a0[i].initialize; ++i) {
        Chunk05a8e168 *chunk =
            static_cast<Chunk05a8e168 *>(takeZeroed(arena, sizeof(Chunk05a8e168), 16));
        const int result = D_57ad9a0[i].initialize(arena, unknown1, unknown2);
        if (result < 0) {
            if (arena && arena->memory) {
                u32 j = i;
                do {
                    --j;
                    D_57ad9a0[j].shutdown();
                } while (j != 0);
            }
            return result;
        }
        if (chunk) {
            FUN_00ed1a40(chunk, D_57ad9a0[i].tag, 4);
            chunk->self = chunk;
            chunk->size = static_cast<u32>(((arena->cursor + 7) & ~static_cast<u64>(7)) -
                                           reinterpret_cast<u64>(chunk));
            chunk->next = D_5a8e168;
            D_5a8e168 = chunk;
        }
    }
    void *foot = takeBytes(arena, 8, 8);
    if (foot) {
        FUN_00ed1a40(foot, D_1522552, 8);
        D_5a8e160 = foot;
    }
    return 0;
}
