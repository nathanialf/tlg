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

/* derived names: the counted object at +0x20 (Object016cc6c0's) that
 * FUN_00b3d280 hands to FUN_00952eb0 (the counted references of its lists
 * from +0x38 released, their nodes put on the free list at +0x2040) */
struct Object00952eb0 : Counted00c14bc0 { /* derived name */
};

void FUN_00952eb0(Object00952eb0 *pool);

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
      public Object016c7d80
{
  public:
    virtual ~Object013752a0();

    int FUN_01376350() const;
    int FUN_01376380() const;
    void FUN_00b3d280(); /* slot 4 and slot 1 of the base at +0x38, in both vtables */

    u8 unknown130[0x254 - 0x130];
    int unknown254; /* returned by FUN_01376380 */
    u8 unknown258[0x2e8 - 0x258];
    Array002e2940<u32> array2e8; /* +0x2e8: element type not traced (its block given back alone) */
    u8 unknown300[0x380 - 0x300];
    int unknown380; /* tested by FUN_01376350 */
    u8 unknown384[0xc];

  protected:
    Object0134f620 array390; /* +0x390 */
    u8 unknown3a8[0x408 - 0x3a8];
    int unknown408; /* +0x408: tested by FUN_01376230 after its 32-byte store there */
    u8 unknown40c[0x440 - 0x40c];
    /* 0x440 bytes (FUN_009232e0's `mov edi, 0x440` before operator new, for
     * the class below, which adds no member): the thunk 0xb3d2d0 addresses
     * its 16-byte clear from the adjusted object, which needs this class's
     * end at +0x440 and the scalar at its size - 0x38 (cookbook 14900) */
};

/* The class whose vtable is at 0x16cc478 (config/vtables.derived.base.txt),
 * over the one above: slots 3 and 6 overridden (FUN_01375860,
 * FUN_01376230), slots 9 to 15 its own. Its destructor (FUN_013755d0, the
 * deleting one FUN_01375710) is its key function. */
class Object016cc478 : public Object013752a0 /* derived name */
{
  public:
    virtual ~Object016cc478();
    int slot0(); /* slot 3, FUN_01375860; not traced */
    /* Slot 6, FUN_01376230. */
    void FUN_01376230();
    /* Slot 9, FUN_01376390 (the base at +0x28's thunk 0x1374750 calls it
     * and returns 1). */
    virtual void slot9(); /* derived name; not traced */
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

#endif
