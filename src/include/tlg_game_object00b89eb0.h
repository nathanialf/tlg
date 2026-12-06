/* src/include/tlg_game_object00b89eb0.h: the class whose vtable is at
 * 0x16b7128 and the set of slots it is made for (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT00B89EB0_H
#define TLG_GAME_OBJECT00B89EB0_H

#include "tlg_types.h"
#include "tlg_game_array.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object016b7108.h"
#include "tlg_game_object016b7670.h"

class JsDeviceContext;
class Object00b89eb0;

/* derived names: one of the set's three parts (+0x48 to +0x58): a slot of
 * the game's slot class (the object made for it at +0x38, read by
 * FUN_00b8a310, which hands a part and an array element to FUN_00b89d00 as
 * one type) with its flags at +0x68 (FUN_00b8a230 sets bit 30) */
struct Part00b8a230 : Slot05938c40_38 { /* derived name */
    u8 unknown40[0x28];
    unsigned flags; /* +0x68 */
};

/* derived names: a set of slots: the Object00b89eb0 made for it at +0x38
 * (FUN_00bd7a00 and its siblings make one when there is none), three parts
 * (the first always there) and an array of the game's slots (+0x60), the
 * game's default slot among them standing for none */
struct Object00b8a230 { /* derived name */

    /* the element at an index, null past the end */
    Slot05938c40_38 *element(unsigned index) const /* derived name */
    {
        return index < unknown60.size() ? unknown60.at(index) : 0;
    }

    u8 unknown0[0x38];
    Object00b89eb0 *unknown38; /* +0x38 */
    u8 unknown40[0x8];
    Part00b8a230 *unknown48;                    /* +0x48 */
    Part00b8a230 *unknown50;                    /* +0x50 */
    Part00b8a230 *unknown58;                    /* +0x58 */
    Array05943280<Slot05938c40_38 *> unknown60; /* +0x60 */
};

/* derived names: the class whose vtable is at 0x16b7128
 * (config/vtables.derived.base.txt; 0x28 bytes, made by FUN_00bd7a00,
 * FUN_00bd5710 and FUN_00bd7b40 with the vptr stored and +0x20 cleared after
 * the base's constructor, and by FUN_005330f0, FUN_00815930, FUN_0081e8d0
 * and FUN_00b91cc0), over Object016b7670, holding a set of slots at +0x20
 * (FUN_00b89f00 fills it from a source set). Its complete destructor
 * (0xb89eb0, leaf_00b89eb0.cpp, the key function) clears the pointer. */
class Object00b89eb0 : public Object016b7670 /* derived name */
{
  public:
    Object00b89eb0() : unknown20(0) {}

    virtual ~Object00b89eb0();

    /* FUN_00b8a310 (leaf_00b8a310.cpp) */
    void FUN_00b8a310(JsDeviceContext *context, Object00b8a230 *source, int unknown3);

    Object00b8a230 *unknown20; /* +0x20 */
};

#endif
