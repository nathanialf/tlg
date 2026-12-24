/* src/include/tlg_game_object016c7810.h: the entry class whose vtable is at
 * 0x16c78d0 (game region; docs/TARGETS.md). Every name here is derived. Its
 * destructors are in leaf_006e1870.cpp. */
#ifndef TLG_GAME_OBJECT016C7810_H
#define TLG_GAME_OBJECT016C7810_H

#include "tlg_game_creation.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_types.h"

/* derived names: an entry held by two lists of its owner
 * (tlg_game_owner006e1870.h), keeping its place in each (-1 when it is in
 * none): at +0x38 and +0x3c (FUN_007b2350); the other entry class of the
 * owners' lists is ControllerExt (tlg_game_charactercontrollerext.h).
 * The class is the registered SensorExt (the type at 0x5819100: 0x50 bytes,
 * parent EntityExt, its field at +0x34 "sensorName"; FUN_007b1760 registers
 * it). EntityExt is Object01343880: slots 5 to 8 of this vtable are its
 * (0x58a0, 0x1343880 and the empty body 0x1af750 twice) and the creator
 * FUN_004233f0 stores its +0x28 and +0x30 before this class's vptr
 * (0x42350c, 0x423514). Slots 9, 10 and 11 hold 0 in the file, pure, and
 * the two derived classes (0x16a98a8, 0x16ac670) define them. The owner's
 * tick (FUN_007b23f0) calls slot 11 with the game's rate on each entry of
 * the first list whose flags at +0x48 have bit 1 clear. */
class Object016c78d0 : public Object01343880 /* derived name */
{
  public:
    /* inlined in the creator FUN_004233f0 (0x4234f8 to 0x423546): EntityExt's
     * constructor, the vptr, the name null and both places -1 (one 16-byte
     * store from 0x152cd40), the words after them cleared, then the entry
     * put in its owner's lists (defined with the owner,
     * tlg_game_owner006e1870.h) */
    inline Object016c78d0(const Name &name);
    virtual ~Object016c78d0();

    virtual void slot9() = 0;            /* derived name */
    virtual void slot10() = 0;           /* derived name */
    virtual void slot11(float rate) = 0; /* derived name */

    Name sensorName; /* +0x34: "sensorName" */
    int index38;     /* +0x38 */
    int index3c;     /* +0x3c */

  private:
    int unknown40; /* +0x40: 0 from the constructor */
    int unknown44; /* +0x44: 0 from the constructor */

  public:
    u32 flags48; /* +0x48: bit 1 set keeps the owner's tick from the entry (`test byte [r14+0x48], 2` at 0x7b26b0) */

    /* +0x4c: taken and given back by a script function (FUN_004291a0,
     * 0x42927e to 0x4294a0), by slot 12 of 0x16a98a8 (`lock cmpxchg
     * [rdi+0x4c]` at 0x4290b7) and by its slots 10 and 11 (0x427fe2,
     * 0x4282d9); free from the constructor (derived name) */
    Lock059458a4 lock4c;
};

static_assert(sizeof(Object016c78d0) == 0x50, "SensorExt is registered with 0x50 bytes");

#endif
