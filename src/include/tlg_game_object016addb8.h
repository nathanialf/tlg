/* src/include/tlg_game_object016addb8.h: the class whose vtable is at 0x16addb8
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016ADDB8_H
#define TLG_GAME_OBJECT016ADDB8_H

#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_collection00214e10.h"
#include "tlg_game_object016c7880.h"

/* derived names: the class whose vtable is at 0x16addb8
 * (config/vtables.derived.base.txt, stored by FUN_007aa1d0 FUN_007aa640), 0x3d0 bytes
 * (`mov edi, 0x3d0` before operator new in its creator FUN_007a6be0),
 * derived from RagdollNodeConstraint (its constructor 0x7aa1d0 first calls 0x7a7110, that
 * class's constructor). Its constructor is not written; its fields are
 * traced where the destructor (leaf_007aa640.cpp, the class's key function,
 * so that unit emits the vtable) tears them down. */
class Object016addb8 : public RagdollNodeConstraint /* derived name */
{
  public:
    Object016addb8(const Name &name); /* 0x7aa1d0, its row named after it (D15) */
    virtual ~Object016addb8();

    /* 0x7aa900 (leaf_007aa900.cpp), 0x7ab6c0 (not written), 0x7abb80 */
    virtual void slot5(Object016b85e0 *character, Object016b85e0 *parent,
                       const Quaternion &rotation, const Float4A &position, const Float4A &offset,
                       float elapsed);
    virtual void slot6(const Quaternion &rotation, const Float4A &position, float elapsed);
    virtual void slot7();

  private:
    /* +0xf8: handed to FUN_00c5a160 by the destructor before the node at
     * +0xb0 is let go, then released */
    Ref00503fb0<RigidBodyExt> heldf8;
    Ref00503fb0<Object016b9108> held100; /* +0x100 */
    u8 unknown108[0x8];
    Object00214e10 object110; /* +0x110: destroyed through its complete destructor */
};

#endif
