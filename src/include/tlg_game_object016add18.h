/* src/include/tlg_game_object016add18.h: the class whose vtable is at 0x16add18
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016ADD18_H
#define TLG_GAME_OBJECT016ADD18_H

#include "tlg_game_name.h"
#include "tlg_game_object016c7880.h"

/* derived names: the class whose vtable is at 0x16add18
 * (config/vtables.derived.base.txt, stored by FUN_007a8b20 FUN_007a8f80), 0x100 bytes
 * (`mov edi, 0x100` before operator new in its creator FUN_007a68a0),
 * derived from RagdollNodeConstraint (its constructor 0x7a8b20 first calls 0x7a7110, that
 * class's constructor). Its constructor is not written; its fields are
 * traced where the destructor (leaf_007a8f80.cpp, the class's key function,
 * so that unit emits the vtable) tears them down. */
class Object016add18 : public RagdollNodeConstraint /* derived name */
{
  public:
    Object016add18(const Name &name); /* 0x7a8b20, its row named after it (D15) */
    virtual ~Object016add18();

    /* 0x7a91c0 (not written), 0x7a96f0 (leaf_007a96f0.cpp, over its own view of
     * the object), 0x7a9800 */
    virtual void slot5(Object016b85e0 *character, Object016b85e0 *parent, float elapsed,
                       const Float4A &rotation, const Float4A &position, const Float4A &offset);
    virtual void slot6(const Float4A &rotation, const Float4A &position, float elapsed);
    virtual void slot7();

  private:
    /* +0xf8: handed to FUN_00c5a160 by the destructor before the node at
     * +0xb0 is let go, then released */
    Ref00503fb0<RigidBodyExt> heldf8;
};

#endif
