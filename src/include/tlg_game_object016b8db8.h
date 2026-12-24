/* src/include/tlg_game_object016b8db8.h: the class whose vtable is at
 * 0x16b8db8 and the class over it at 0x16b9048 (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B8DB8_H
#define TLG_GAME_OBJECT016B8DB8_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_base016cbbf8.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"
#include "tlg_math.h"

/* derived names: the record the pointer at +0x38 of Object016b8db8 holds,
 * the class registered "RenderExt" (regs FUN_00d1ffc0 0xd232e5: 0x100 bytes,
 * parent EntityExt, Object01343880 here; the same class as
 * tlg_game_renderable008f3650.h's, seen from the water targets): slot 5
 * stores it, slot 8 returns the address of its field at +0x68, slot 15
 * clears it; the class at 0x16b9048 reads its int at +0x50 (slot 7) and its
 * pointers at +0x80 and +0x88 (slot 6); FUN_009522e0 its node, its int at
 * +0x30 and its flags at +0x38 (bits 0 and 8 tested together);
 * CustomWaterTarget's constructor (FUN_008ef8a0) its box's heights. Its other
 * fields are not traced. */
class Target016b8db8 : public Object01343880 /* derived name */
{
  public:
    u8 unknown34[4];
    u16 flags38; /* +0x38: registered "renderableFlags" */
    u8 unknown3a[0x50 - 0x3a];
    int unknown50; /* +0x50: registered "baseVertexIndex"; the first element Object016b9048's slot 13 copies */
    u8 unknown54[0x58 - 0x54];
    /* +0x58: registered "numVerts"; the elements Object016b9048's slot 13 copies */
    unsigned count58;
    u8 unknown5c[0x68 - 0x5c];
    /* +0x68: registered "RenderBatch"; its address returned by
     * Object016b8db8's slot 8: the array of references FUN_00d2d0e0 reads
     * there (0xd2d16b), as tlg_game_object016ba190.h has it */
    Array01343a80<AtomicRef0045c470<Object016b9108>> references68;
    void *unknown80; /* +0x80: registered "GeometryBuffer" */
    void *unknown88; /* +0x88: registered "GeometryBuffer" */
    u8 unknown90[0xc0 - 0x90];
    /* +0xc0 and +0xd0: registered "bboxMin" and "bboxMax"; the water
     * target's constructor widens their heights (FUN_008ef8a0). Four floats
     * aligned 4: the constructor's copies are eight 32-bit loads, which
     * GVN widens to 64 bits from a 16-aligned lane (an over-aligned integer
     * load, MemoryDependenceAnalysis.cpp:493) */
    Float4 bboxMin;
    Float4 bboxMax;
    u8 unknowne0[0x100 - 0xe0];

    /* the pointer at +0x88 when it is set, else the one at +0x80 */
    void *const &current() const /* derived name */
    {
        return unknown88 ? unknown88 : unknown80;
    }
};

/* derived names: the class whose vtable is at 0x16b8db8
 * (config/vtables.derived.base.txt, stored by FUN_00ca3e70), derived from
 * Object016b9108: its slots 2 to 4 are the base's, slots 5 to 15 its own
 * (slots 5, 8, 13 and 15 written in their own units, the others declared). Slots 6 and 7 are typed as
 * the class at 0x16b9048 overrides them (a pointer and an int, both const).
 * It is linked in the list of the targets (tlg_game_table00ca41c0.h) through
 * its Base016d2068 at +0x28 (0xca3ea5 clears it before the vptr). */
/* derived name: the type of Object016b8db8 ("ModifierTarget", regs FUN_00ca4420 0xca55ff:
 * 0x40 bytes) */
extern Type00503fb0 *D_5945418;

class Object016b8db8 : public Object016b9108, public Base016d2068 /* derived name */
{
  public:
    /* the object when it is set and of this class (its type D_5945418 or
     * one derived from it), else null (FUN_009522e0) */
    static Object016b8db8 *cast(Object016b9108 *object) /* derived name */
    {
        return object && object->isKindOf(D_5945418) ? static_cast<Object016b8db8 *>(object) : 0;
    }

