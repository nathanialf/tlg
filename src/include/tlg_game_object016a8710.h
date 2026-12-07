/* src/include/tlg_game_object016a8710.h: the class whose vtable is at 0x16a8710
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016A8710_H
#define TLG_GAME_OBJECT016A8710_H

#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object0134f620.h"
#include "tlg_game_object016b9108.h"

/* derived names: the class whose vtable is at 0x16a8710
 * (config/vtables.derived.base.txt, stored by FUN_00343430 FUN_00343820),
 * derived from Object016b9108: its destructor FUN_00343820 ends with that
 * class's (the vtable 0x16b9108 stored, the Names at +0x10 and +0xc
 * released). Its members are traced only where the destructor releases
 * them: four counted references from +0x78 and an array of Names at +0x98 (the loop over `[r12+rbx*4]` with the count at +0xa0, its block released after it).
 * The creator FUN_003432d0 allocates 0xb0 bytes (`mov edi, 0xb0` before operator new).
 * The fields before them are typed from the constructor's stores
 * (FUN_00343430): six pairs of -1 and 1.0 from +0x24, then words and two
 * floats (0.2 at +0x58, 8.5 at +0x68). */
struct Pair00343430 { /* derived name */

    Pair00343430() : index(-1), weight(1.0f) {}

    Pair00343430(int index, float weight) : index(index), weight(weight) {}

    int index;    /* +0x0: -1 */
    float weight; /* +0x4: 1.0 */
};

class Object016a8710 : public Object016b9108 /* derived name */
{
  public:
    Object016a8710(const Name &name); /* FUN_00343430, its row named after it (D15) */
    virtual ~Object016a8710();

  private:
    Pair00343430 pairs24[6]; /* +0x24 */
    int unknown54;           /* +0x54 */
    float unknown58;         /* +0x58: 0.2 */
    int unknown5c;           /* +0x5c */
    int unknown60;           /* +0x60 */
    int unknown64;           /* +0x64 */
    float unknown68;         /* +0x68: 8.5 */
    int unknown6c;           /* +0x6c */
    int unknown70;           /* +0x70 */
    u8 padding74[0x4];
    AtomicRef0045c470<Object016b9108> held78; /* +0x78: a counted reference */
    AtomicRef0045c470<Object016b9108> held80; /* +0x80: a counted reference */
    AtomicRef0045c470<Object016b9108> held88; /* +0x88: a counted reference */
    AtomicRef0045c470<Object016b9108> held90; /* +0x90: a counted reference */
    Array01343a80<Name>
        names98; /* +0x98: an array of Names (its lock word at +0xac cleared by the constructor) */
};

#endif
