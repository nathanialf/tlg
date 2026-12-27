/* src/include/tlg_game_object016b1aa0.h: the class whose vtable is at
 * 0x16b1aa0 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B1AA0_H
#define TLG_GAME_OBJECT016B1AA0_H

#include "tlg_types.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_counted00d47fc0.h"
#include "tlg_game_entry00a00720.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_record009fa810.h"
#include "tlg_game_record01388120.h"

/* derived names: the class whose vtable is at 0x16b1aa0
 * (config/vtables.derived.base.txt, stored by FUN_001bd010, which allocates
 * 0xb8 bytes, and by its destructor FUN_009f8e00): a counted object that is
 * not of the root class (the count at +0x8 cleared before the vptr store
 * at 0x1d626a; slot 2 of the vtable the counted base's release, 0x69a0)
 * holding seven arrays, each with its lock cleared by the creator. The
 * destructor is the class's key function (leaf_009f8e00.cpp), so that unit
 * emits the vtable and the destructors. */
class Object016b1aa0 : public Counted00c14bc0 /* derived name */
{
  public:
    virtual ~Object016b1aa0();

    /* +0x10: the projectiles held, under the array's own lock (+0x24): FUN_009ff4d0 lists them */
    Array01343a80<Record01388120> records10;

  private:
    /* an element of the array at +0x58: 16 bytes (`shl rcx, 4`), its name
     * first */
    struct Named {        /* derived name */
        Name name;        /* +0x0 */
        u8 unknown4[0xc]; /* not traced */
    };

    /* the elements of the arrays at +0x88 and +0xa0: 16 bytes (`shl rax,
     * 4`), their reference second (`[rcx + rax + 8]`); two classes, since
     * the base holds each array's destructor in line (one class would give
     * one out-of-line destructor called twice) */
    struct Entry88 {                             /* derived name */
        u8 unknown0[0x8];                        /* not traced */
        AtomicRef0045c470<Object016b9108> held8; /* +0x8 */
    };

    struct EntryA0 {                             /* derived name */
        u8 unknown0[0x8];                        /* not traced */
        AtomicRef0045c470<Object016b9108> held8; /* +0x8 */
    };

    Array01343a80<u32> unknown28; /* +0x28: elements not traced */

  public:
    /* +0x40: the projectiles to attach: the physics' member at +0x18 is handed to FUN_009fa810
     * (0xa159e3), which appends to the array at its +0x40. The lock behind the array's fields is
     * made free with the object (0x1d630c: `mov dword [r14+0x54], 0`) */
    Array01343a80<Record009fa810> records40;

  private:
    Array01343a80<Named> named58;                            /* +0x58 */
    Array01343a80<AtomicRef0045c470<Object016b9108>> held70; /* +0x70 */
    Array01343a80<Entry88> entries88;                        /* +0x88 */
    Array01343a80<EntryA0> entriesa0;                        /* +0xa0 */
};

/* derived name: an object held by the reference at 0x5823c28 (defined by
 * the unit of FUN_00a00440, which registers its destructor); flagged with
 * bit 7 of +0x24 by Object016b1aa0's destructor before it is emptied */
extern AtomicRef0045c470<Source00d47a90> D_5823c28;

/* derived name: the record appended when both its pointers are set
 * (leaf_009fa810.cpp) */
void FUN_009fa810(Object016b1aa0 *self, const Record009fa810 &record);

/* derived name: the projectiles listed (leaf_009ff4d0.cpp) */
void FUN_009ff4d0(Object016b1aa0 *projectiles, Array01343a80<Projectile00a14760 *> *list);

#endif
