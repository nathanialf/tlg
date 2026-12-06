/* src/include/tlg_game_object0096a0a0.h: the class whose vtable is at
 * 0x16b1508 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT0096A0A0_H
#define TLG_GAME_OBJECT0096A0A0_H

#include "tlg_game_multibase.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_object0134f620.h"

class Object0096a0a0;

/* derived name: the owner's references and value (+0x58, +0x48) copied into
 * the object's (+0x30, +0x48), nothing without one (leaf_0137f740.cpp) */
void FUN_0137f740(const Object0096a0a0 *self, Class137ba70 *target);

/* derived name: the reference to the owner at +0x28, a non-polymorphic base
 * after Object016cd098: FUN_0096a0a0 raises the owner's count after the
 * base's vptr stores and before the class's own (a member's initialiser
 * would come after them; cookbook 4242), and the destructor releases it
 * after the array at +0x30 and before the base's */
class Owner0096a0a0 /* derived name */
{
  public:
    explicit Owner0096a0a0(Class137ba70 *owner) : unknown28(owner) {}

  protected:
    Ref00503fb0<Class137ba70> unknown28; /* +0x28 */
};

/* derived name: the class whose vtable is at 0x16b1508
 * (config/vtables.derived.base.txt, stored by FUN_0096a0a0 and
 * FUN_0137fd40), over Object016cd098 (tlg_game_multibase.h): secondary
 * vtables at +0x10 (Object016cc450's three slots, the thunks 0x137f9d0,
 * 0x137c160 and 0x137c170) and +0x20 (one slot, the thunk 0x96a090). Slots
 * 3 and 4 override the base's pure ones (0xae6a0, 0x3ea80); slots 5 to 8
 * are the overriders of the bases at +0x20 and +0x10 in the order they are
 * declared (FUN_00969e90, FUN_0137fa20, FUN_0137fa70, FUN_0137fa80). Its
 * destructor (FUN_0137fd40) stores the three vptrs, tears the array at
 * +0x30 down and releases the reference at +0x28, then holds the base's
 * (the vptr at +0x10, the reference at +0x18). The object at +0x28 is asked
 * its slots 5 and 6 (FUN_0137fa70, FUN_0137fa20, the latter with -1):
 * Class137ba70's. */
class Object0096a0a0 : public Object016cd098, public Owner0096a0a0 /* derived name */
{
  public:
    /* FUN_0096a0a0 (Object016b1468::slot9): the bases, the empty array with
     * its lock made free (`mov dword [rbx+0x44], 0`), then the owner's
     * references copied */
    explicit Object0096a0a0(Class137ba70 *owner) : Owner0096a0a0(owner)
    {
        FUN_0137f740(this, owner);
    }

    virtual ~Object0096a0a0();
    void slot3();                      /* 0xae6a0; not traced */
    void slot4();                      /* 0x3ea80; not traced */
    int slot0(Object009690d0 *object); /* FUN_00969e90 */
    int FUN_0137ba60();                /* FUN_0137fa20 */
    void FUN_0137ba50();               /* FUN_0137fa70 */
    void FUN_0137ba70(int bits);       /* FUN_0137fa80 */

  private:
    Array01343a80<Ref00503fb0<Object016b9108>> unknown30; /* +0x30 */
    /* +0x48: how FUN_00969e90 fills its object's target: 2 to 4 its
     * modes, 3 and 4 raising the target's count at +0x2b8 */
    int mode48; /* derived name */
};

#endif
