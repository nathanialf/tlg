/* src/include/tlg_game_object0092cba0.h: the object FUN_0092cba0 sets a
 * counted reference of (game region; docs/TARGETS.md). Every name here is
 * derived. */
#ifndef TLG_GAME_OBJECT0092CBA0_H
#define TLG_GAME_OBJECT0092CBA0_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_matrix01343890.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"

/* derived names: the object set: a class of its own over the counted one
 * (the pointer is converted before the exchange: AtomicRef0045c470's set) */
class Value0092cba0 : public Object016b9108 /* derived name */
{
  public:
    u8 unknown24[0x4];
    int unknown28; /* +0x28: the key of the soldiers' lists (0x43fd55, 0xac8cf7) */
};

/* derived names: a scene node of the type at 0x5820840 (FUN_00202f60 makes
 * one and calls its slot 27 with nothing else; FUN_0043bdc0 makes one, names
 * it at +0x210 and hands it to FUN_00c55dd0 as a child of a joint, then calls
 * its slot 10; slot 14 takes a value, leaf_0045ccb0.cpp's Node0045ccb0) with
 * the counted reference at +0x260 FUN_0092cba0 sets. The class's vtable and
 * its other fields are not traced. */
class Object0092cba0 : public Object016b85e0 /* derived name */
{
  public:
    virtual void slot10();          /* derived name; not traced */
    virtual void slot11();          /* derived name; not traced */
    virtual void slot12();          /* derived name; not traced */
    virtual void slot13();          /* derived name; not traced */
    virtual void slot14(int value); /* derived name; not traced */
    virtual void slot15();          /* derived name; not traced */
    virtual void slot16();          /* derived name; not traced */
    virtual void slot17();          /* derived name; not traced */
    virtual void slot18();          /* derived name; not traced */
    virtual void slot19();          /* derived name; not traced */
    virtual void slot20();          /* derived name; not traced */
    virtual void slot21();          /* derived name; not traced */
    virtual void slot22();          /* derived name; not traced */
    virtual void slot23();          /* derived name; not traced */
    virtual void slot24();          /* derived name; not traced */
    virtual void slot25();          /* derived name; not traced */
    virtual void slot26();          /* derived name; not traced */
    virtual void slot27();          /* derived name; not traced */

    u8 unknown238[0x28];
    AtomicRef0045c470<Object016b9108> unknown260; /* +0x260 */
    /* +0x277 to +0x430: what FUN_01375860 sets on each copy it makes of one
     * (the flags as FUN_0092c9d0 sets them on its copy) */
    u8 unknown268[0x277 - 0x268];
    u8 flags277; /* +0x277 */
    u8 unknown278[0x8];
    u8 flags280; /* +0x280 */
    u8 unknown281[0x3a0 - 0x281];
    int unknown3a0; /* +0x3a0 */
    u8 unknown3a4[0x3f0 - 0x3a4];
    Matrix01343890 transform3f0; /* +0x3f0: copied whole (two `vmovups ymm`) */
    int unknown430;              /* +0x430 */
};

void FUN_0092cba0(Object0092cba0 *self, Value0092cba0 *value); /* derived name */

/* the emptying of an array of them to a given size, compiled out of line
 * once (leaf_013760c0.cpp, FUN_013760c0) and called by its two users */
extern template void RefArray0134f620<Object0092cba0>::setSize(unsigned);

#endif
