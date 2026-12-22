/* src/include/tlg_game_parameters01358c30.h: the tables of named parameters
 * the classes over Object016cb108 keep at +0x38 of their objects (game
 * region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_PARAMETERS01358C30_H
#define TLG_GAME_PARAMETERS01358C30_H

#include "tlg_types.h"
#include "tlg_math.h"
#include "tlg_game_name.h"
#include "tlg_sce_kernel.h"

/* derived names: a name given as a string in a static table and made once
 * at run time, on the heap: the slot holds the made name and the string
 * (the constructors' 0x70-byte entries hold one at +0x10, `mov [r15-0x8],
 * r14` at 0xad8e2a; FUN_01358c30's 0x58-byte entries three) */
struct NameSlot01358c30 { /* derived name */

    /* the name made new from the string (leaf_01358c30.cpp) */
    void bind(); /* derived name */

    /* the made name deleted and the slot emptied (0x13593c0: the name
     * released and its block deleted behind the null test, `mov qword
     * [r13], 0` on both paths) */
    void unbind() /* derived name */
    {
        delete name;
        name = 0;
    }

    Name *name;         /* +0x0 */
    const char *string; /* +0x8 */
};

/* derived names: one entry of the table at +0x30, 0x58 bytes (`add r12,
 * 0x58` at 0x1358d4e), its three names at +0x8, +0x20 and +0x30 */
struct Parameter01358c30 { /* derived name */
    u8 unknown0[0x8];
    NameSlot01358c30 first; /* +0x8 */
    u8 unknown18[0x8];
    NameSlot01358c30 second; /* +0x20 */
    NameSlot01358c30 third;  /* +0x30 */
    u8 unknown40[0x18];
};

/* derived names: the value an entry's parameter is compared with, 0x30
 * bytes, one member for each kind the entries' descriptions name (Vector4,
 * F32, S32, Bool): an entry of kind F32 keeps its value at +0x20 (1.0f and
 * 0.5f, FUN_005b2010), one of kind S32 at +0x24 (FUN_0057c6a0). The four
 * lanes at +0x10 are a copy of the unit's VECTOR_W in every entry. The
 * constructors (no value; an S32, an F32, a Bool) are in
 * tlg_game_value016cb108.h, which sees that constant. */
struct Value016cb108 { /* derived name */
    Value016cb108();
    Value016cb108(int value);
    Value016cb108(float value);
    Value016cb108(bool value);

    Float4A vector;   /* +0x0 */
    Float4A rotation; /* +0x10 */
    float f32;        /* +0x20 */
    int s32;          /* +0x24 */
    int boolean;      /* +0x28: a word (`mov dword [0x57fb8e8], 0`) */
};

/* derived names: the kinds an entry's +0x4 holds, as the descriptions'
 * suffixes name them (FUN_005b2010, FUN_0057c6a0) */
enum ValueKind016cb108 /* derived name */
{
    VALUE_VECTOR4 = 0, /* derived name */
    VALUE_F32 = 2,     /* derived name */
    VALUE_S32 = 3,     /* derived name */
    VALUE_BOOL = 4     /* derived name */
};

/* derived names: where an entry's parameter is: a member of the object, by
 * its offset ("var: ..."), or another one's by its name ("sif: ...") */
enum ValueSource016cb108 /* derived name */
{
    SOURCE_VARIABLE = 0, /* derived name */
    SOURCE_INTERFACE = 1 /* derived name */
};

/* derived names: one entry of a name table, 0x70 bytes (`add r15, 0x70`
 * at 0xad8e2e), its name at +0x10 */
struct NameEntry016cb108 {      /* derived name */
    int unknown0;               /* +0x0: zero in every entry read */
    ValueKind016cb108 kind;     /* +0x4 */
    ValueSource016cb108 source; /* +0x8 */
    NameSlot01358c30 slot;      /* +0x10 */
    int offset;                 /* +0x20: of the member in the object */
    Value016cb108 value;        /* +0x30 */
    const char *description;    /* +0x60 */
};

/* derived names: a name table and its count, 0x10 bytes (`add r15, 0x10`
 * at 0x135940e) */
struct NameTable016cb108 {      /* derived name */
    NameEntry016cb108 *entries; /* +0x0 */
    int count;                  /* +0x8 */
};

/* derived names: a kernel event flag held by its handle and deleted with
 * its holder (0x135951e: `mov rdi, [r14]; test rdi, rdi; je; call
 * sceKernelDeleteEventFlag` before the holder's operator delete) */
struct EventFlag01358c30 { /* derived name */

    ~EventFlag01358c30()
    {
        if (handle)
            sceKernelDeleteEventFlag(handle);
    }

    SceKernelEventFlag handle; /* +0x0 */
};

/* derived names: the tables an object over Object016cb108 keeps at +0x38 of
 * it: FUN_00ad8d30 stores the kind 5 at +0x18, the two name tables at
 * 0x17ac700 with their count at +0x20 and +0x28, the table at 0x582d4c0 at
 * +0x30 with the count 1 at +0x38 (`mov [rbx+0x68], rdx; mov dword
 * [rbx+0x70], 1`), FUN_0057c270 3, seven tables at 0x17a82b0 and the table
 * at 0x57fb6f0. The base's constructor zeroes only +0x0..+0x14. */
struct Parameters01358c30 { /* derived name */

    Parameters01358c30() : event0(0), event8(0), unknown10(0) {}

    /* the two event flags deleted when the word at +0x10 is set
     * (0x135950b to 0x1359561) */
    ~Parameters01358c30()
    {
        if (unknown10) {
            delete event0;
            event0 = 0;
            delete event8;
            event8 = 0;
        }
    }

    void bindNames(); /* FUN_01358c30 */

    /* each entry's three names deleted, the table and its count read once
     * as bindNames() reads them (0x1359418: `mov r14d, [rax+0x70]` and `mov
     * rbx, [rax+0x68]` before the loop, the count counted down) */
    void unbindNames() /* derived name */
    {
        const int count = count38;
        Parameter01358c30 *entries = entries30;
        for (int i = 0; i < count; ++i) {
            Parameter01358c30 &entry = entries[i];
            entry.first.unbind();
            entry.second.unbind();
            entry.third.unbind();
        }
    }

    EventFlag01358c30 *event0; /* +0x0: zero */
    EventFlag01358c30 *event8; /* +0x8: zero */
    int unknown10;             /* +0x10: zero; set, the destructor deletes the two */
    u8 unknown14[0x4];
    int kind18;                   /* +0x18 */
    NameTable016cb108 *tables;    /* +0x20 */
    int tableCount;               /* +0x28 */
    Parameter01358c30 *entries30; /* +0x30 */
    int count38;                  /* +0x38 */
};

#endif
