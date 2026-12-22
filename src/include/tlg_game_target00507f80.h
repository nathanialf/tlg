/* src/include/tlg_game_target00507f80.h: the task the object at 0x57c9390
 * holds at +0xc8 (game region; docs/TARGETS.md). Every name here is
 * derived but the registration's. */
#ifndef TLG_GAME_TARGET00507F80_H
#define TLG_GAME_TARGET00507F80_H

#include "tlg_types.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_counted007262a0.h"
#include "tlg_game_object016aaa40.h"
#include "tlg_game_object016aac80.h"
#include "tlg_game_object016c81c0.h"

/* derived names: the registration names the class
 * SmallAnimalNaviPointManager (0x190 bytes, parent Task, Object016c81c0:
 * FUN_001bd010, 0x1c8bc5) and its field SmallAnimalNaviPoint at +0x98: the
 * references to the navigation points (Object016aac80's slot 8 appends one
 * under the array's lock, 0x506e00; slot 9 and the destructor hand the point
 * to FUN_00507f80 with this object). At +0xd8 the small animals
 * (Object016aaa40: slot 7, FUN_00501450, appends the object under the
 * array's lock, 0x5015cd; the destructor hands it to FUN_00507e10) and at
 * +0x150 the volumes FUN_00858110 appends a reference to; the task's slot 5
 * steps the animals and empties the volumes (FUN_01332270,
 * leaf_01332270.cpp). The rest not traced. */
struct Target00507f80 : public Object016c81c0 {                      /* derived name */
    Array01343a80<Ref00503fb0<Object016aac80>> SmallAnimalNaviPoint; /* +0x98 */
    u8 unknownb0[0x28];
    Array01343a80<Object016aaa40 *> animalsd8; /* +0xd8 */
    u8 unknownf0[0x60];
    Array007262a0 volumes150; /* +0x150 */

    /* a navigation point appended to the points under the array's lock
     * (0x506cee to 0x506e84 in FUN_00506cb0, its one caller, which holds it
     * in line) */
    void addPoint(Object016aac80 *point) /* derived name */
    {
        SmallAnimalNaviPoint.lock.lock();
        SmallAnimalNaviPoint.push(Ref00503fb0<Object016aac80>(point));
        SmallAnimalNaviPoint.lock.unlock();
    }
};

#endif
