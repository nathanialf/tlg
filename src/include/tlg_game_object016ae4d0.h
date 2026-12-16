/* src/include/tlg_game_object016ae4d0.h: the class whose vtable is at 0x16ae4d0, registered as
 * "DistanceSwitchExt" (game region; docs/TARGETS.md). The class name is derived; the type's
 * name and its field names are the registration's. */
#ifndef TLG_GAME_OBJECT016AE4D0_H
#define TLG_GAME_OBJECT016AE4D0_H

#include "tlg_game_object0082f900.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_vector.h"
#include "tlg_libc.h"

/* derived names: the class whose vtable is at 0x16ae4d0
 * (config/vtables.derived.base.txt), stored by its creator FUN_00811b30. Its type registers
 * as "DistanceSwitchExt" (FUN_001bd010 at 0x1ca35a: 0x70 bytes, parent TimerExt, the class
 * of Object0082f900) with the fields "mode" (+0x48), "distances" (+0x50) and
 * "distMultiplier" (+0x60). Its destructor (0x811ce0, slot 0) is defined empty out of line
 * (leaf_00811ce0.cpp, the creator's unit), the deleting one (0x811cf0) beside it; slot 9
 * (0x811d10, the vtable's last) replaces TimerExt's (0x82fb30) in leaf_00811d10.cpp. */
class Object016ae4d0 : public Object0082f900 /* derived name */
{
  public:
    /* inlined in the creator (0x811c3d to 0x811c9c): TimerExt's fields, the vptr, the mode,
     * the two vectors (two aligned 16-byte stores, 0x811c8e and 0x811c93: each one vector, not
     * eight floats the vectoriser joins), then TimerExt's mark taken back (`and ax, 0xfffe` on
     * +0x16) */
    Object016ae4d0(const Name &name)
        : Object0082f900(name), mode(0), distances(0.0f, 25.0f, 50.0f, 100.0f),
          distMultiplier(1.0f, 1.0f, 1.0f, 1.0f)
    {
        flags16 &= ~1;
    }

    virtual ~Object016ae4d0();

    /* slot 9 (FUN_00811d10, leaf_00811d10.cpp): with a node, in mode 1 its level is set from
     * its distance to the viewer, in mode 0 its bit 9 at +0x24 (the step is not read) */
    virtual void slot9(float step); /* derived name */

  private:
    /* the node's distance from the viewer, each axis scaled by distMultiplier */
    float distance(const Object016b85e0 *viewer) const /* derived name */
    {
        const float x = (viewer->unknown120.x - node->unknown120.x) * lane(distMultiplier.v, 0);
        const float y = (viewer->unknown120.y - node->unknown120.y) * lane(distMultiplier.v, 1);
        const float z = (viewer->unknown120.z - node->unknown120.z) * lane(distMultiplier.v, 2);
        return sqrtf(x * x + y * y + z * z);
    }

    /* +0x48: 1 sets the node's level, 0 its out-of-range bit */
    int mode;
    /* +0x50: the limits: 1 to 4 levels' limits, or the near and far limits of the range */
    Vector4 distances;
    /* +0x60: the scale of each axis */
    Vector4 distMultiplier;
};

#endif
