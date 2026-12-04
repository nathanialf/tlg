/* src/include/tlg_game_object016c7368.h: the class whose vtable is at 0x16c7368
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016C7368_H
#define TLG_GAME_OBJECT016C7368_H

#include "tlg_game_array.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"

/* derived names: the class whose vtable is at 0x16c7368
 * (config/vtables.derived.base.txt, stored by FUN_0029b9c0 FUN_002e6de0 FUN_002e9ef0 and 40 more), 0x3b0 bytes
 * (`mov edi, 0x3b0` before operator new in its creator FUN_00297ae0),
 * derived from Object016b9108 (its creator leaves the type's record for
 * that constructor); the classes between are not traced. Its constructor
 * FUN_0029b9c0 is not written; the fields below are traced from the
 * script functions that read them (leaf_002a1b60.cpp). */
class Object016c7368 : public Object016b9108 /* derived name */
{
  public:
    Object016c7368(const Name &name); /* FUN_0029b9c0 */
    virtual ~Object016c7368();

  private:
    u8 unknown24[0x4c];

  public:
    float step70; /* +0x70: the time of one level of the second track (FUN_002a1b60) */
    u8 unknown74[0x4];
    float step78; /* +0x78: the time of one level of the first track (FUN_002a2030) */
    u8 unknown7c[0x4];
    int flags80; /* +0x80: bit 3 tested by FUN_002a1b60 */
    u8 unknown84[0x8c];
    int unknown110; /* +0x110: FUN_002a1b60 answers nothing while it is 0 */
    u8 unknown114[0xac];
    /* +0x1c0 and +0x1d8: two tracks of levels, one per step (FUN_002a2030,
     * FUN_002a1b60); indexed through at(int) under an unsigned counter
     * (`movsxd` at 0x2a21c0 and 0x2a1d6e) */
    Array05943280<float> levels1c0;
    Array05943280<float> levels1d8;

  private:
    u8 unknown1f0[0x1c0];
};

#endif
