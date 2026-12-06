/* src/include/tlg_game_object016aecc8.h: the class whose vtable is at 0x16aecc8
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016AECC8_H
#define TLG_GAME_OBJECT016AECC8_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object0082f900.h"

/* derived names: the class whose vtable is at 0x16aecc8
 * (config/vtables.derived.base.txt, stored by FUN_0083cf60 FUN_01370850), 0xa0 bytes
 * (`mov edi, 0xa0` before operator new in its creator FUN_0083ce00),
 * derived from Object0082f900 (tlg_game_object0082f900.h: the constructor
 * holds that class's in line, the fields +0x28 to +0x40 and the mark at
 * +0x16, as FUN_0082f780 does). Its fields are traced where the constructor
 * (leaf_0083cf60.cpp) sets them and the destructor 0x1370850 (leaf_01370840.cpp)
 * tears them down: an array of counted references at +0x50, a counted
 * reference another thread may replace at +0x68, an array of names at
 * +0x70 and an array of 4-byte values at +0x88. */
class Object016aecc8 : public Object0082f900 /* derived name */
{
  public:
    Object016aecc8(const Name &name); /* 0x83cf60, its row named after it (D15) */
    virtual ~Object016aecc8();

  private:
    /* the arrays emptied, the reference dropped and the two ints cleared
     * (held in line by the constructor, 0x83d068 to 0x83d2b5) */
    void reset() /* derived name */
    {
        unknown48 = 0;
        references50.clear();
        held68.clear();
        unknown4c = 0;
        names70.clear(0);
        values88.clear();
    }

    int unknown48;                                           /* +0x48 */
    int unknown4c;                                           /* +0x4c */
    Array01343a80<Ref00503fb0<Object016b9108>> references50; /* +0x50 */
    AtomicRef0045c470<Object016b9108> held68;                /* +0x68 */
    Array01343a80<Name> names70;                             /* +0x70 */
    Array01343a80<int> values88;                             /* +0x88 */
};

#endif
