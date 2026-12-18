/* src/include/tlg_game_object016b9958.h: the class whose vtable is at
 * 0x16b9958, registered "PhysicsWorldExt" (game region; docs/TARGETS.md).
 * The class and field names in quotes are the registration's; every other
 * name here is derived. */
#ifndef TLG_GAME_OBJECT016B9958_H
#define TLG_GAME_OBJECT016B9958_H

#include "tlg_game_rigidbodyext.h"
#include "tlg_math.h"

/* derived names: the class whose vtable is at 0x16b9958
 * (config/vtables.derived.base.txt, stored by its creator FUN_00cef2f0):
 * FUN_00cef4c0 registers it (FUN_00cbb0e0 at 0xcefbf9: the name
 * "PhysicsWorldExt", the parent "PhysicsExt", the size 0x90) with the
 * field records "boxMin" at +0x60, "boxMax" +0x70 and "gravity" +0x80
 * (regs.txt). Its destructor's
 * body is empty, so the base destructor runs as a tail call (slot 0,
 * FUN_013b2e60; slot 1, 0x13b2e70, the deleting one): the destructor is the
 * key function (leaf_013b2e60.cpp). */
class Object016b9958 : public PhysicsExt /* derived name */
{
  public:
    /* inlined in the creator FUN_00cef2f0: the base's +0x50 given 6
     * (0xcef433), then the two corners and the vector at +0x80 */
    Object016b9958(const Name &name)
        : PhysicsExt(name, 6), boxMin(-1000.0f, -1000.0f, -1000.0f, -1000.0f),
          boxMax(1000.0f, 1000.0f, 1000.0f, -1000.0f), gravity(0.0f, -9.8f, 0.0f, 1.0f)
    {
    }

    virtual ~Object016b9958();

  private:
    Float4A boxMin;  /* +0x60: "boxMin" */
    Float4A boxMax;  /* +0x70: "boxMax" */
    Float4A gravity; /* +0x80: "gravity", (0, -9.8, 0, 1) from the constructor */
};

#endif
