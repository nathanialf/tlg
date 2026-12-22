/* The classes whose vtables are at 0x16cc5b8 and 0x16cc478, built on
 * Object016c7d80 (tlg_game_object016c7d80.h). All names derived. */
#ifndef TLG_GAME_OBJECT013752A0_H
#define TLG_GAME_OBJECT013752A0_H

#include "tlg_types.h"
#include "tlg_game_multibase.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object0134f620.h"
#include "tlg_game_object0137bcf0.h"
#include "tlg_game_object016c7d80.h"
#include "tlg_game_holder009530f0.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_matrix01343890.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object0092cba0.h"

/* derived names: two words FUN_01376390 hands to the view as one 8-byte
 * value (`mov rcx, [r13+0x3b4]`, `mov [rax+0x560], rcx`) */
struct Pair01376390 { /* derived name */
    u32 unknown0;     /* +0x0 */
    u32 unknown4;     /* +0x4 */
};

/* derived names: eight words FUN_01376230 copies as one (`vmovups ymm0,
 * [rax+0x40]`), the first tested */
struct Settings01376230 { /* derived name */
    int unknown0;         /* +0x0 */
    u32 unknown4[7];      /* +0x4 */
};

/* derived names: what the node below holds at +0x260; FUN_01375860 tests
 * its int at +0x64 against 1 */
struct Value01375860 { /* derived name */
    u8 unknown0[0x64];
    int unknown64; /* +0x64 */
};

/* derived names: the node the object belongs to (its +0x358): FUN_01375860
 * sets its words at +0x330 and +0x334, reads its +0x260, copies its
 * transform at +0x3b0 into each copy it makes and hangs the copies under it
 * (FUN_00c55dd0) */
class Node01375860 : public Object016b85e0 /* derived name */
{
  public:
    u8 unknown238[0x260 - 0x238];
    Value01375860 *unknown260; /* +0x260 */
    u8 unknown268[0x330 - 0x268];
    int unknown330; /* +0x330 */
    int unknown334; /* +0x334 */
    u8 unknown338[0x3b0 - 0x338];
    Matrix01343890 transform3b0; /* +0x3b0 */
};

/* The class whose vtable is at 0x16cc5b8 (config/vtables.derived.base.txt's
 * Object016cc5b8; stored by FUN_009232e0 and by its destructor 0x13752a0,
 * whose row names it, D15: the class is named for the row until the row
 * is). Its destructor's order gives the bases: its own members (the array
 * at +0x390, each reference taken out by compare-and-swap, 0x1375360, then
 * `call 0x134f620`; the block at +0x2e8 released in line), then
 * Object016c7d80's body in line with its vptrs (0x16c7d90), then 0x137be20,
 * then `add r15, 0xa0; jmp 0x137bcf0`: the dynamic base Object016c7d80 is
 * the primary at +0x0, the record Object0137bcf0 follows it at +0xa0, and
 * the bases are destroyed in the reverse of their declaration. Primary
 * slots: Object016c7d80's 0 to 6 (3 FUN_01375590, 6 pure), 7 and 8 the
 * overriders of the base at +0x30's last two. */
