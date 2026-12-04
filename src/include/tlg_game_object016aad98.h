/* src/include/tlg_game_object016aad98.h: the class whose vtable is at 0x16aad98
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016AAD98_H
#define TLG_GAME_OBJECT016AAD98_H

class Target002359b0; /* tlg_game_target002359b0.h */

#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"

/* derived names: the class whose vtable is at 0x16aad98
 * (config/vtables.derived.base.txt, stored by FUN_00509f80 FUN_0050a0e0), 0x140 bytes
 * (`mov edi, 0x140` before operator new in its creator FUN_00509e20),
 * derived from Object016b9108 (its creator leaves the type's record for
 * that constructor); the classes between are not traced. Its constructor
 * FUN_00509f80 is not written, and its fields are not traced. */
extern Type00503fb0 *D_57da568; /* derived name: the class's type */

class Object016aad98 : public Object016b9108 /* derived name */
{
  public:
    /* the object when it is of this class (its type D_57da568 or one
     * derived from it), else null */
    static Object016aad98 *cast(Object016b9108 *object) /* derived name */
    {
        return object->isKindOf(D_57da568) ? static_cast<Object016aad98 *>(object) : 0;
    }

    Object016aad98(const Name &name); /* FUN_00509f80 */
    virtual ~Object016aad98();

    /* +0x128: the object FUN_002359b0 sets, read without a reference */
    Target002359b0 *target() const /* derived name */
    {
        return target128;
    }

  private:
    u8 unknown24[0x104];
    Target002359b0 *target128; /* +0x128 */
    u8 unknown130[0x10];
};

#endif
