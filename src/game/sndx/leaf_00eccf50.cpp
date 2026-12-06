/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_sndx_lock.h"
#include "tlg_types.h"

/* derived names: a node of a tree of eight children, counted at +0x4c */
struct Node00eccf50 { /* derived name */
    u32 id;           /* +0x0: the report's "bussId" */
    u8 unknown4[0x44];
    /* +0x48; volatile: the count of its users, which other threads change
     * (FUN_00ecc880 reads it again for its report after the test: 0xecc908,
     * 0xecc920) */
    volatile s32 users;
    /* +0x4c; volatile: the count other threads change (FUN_00ed1880 reads
     * it again for its report after the test: 0xed1971, 0xed1976) */
    volatile s32 references;
    Node00eccf50 *children[8]; /* +0x50 */
    u8 unknown90[0x8];
};

/* derived names: the engine's runtime (the pointer at 0x5a8dfa0), its nodes
 * at +0xa8 */
struct Runtime00ecc880 { /* derived name */
    u8 unknown0[0xa8];
    Node00eccf50 nodes[128]; /* +0xa8: node 0 is not given out */
};

extern Runtime00ecc880 *D_5a8dfa0; /* derived name */

/* derived name: one reference more on every node below a node, and on the
 * node itself when `self` is set (the children are always counted) */
void FUN_00eccf50(Node00eccf50 *node, int self) /* derived name */
{
    /* volatile: the count other threads change, as read (the frame slots at
     * rbp-0x24 and rbp-0x28, as tlg_sndx_lock.h) */
    volatile s32 current;
    /* volatile: the value to exchange it for (see above) */
    volatile s32 next;
    for (int i = 0; i < 8; ++i) {
        if (node->children[i])
            FUN_00eccf50(node->children[i], 1);
    }
    if (self) {
        do {
            current = node->references;
            next = current + 1;
        } while (sndxCompareAndSwap(const_cast<s32 *>(&node->references), current, next) !=
                 current);
    }
}

extern u32 D_179efa0; /* the log mask */
/* volatile: no code of the executable stores to it (leaf_00eeac70.cpp) */
extern volatile s32 D_5a8e0b0; /* derived name */
extern const char D_15c2709[]; /* the source file's path (sndx_engine_ngs2_orbis.c) */
extern const char D_15c2673[]; /* "Invalid Patch Ref Count (%d) bussId=%d\n" */

int FUN_00ef9960(int, int, int code, const char *file, int line, const char *format,
                 va_list args); /* derived name */

/* derived name: the error report of the file (the shape of
 * leaf_00eeac70.cpp's FUN_00eeadf0); its second parameter is not read (the
 * callers leave rsi unset) */
// NONMATCHING: list-ilp order, the base computes the va_list's address first
// (`lea rcx, [rbp - 0x30]`), the build the overflow area (FUN_00eeadf0's residual)
int FUN_00ecc3c0(int code, int, int line, const char *format, ...) /* derived name */
{
    if ((D_179efa0 & 1) || D_5a8e0b0 != 0) {
        va_list args;
        va_start(args, format);
        FUN_00ef9960(0, 1, code, D_15c2709, line, format, args);
        va_end(args);
    }
    return code;
}

/* derived name: one reference less on every node below a node, and on the
 * node itself when `self` is set (FUN_00eccf50's reverse); a count gone
 * negative is reported and set back to 0 */
void FUN_00ed1880(Node00eccf50 *node, int self) /* derived name */
{
    /* volatile: the count other threads change, as read (see FUN_00eccf50) */
    volatile s32 current;
    /* volatile: the value to exchange it for (see above) */
    volatile s32 next;
    for (int i = 0; i < 8; ++i) {
        if (node->children[i])
            FUN_00ed1880(node->children[i], 1);
    }
    if (self) {
        do {
            current = node->references;
            next = current - 1;
        } while (sndxCompareAndSwap(const_cast<s32 *>(&node->references), current, next) !=
                 current);
        if (node->references < 0) {
            FUN_00ecc3c0(-1, 0, 804, D_15c2673, node->references, node->id);
            node->references = 0;
        }
    }
}

extern const char D_15c263d[]; /* "Invalid Patch Count (%d) instanceHandle=%d bussId=%d\n" */

/* derived names: what holds nodes in eight places */
struct Source00ecc880 { /* derived name */
    u32 id;             /* +0x0: the report's "instanceHandle" */
};

struct Owner00ecc880 { /* derived name */
    u8 unknown0[0x128];
    Source00ecc880 *source; /* +0x128: named in the report, -7 when there is none */
    u8 unknown130[0x10];
    u8 held[8]; /* +0x140: set while the place holds a node */
};

static const u32 kOwnerPlaces = 8; /* derived name */
static const u32 kNodes = 128;     /* derived name */

/* derived name: the owner's place gives its node back: one user less of the
 * node (a count gone negative reported and set back to 0), one reference
 * less on every node below it, the place free */
void FUN_00ecc880(Owner00ecc880 *owner, u32 place, u32 index) /* derived name */
{
    if (place < kOwnerPlaces && index >= 1 && index < kNodes) {
        sndxReadUnlock(const_cast<s32 *>(&D_5a8dfa0->nodes[index].users));
        if (D_5a8dfa0->nodes[index].users < 0) {
            FUN_00ecc3c0(-1, 0, 883, D_15c263d, D_5a8dfa0->nodes[index].users,
                         owner->source ? owner->source->id : -7, index);
            D_5a8dfa0->nodes[index].users = 0;
        }
        FUN_00ed1880(&D_5a8dfa0->nodes[index], 0);
        owner->held[place] = 0;
    }
}
