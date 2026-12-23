/* src/include/tlg_sndx_bussfx05a8df90.h: the record of the sound runtime's
 * buss FX at 0x5a8df90 (game region, the sndx runtime at 0xec18b0 to
 * 0xf15220; docs/TARGETS.md), as FUN_00ebf620 to FUN_00ec0170, FUN_00ec15d0,
 * FUN_00ec3870 and FUN_00ec3c00 read it. Every name here is derived. */
#ifndef TLG_SNDX_BUSSFX05A8DF90_H
#define TLG_SNDX_BUSSFX05A8DF90_H

#include <stddef.h>

#include "tlg_sndx_player.h"
#include "tlg_sndx_racks00ebf6b0.h"
#include "tlg_types.h"

/* derived names: a parameter of a sound's data: how a value is applied
 * (bits 16 to 18 of its flags) and its name, a self-relative offset at +0x4
 * (0 for none) */
struct Parameter00ec3c00 { /* derived name */
    u32 flags;
    s32 nameOffset; /* +0x4 */
};

/* derived names: what the parameter's value is looked up in (FUN_00ec1250
 * passes the same two words) */
struct Scope00ec3c00 { /* derived name */
    struct RecordHalf05a8df90 *context;
    u32 scopeIndex;
};

/* derived names: the variable FUN_00ec15d0 finds: its default value (when
 * +0x4a is set) and its value (once +0x4b is set) */
struct Variable00ec3c00 { /* derived name */
    char name[0x40];
    const char *member; /* +0x40: the name after its group's "." */
    u8 type;            /* +0x48: the scope, 2 for the finalizer's */
    u8 group;           /* +0x49 */
    bool hasDefault;    /* +0x4a */
    bool set;           /* +0x4b */
    f32 defaultValue;   /* +0x4c */
    f32 value;          /* +0x50 */
    u8 unknown54[4];
};

/* derived names: a buss FX slot of the record, 0xb0 bytes: two names of 64
 * characters, each emptied by its first and its last byte (FUN_00ebff80's
 * stores at +0x0, +0x3f, +0x70, +0xaf) */
struct BussFxSlot00ebff80 {  /* derived name */
    char name0[0x40];        /* derived name */
    const char **rackNames;  /* +0x40: the names of the scope's buss FX (FUN_00ec0170) */
    u32 unknown48;           /* +0x48 */
    u32 rackNameCount;       /* +0x4c */
    Xfader00f0d330 *xfaders; /* +0x50: the scope's variables (FUN_00ec09f0 lets each go) */
    u32 xfaderCount;         /* +0x58: set when the scope's variables are kept (FUN_00ec0170) */
    u8 unknown5c[0x4];
    Variable00ec3c00 *variables; /* +0x60: the scope's variables (FUN_00ec15d0) */
    u32 variableCount;           /* +0x68 */
    u32 changed;                 /* +0x6c: set when a variable is found or added */
    char name70[0x40];           /* +0x70: derived name */

    /* derived name: both names emptied */
    void clear()
    {
        name0[sizeof(name0) - 1] = 0;
        name0[0] = 0;
        clearName70();
    }

    /* derived name: the second name emptied */
    void clearName70()
    {
        name70[sizeof(name70) - 1] = 0;
        name70[0] = 0;
    }

    /* derived name: the first name and the slot's state cleared, the second
     * name kept (FUN_00ebf860) */
    void reset()
    {
        name0[0] = 0;
        name0[sizeof(name0) - 1] = 0;
        rackNames = 0;
        unknown48 = 0;
        rackNameCount = 0;
        xfaderCount = 0;
        variableCount = 0;
        changed = 0;
    }
};

/* derived names: one half of the record at 0x5a8df90, 0x1a8 bytes (FUN_00ebf860
 * indexes the halves by `imul 0x1a8`): an id that starts at -1, a list of
 * racks, two buss FX slots, a flag that selects the hook FUN_00ec3870, the
 * time it was last chosen, and a block the release hook at 0x57ad998 frees */
struct RecordHalf05a8df90 { /* derived name */
    int id;                 /* +0x0 */
    u8 unknown4[0x4];
    Racks00ebf6b0 *racks; /* +0x8 */
    u8 unknown10[0x8];
    int unknown18; /* +0x18 */
    int unknown1c; /* +0x1c */
    u8 unknown20[0x8];
    BussFxSlot00ebff80 slots[2]; /* +0x28 */
    int hooked;                  /* +0x188 */
    u32 variableCapacity;        /* +0x18c: of a slot (FUN_00ec15d0) */
    u64 chosen;                  /* +0x190: sceKernelReadTsc when chosen */
    void *block;                 /* +0x198 */
    void *unknown1a0;            /* +0x1a0 */

    /* derived name: the half emptied (FUN_00ebf860), its block and time kept
     * until then */
    void reset()
    {
        id = -1;
        racks = 0;
        unknown18 = 0;
        unknown1c = 1;
        slots[0].reset();
        slots[1].reset();
        hooked = 0;
        variableCapacity = 0;
        block = 0;
        unknown1a0 = 0;
    }
};

/* derived names: the 0x350-byte record the pointer at 0x5a8df90 holds, two
 * halves */
struct Record05a8df90 { /* derived name */
    RecordHalf05a8df90 halves[2];
};

extern Record05a8df90 *D_5a8df90;

static_assert(offsetof(RecordHalf05a8df90, slots) == 0x28, "FUN_00ec3870's slots");
static_assert(sizeof(BussFxSlot00ebff80) == 0xb0, "FUN_00ec3870's imul 0xb0");
static_assert(sizeof(RecordHalf05a8df90) == 0x1a8, "FUN_00ec3870's imul 0x1a8");
static_assert(sizeof(Variable00ec3c00) == 0x58, "FUN_00ec3870's imul 0x58");

/* derived name: sets the variable the parameter names (leaf_00ec3c00.cpp) */
int FUN_00ec3c00(const Parameter00ec3c00 *parameter, const Scope00ec3c00 *scope,
                 f32 value); /* derived name */

/* derived names: the runtime's snprintf (leaf_00ed2c10.cpp) and a rack given a
 * setting */
void FUN_00ed2c10(char *buffer, size_t size, const char *format, ...); /* derived name */
void FUN_00ecf7f0(Rack00ebf6b0 *rack, const char *setting);            /* derived name */

extern const char D_15c2269[6]; /* "%s=%s" */

/* derived name: the setting "name=value" handed to the rack of the scope's buss
 * FX `index`, when the half has one. The base holds it in line twice: 0xec06a0
 * (FUN_00ec0170) and 0xec3b16 (FUN_00ec3870); the text's buffer is declared
 * first (the file is C): the scope is read ahead of the racks' test (0xec3b1d) */
static inline void setRackParameter(RecordHalf05a8df90 *half, u32 scope, u32 index,
                                    const char *name, const char *value) /* derived name */
{
    char setting[0x40];
    Racks00ebf6b0 *racks = half->racks;
    if (!racks)
        return;
    const u32 entry = index + racks->firstEntries[scope];
    if (entry >= racks->entryCount || !racks->entries)
        return;
    const u32 rack = racks->entries[entry].rack;
    FUN_00ed2c10(setting, sizeof(setting), D_15c2269, name, value);
    FUN_00ecf7f0(&racks->racks[rack], setting);
}

#endif