class Object013752a0 /* derived name */
    : public Object0137bcf0,
      public Params016b0c50,
      public Object016c7d80
{
  public:
    virtual ~Object013752a0();

    int FUN_01376350() const;
    int FUN_01376380() const;
    void setPlace(Object016b9108 *place); /* derived name: leaf_013752a0.cpp */
    void FUN_00b3d280(); /* slot 4 and slot 1 of the base at +0x38, in both vtables */

    /* +0x130 to +0x154: the record's ripple floats and its wait (+0x90 to
     * +0xb4 of Object0137bcf0); +0x154 to +0x2e8 the parameters
     * (Params016b0c50: normalAngle and normalAngleRange at +0x1fc and +0x200
     * tested against 0 by FUN_01376390, textureFilter at +0x254 returned by
     * FUN_01376380, waterHitCheck +0x258, depthTes +0x260) */
    Array002e2940<u32> array2e8; /* +0x2e8: element type not traced (its block given back alone) */
    u8 unknown300[0x340 - 0x300];
    int unknown340; /* +0x340 */
    int unknown344; /* +0x344 */
    int unknown348; /* +0x348 */
    int unknown34c; /* +0x34c */
    u8 unknown350[0x358 - 0x350];
    Node01375860 *node;       /* +0x358: derived name */
    Context01375860 *context; /* +0x360: derived name; FUN_01375860's argument */
    u8 unknown368[0x380 - 0x368];
    int unknown380; /* tested by FUN_01376350 */
    int unknown384; /* +0x384: FUN_01376390 hands the floats at +0x130 on when set */
    int unknown388; /* +0x388 */
    u8 unknown38c[0x4];

  protected:
    RefArray0134f620<Object0092cba0>
        array390; /* +0x390: its lock at +0x3a4 (stored free at 0x9239e7) */
    u8 unknown3a8[0x3b0 - 0x3a8];
    u32 unknown3b0;          /* +0x3b0: handed to the view by FUN_01376390 */
    Pair01376390 unknown3b4; /* +0x3b4: with it */
    u8 unknown3bc[0x400 - 0x3bc];
    float unknown400; /* +0x400: from +0x150 (FUN_01375860), counted down by FUN_01376650 */
    u32 unknown404; /* +0x404: the buffers' flags (FUN_01376390); FUN_01376230 sets bits 0 and 2 */
    /* +0x408: the place's settings, copied whole by FUN_01376230 and its
     * first word tested after the 32-byte store */
    Settings01376230 settings408;
    int unknown428; /* +0x428: the place's +0x60 (FUN_01376230) */
    int unknown42c; /* +0x42c: whether the settings' first word is set */
    int unknown430; /* +0x430: the mode's +0x58 (FUN_01376230) */
    u8 unknown434[0x440 - 0x434];
    /* 0x440 bytes (FUN_009232e0's `mov edi, 0x440` before operator new, for
     * the class below, which adds no member): the thunk 0xb3d2d0 addresses
     * its 16-byte clear from the adjusted object, which needs this class's
     * end at +0x440 and the scalar at its size - 0x38 (cookbook 14900) */
};

/* The class whose vtable is at 0x16cc478 (config/vtables.derived.base.txt),
 * over the one above: slots 3 and 6 overridden (FUN_01375860,
 * FUN_01376230), slots 9 to 15 its own. Its destructor (FUN_013755d0; the
 * deleting one, FUN_01375710, holds the whole of it) is inline: slot 3 is
 * its key function, whose file emits both and the vtable. */
class Object016cc478 : public Object013752a0 /* derived name */
{
  public:
    inline virtual ~Object016cc478();
    int slot0(Context01375860 *context); /* slot 3, FUN_01375860 */
    /* Slot 6, FUN_01376230. */
    void FUN_01376230();
    /* Slot 9, FUN_01376390: the overrider of the base at +0x28's one slot
     * (its thunk 0x1374750 calls it and returns 1, the constant folded). */
    int FUN_01376390(Context01376390 *context);
    /* Slots 10 to 12: the overriders of the base at +0x30's first three. */
    void FUN_01376650();
    int FUN_0137b9e0() const;
    int FUN_0137b9f0() const;
    /* Slot 13, FUN_0137ba00: the overrider of Object016cc450's slot 0 (the
     * base at +0x10, its thunk 0x1374700). */
    int FUN_0137ba60();
    /* Slots 14 and 15: FUN_0137c160, FUN_0137c170. */
    virtual void slot14(); /* derived name; not traced */
    virtual void slot15(); /* derived name; not traced */
};

/* derived name: when the array at +0x390 holds any, its references are
 * dropped, first to last, and the count cleared (an empty array's count is
 * not stored: `cmp dword [r14+0x398], 0; je 0x13756fa`, past the store);
 * then the base's destructor 0x13752a0 runs as a tail call */
inline Object016cc478::~Object016cc478()
{
    if (array390.size())
        array390.removeAll();
}

#endif
