/* src/include/tlg_sndx_variable.h: the sound runtime's variables
 * (sndx_variable.c, named by the reports of FUN_00f0b0a0; game region, the
 * sndx runtime at 0xec18b0 to 0xf15220; docs/TARGETS.md): the values written
 * to a variable in a scope, the scopes, and the runtime's block of them at
 * 0x5aa21e0 (FUN_00f0a130). Every name here is derived. */
#ifndef TLG_SNDX_VARIABLE_H
#define TLG_SNDX_VARIABLE_H

#include <stddef.h>

#include "tlg_types.h"

/* a value written to a variable in a scope, 24 bytes (FUN_00f0ab60 takes it
 * from the block's free list and fills it) */
struct Variable05aa21e0 {   /* derived name */
    Variable05aa21e0 *next; /* +0x0: the scope's next, or the next free one */
    u32 handle;             /* +0x8: of the resource whose item it is */
    /* +0xc: what FUN_00f0b180 finds it by: in an instance's scope the
     * handle in the top half and the item's key in the bottom one, in the
     * block's own scope the key */
    u32 key;
    u32 flags; /* +0x10: the item's */
    f32 value; /* +0x14 */
};

/* the values written to variables in one scope (an instance's +0x4f0, the
 * block's +0x20), read under a count of readers and written while a writer
 * holds it (sndxReadLock) */
struct Scope00f0ab60 {           /* derived name */
    Variable05aa21e0 *variables; /* +0x0 */
    s32 readers;                 /* +0x8 */
    /* +0xc: the instance whose scope it is (FUN_00ed88e0), -1 for the
     * block's own (FUN_00f0a130) */
    u32 handle;
    /* +0x10: not zero when `values` holds the values of the variables
     * 0x8000 to 0x8009 (FUN_00f0b180) */
    u8 hasValues;
    u8 unknown11[0x3];
    f32 values[10]; /* +0x14 */
    u8 unknown3c[0x4];
};

static_assert(sizeof(Scope00f0ab60) == 0x40, "an instance's +0x4f0 to +0x530");
static_assert(offsetof(Scope00f0ab60, values) == 0x14, "the values");

/* one of the names an item gives its values (FUN_00f0b180 hands them to
 * the block's function) */
struct NamedValue05aa21e0 { /* derived name */
    const char *name;       /* +0x0: 0 when it has none */
    f32 value;              /* +0x8 */
};

/* what the block's function is asked about a variable that no scope holds
 * (FUN_00f0b180) */
struct Query05aa21e0 {         /* derived name */
    u32 handle;                /* +0x0: of the resource whose item it is */
    u32 scope;                 /* +0x4: the block's own scope's handle */
    u32 key;                   /* +0x8: the item's */
    const char *name;          /* +0x10: the item's, 0 when it has none */
    NamedValue05aa21e0 *names; /* +0x18: the item's named values, 0 when it has none */
    u32 unknown20;             /* +0x20: 0 */
};

/* the function the block asks for a variable's value; its result is not
 * read */
typedef int (*VariableFunction05aa21e0)(void *context, Query05aa21e0 *query,
                                        f32 *value); /* derived name */

/* the runtime's variables (0x70 bytes, from the arena; FUN_00f0a2d0 clears
 * it): the free ones, all of them and their count, under a spin lock; the
 * scope of the variables written in no instance; the function asked for a
 * value no scope holds */
struct Block05aa21e0 {           /* derived name */
    Variable05aa21e0 *free;      /* +0x0 */
    Variable05aa21e0 *variables; /* +0x8: all of them */
    u32 capacity;                /* +0x10 */
    /* +0x14: taken from the free list (FUN_00f0ab60). volatile: written under the lock and read
     * without it by the game's statistics (0xebce0e); behind its write the base reads the block's
     * address again (0xf0ad0b, 0xf0ad0e) */
    volatile u32 used;
    s32 lock; /* +0x18 */
    u8 unknown1c[0x4];
    Scope00f0ab60 scope;               /* +0x20 */
    VariableFunction05aa21e0 function; /* +0x60 */
    void *context;                     /* +0x68: its first argument */
};

static_assert(offsetof(Block05aa21e0, scope) == 0x20, "the block's scope");
static_assert(offsetof(Block05aa21e0, function) == 0x60, "the function");
static_assert(sizeof(Block05aa21e0) == 0x70, "the arena's 0x70 bytes");

extern Block05aa21e0 *D_5aa21e0;

#endif
