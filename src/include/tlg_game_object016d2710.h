/* src/include/tlg_game_object016d2710.h: the class whose vtable is at
 * 0x16d2710 (game region; docs/TARGETS.md). Every name here is derived
 * but the registered ones. */
#ifndef TLG_GAME_OBJECT016D2710_H
#define TLG_GAME_OBJECT016D2710_H

#include "tlg_game_object016b9108.h"
#include "tlg_game_object0134f620.h"

/* derived names: the class whose vtable is at 0x16d2710
 * (config/vtables.derived.base.txt, stored by FUN_00d7c6b0 FUN_013bb7c0 FUN_013bb860), derived from
 * Object016b9108: its slots 2 to 4 are the base's. Its own fields
 * from +0x24 are traced only where its destructor FUN_013bb7c0 tears them down
 * (the record at +0x28); the rest are not traced. */
class Object016d2710 : public Object016b9108 /* derived name */
{
  public:
    Object016d2710(const Name &name); /* FUN_00d7c6b0, not written */
    virtual ~Object016d2710();

    u8 unknown24[0x4];
    /* +0x28: registered "SwingParam" (kind 12, 10000); torn down by the destructor (`lea rdi, [rbx+0x28]; call 0x134f620`) */
    Object0134f620 record28;

  private:
    float length;               /* +0x40: registered "length" (kind 4) */
    float influencePlusMin[3];  /* +0x44: registered "InfluencePlusMin" (kind 6) */
    float influenceMinusMin[3]; /* +0x50: registered "InfluenceMinusMin" (kind 6) */
    float influencePlusMax[3];  /* +0x5c: registered "InfluencePlusMax" (kind 6) */
    float influenceMinusMax[3]; /* +0x68: registered "InfluenceMinusMax" (kind 6) */
};

#endif
