/* src/include/tlg_game_object016b6138.h: the holder of the floating bodies,
 * at +0x20 of the physics' holder (tlg_game_object016b1bf0.h) (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B6138_H
#define TLG_GAME_OBJECT016B6138_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b6d10.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_requests0139b6b0.h"

extern const char D_15ad598[56];

/* derived names: the class whose vtable is at 0x16b6138
 * (config/vtables.derived.base.txt, stored by its constructor, inlined in
 * its creator FUN_00b45e50). Its complete destructor stores the vtable,
 * runs the class's FUN_00b45f80 on the object, then 0x139b6b0 on its member
 * at +0x28 and 0x134f620 on the one at +0x10 (each an array of
 * tlg_game_object0139b6b0.h, as leaf_00b45590.cpp, with the lock word after
 * it that the constructor clears, +0x24 and +0x3c), then releases its Name
 * at +0xc. It has no base. FUN_00b461f0, slot 1, is the deleting one (the
 * Name's clear dead before operator delete). The destructor is the class's
 * key function: leaf_00b45f10.cpp emits the vtable. The components at
 * +0x10 are FloatBodyExts (FUN_00a092d0 reads the fields that type
 * registers, 0xa0bb48 to 0xa0bff3); the requests to add or remove one are
 * at +0x28. */
class Object016b6138 : public Counted00c14bc0 /* derived name */
{
  public:
    Object016b6138() : name(D_15ad598, false) {}

    virtual ~Object016b6138();
    void FUN_00b45f80(); /* derived name */

    Name name;                                   /* +0xc */
    RefArray0134f620<Object016b6d10> components; /* +0x10: its lock at +0x24 (0xa0ba0c) */
    Requests0139b6b0<Object016b6d10> requests;   /* +0x28: its lock at +0x3c */
};

#endif
