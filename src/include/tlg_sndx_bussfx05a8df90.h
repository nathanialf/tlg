/* src/include/tlg_sndx_bussfx05a8df90.h: the record of the sound runtime's
 * buss FX at 0x5a8df90 (game region, the sndx runtime at 0xec18b0 to
 * 0xf15220; docs/TARGETS.md), as FUN_00ebf620 to FUN_00ec0170, FUN_00ec15d0,
 * FUN_00ec3870 and FUN_00ec3c00 read it. Every name here is derived. */
#ifndef TLG_SNDX_BUSSFX05A8DF90_H
#define TLG_SNDX_BUSSFX05A8DF90_H

#include <stddef.h>

#include "tlg_sndx_player.h"
#include "tlg_sndx_racks00ebf6b0.h"
#include "tlg_sndx_runtime.h"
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
struct BussFxSlot00ebff80 { /* derived name */
    char name0[0x40];       /* derived name */
    char **rackNames;       /* +0x40: the names of the scope's buss FX (FUN_00ec0170) */
    /* +0x48: how many racks a patch may have for the scope (0xec1902), given by the setup
     * (0xec4422) */
    u32 rackNameCapacity;    /* derived name */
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
        clearName0();
        clearName70();
    }

    /* derived name: the first name emptied (0xebf9b4 in FUN_00ebf860's reset; 0xec4407 and 0xec446b
     * in FUN_00ec3d00, which sets the slot up) */
    void clearName0()
    {
        name0[sizeof(name0) - 1] = 0;
        name0[0] = 0;
    }

    /* derived name: the second name emptied */
    void clearName70()
    {
        name70[sizeof(name70) - 1] = 0;
        name70[0] = 0;
    }
};

/* derived names: one half of the record at 0x5a8df90, 0x1a8 bytes (FUN_00ebf860
 * indexes the halves by `imul 0x1a8`): an id that starts at -1, a list of
 * racks, two buss FX slots, the room for a patch's variables, the
 * time it was last chosen, and a block the release hook at 0x57ad998 frees */
struct RecordHalf05a8df90 { /* derived name */
    int id;                 /* +0x0 */
    u8 unknown4[0x4];
    Racks00ebf6b0 *racks; /* +0x8 */
    char **nodeNames;     /* +0x10: by node, 32 bytes each or 0 (0xec341c) */
    u32 unknown18;        /* +0x18: the highest node of a patch (0xec19e2) */
    /* +0x1c: how many nodes a patch may have (0xec18ed), given by the setup (0xec43f1) */
    u32 nodeCapacity; /* derived name */
    u32 nodeCount;    /* +0x20: the patch's (0xec3480) */
    u8 unknown24[0x4];
    BussFxSlot00ebff80 slots[2]; /* +0x28 */
    /* +0x188: how many variables a patch may have (0xec190c), given by the setup (0xec44c7); a
     * half with room for any asks for the hook FUN_00ec3870 (0xebfa61, 0xec0bfd) */
    u32 xfaderCapacity;   /* derived name */
    u32 variableCapacity; /* +0x18c: of a slot (FUN_00ec15d0) */
    u64 chosen;           /* +0x190: sceKernelReadTsc when chosen */
    void *block;          /* +0x198: the "%p" of "already setup" (0xec4364) */
    u64 blockSize;        /* +0x1a0: its "%d": two sizes added (0xec44eb) */

    /* derived name: the half emptied (FUN_00ebf860), its block and time kept
     * until then; the slots' second names are kept */
    void reset()
    {
        id = -1;
        racks = 0;
        unknown18 = 0;
        nodeCapacity = 1;
        for (u32 i = 0; i < 2; ++i) {
            BussFxSlot00ebff80 &slot = slots[i];
            slot.clearName0();
            slot.rackNames = 0;
            slot.rackNameCapacity = 0;
            slot.rackNameCount = 0;
            slot.xfaderCount = 0;
            slot.variableCount = 0;
            slot.changed = 0;
        }
        xfaderCapacity = 0;
        variableCapacity = 0;
        block = 0;
        blockSize = 0;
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

/* derived names: a node a patch uses, 0x10 bytes: its name (0xec342b) and its index */
struct PatchNode00ec18b0 { /* derived name */
    const char *name;
    u32 index;   /* +0x8 */
    u8 unknownc; /* +0xc: 0, 1 or 2: the node's +0x19 and +0x1a (0xec2975) */
    u8 unknownd[0x3];
};

/* derived names: what FUN_00efba20 writes of a resource's buss FX patch
 * (its first 0x58 bytes zeroed first): the scope it is for and its name */
struct Patch00efba20 { /* derived name */
    u32 scope;         /* +0x0 */
    u8 unknown4[0x4];
    const char *name; /* +0x8 */
    u8 unknown10[0x8];
    u32 nodeCount; /* +0x18: how many +0x20 has (FUN_00ec18b0) */
    u8 unknown1c[0x4];
    PatchNode00ec18b0 *nodes; /* +0x20 */
    u32 rackCount;            /* +0x28: how many +0x30 has */
    u8 unknown2c[0x4];
    RackEntry00ec0170 *racks; /* +0x30 */
    u8 unknown38[0x8];
    const char *settings; /* +0x40: "name=value" pairs, 0 or empty for none */
    u32 firstVariable;    /* +0x48: the first variable's key, the others behind it (0xec32a1) */
    u32 variableCount;    /* +0x4c: against the half's xfaderCapacity (0xec1914) */
    u32 unknown50;        /* +0x50: in thousandths (0xec29f8) */
    u32 unknown54;        /* +0x54: the same (0xec2a1e) */
};

/* derived names: sndx_buss_fx.c's own functions: a slot of a half taken off
 * (leaf_00ebf620.cpp), a result reported with its line (leaf_00ec0830.cpp), the
 * runtime's hook (leaf_00ec3870.cpp) and a slot's settings set
 * (leaf_00ec3630.cpp) */
int FUN_00ec09f0(u32 half, u32 slot);                               /* derived name */
int FUN_00ec1170(int code, int, int line, const char *format, ...); /* derived name */
void FUN_00ec3870();                                                /* derived name */
void FUN_00ec3630(RecordHalf05a8df90 *half, u32 scope, u32 index,
                  const char *settings); /* derived name */

/* derived name: applies a patch to a half of the record; `handle` is the
 * half's resource (sndx_buss_fx.c) */
int FUN_00ec18b0(u32 half, const Patch00efba20 *patch, u32 handle); /* derived name */

extern "C" u64 sceKernelReadTsc();

/* derived name: the half whose racks are live (the first's before the second's)
 * stamped with the time, and the runtime's hook set to FUN_00ec3870 when that
 * half asks for it; no hook when neither half has racks */
static inline void sndxChooseHalf() /* derived name */
{
    Record05a8df90 *record = D_5a8df90;
    for (u32 i = 0; i < 2; ++i) {
        if (record->halves[i].racks) {
            record->halves[i].chosen = sceKernelReadTsc();
            /* read again behind the time's call (0xebfa5e, 0xec0bfa) */
            const bool empty = record->halves[i].racks == 0;
            void (*hook)() = record->halves[i].xfaderCapacity ? FUN_00ec3870 : 0;
            /* read ahead of the jump over the hook (0xebfa7d, 0xec0c12) */
            SndxRuntime05a8dfa0 *runtime = D_5a8dfa0;
            runtime->hook4ce8 = empty ? 0 : hook;
            return;
        }
    }
    D_5a8dfa0->hook4ce8 = 0;
}

#endif