    /* 0xca3e70, out of line (leaf_00ca40a0.cpp): the links, the vptr and
     * the record cleared, then the target put in the list of the targets */
    Object016b8db8(const Name &name);
    virtual ~Object016b8db8();
    /* derived name; FUN_00ca41a0 (leaf_00ca41a0.cpp): the record stored, 1 */
    virtual int slot5(Target016b8db8 *const *target); /* derived name */
    virtual void *slot6() const;                      /* derived name; FUN_008f08d0 */
    virtual int slot7() const;                        /* derived name; FUN_008f08f0 */
    /* derived name; FUN_01373fc0 (leaf_01373fc0.cpp): the address of the
     * record's field at +0x68 */
    virtual Array01343a80<AtomicRef0045c470<Object016b9108>> *slot8() const; /* derived name */
    virtual void slot9();  /* derived name; FUN_013abfd0, not traced */
    virtual void slot10(); /* derived name; FUN_000042d0, not traced */
    virtual void slot11(); /* derived name; FUN_000042d0, not traced */
    virtual void slot12(); /* derived name; FUN_001af750, not traced */
    /* derived name; FUN_00ca41b0 (leaf_00ca41b0.cpp): the record stored, 1 */
    virtual int slot13(Target016b8db8 *const *target); /* derived name */
    virtual void slot14();                             /* derived name; FUN_001af750, not traced */
    /* derived name; FUN_01373fd0 (leaf_01373fd0.cpp): the record cleared */
    virtual void slot15(); /* derived name */

    Target016b8db8 *unknown38; /* +0x38: stored by slot 5, cleared by slot 15 */
};

/* derived names: a counted object the class at 0x16b9048 holds at +0x40,
 * active when its ints at +0x50 and +0x30 are both set (slots 6 and 7) */
class Active016b9048 : public Object016b9108 /* derived name */
{
  public:
    u8 unknown24[0x30 - 0x24];
    int unknown30; /* +0x30 */
    u8 unknown34[0x50 - 0x34];
    int unknown50; /* +0x50 */
};

/* derived names: the class whose vtable is at 0x16b9048
 * (config/vtables.derived.base.txt, stored by FUN_00cb3170, its
 * constructor, not written), over Object016b8db8: slots 6, 7, 13 and 14
 * overridden. Slot 6 is its first virtual not defined in the class, so
 * leaf_00cb3ce0.cpp, which defines it, emits the vtable and with it the
 * inline destructor: its complete destructor 0x13ad5e0 a jump to the
 * base-object one 0x13ad610 (D45), its deleting destructor 0x13ad5f0. */
class Object016b9048 : public Object016b8db8 /* derived name */
{
  public:
    /* "WaterTarget" (regs FUN_00ca4420 0xca72eb: 0x60 bytes, parent
     * ModifierTarget), inlined in its creator FUN_00cb3170: the base's
     * constructor a call (0xca3e70), then the vptr, the references cleared
     * and the grid's size and offset from one constant (0xcb32a0:
     * 10, 10, 0, 0) */
    Object016b9048(const Name &name) : Object016b8db8(name)
    {
        gridSize[0] = 10.0f;
        gridSize[1] = 10.0f;
        gridOffset[0] = 0.0f;
        gridOffset[1] = 0.0f;
    }

    /* the base-object destructor FUN_013ad610: the body is empty; the
     * references at +0x48 and +0x40 are released in that order, then the
     * base's (Object016b8db8's empty body, Object016b9108's names) */
    virtual ~Object016b9048() {}

    /* slot 6, FUN_00cb3ce0: the pointer at +0x48 when the object at +0x40 is
     * active, else the current pointer of the record at +0x38 */
    virtual void *slot6() const;

    /* slot 7, FUN_00cb3d20: 0 when the object at +0x40 is active, else the
     * int at +0x50 of the record at +0x38 */
    virtual int slot7() const;

    /* slot 13, FUN_00cb3d40 (leaf_00cb3d40.cpp): the elements of another
     * record copied into a buffer object of its own */
    virtual int slot13(Target016b8db8 *const *target); /* derived name */
    virtual void slot14();                             /* derived name; FUN_00cb4080, not traced */

  private:
    /* whether the object at +0x40 is there with its ints at +0x50 and +0x30
     * both set (slots 6 and 7: the +0x50 one read first) */
    bool active() const /* derived name */
    {
        const Active016b9048 *object = held40.get();
        return object && object->unknown50 && object->unknown30;
    }

    Ref00503fb0<Active016b9048> held40; /* +0x40: released by the destructor */
    Ref00503fb0<Object016b9108> held48; /* +0x48: released by the destructor; returned by slot 6 */
    float gridSize[2];                  /* +0x50 (registered kind 5) */
    float gridOffset[2];                /* +0x58 (its kind not read) */
};

#endif
