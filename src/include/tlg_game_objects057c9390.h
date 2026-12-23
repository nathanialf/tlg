/* src/include/tlg_game_objects057c9390.h: the record at +0x18 of the game
 * record at 0x57c9390 (game region; docs/TARGETS.md). Every name here is
 * derived. */
#ifndef TLG_GAME_OBJECTS057C9390_H
#define TLG_GAME_OBJECTS057C9390_H

#include "tlg_sce_kernel.h"
#include "tlg_game_mutex.h"
#include "tlg_game_array.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_member057c9390_a8.h"

class Object016b0b80;

/* The executable registers "Navmesh" (type record 0x581fe00, 0x4e0 bytes,
 * parent "Entity"; FUN_00909420 at 0x90b3d0): FUN_00911780 tests its object
 * against that type (0x911942) before handing it to FUN_00911230
 * (0x911adf), and FUN_00482180 hands it the field at +0x228 that
 * SimpleSoldierAi2Ext registers as "Navmesh". The members are not traced. */
class Navmesh : public Object016b85e0
{
};

/* derived names: the record: the objects of Object016b0b80's class at +0x98
 * (whose destructor takes its own out), a list of counted references to the
 * navmeshes at +0xb0 (FUN_00911230 adds to it, FUN_00482180 hands it its
 * objects) and that list's lock at +0x118 */
struct Objects057c9390 { /* derived name */
    u8 unknown0[0x98];
    Array05943280<Object016b0b80 *> objects98;           /* +0x98 */
    Array05943280<AtomicRef0045c470<Navmesh>> objectsb0; /* +0xb0 */
    u8 unknownc8[0x50];
    Lock00911230 *lock118; /* +0x118 */

    /* a navmesh added to the list unless it is there (0x911256 to 0x9113cd
     * in FUN_00911230): the caller's reference is given up at the end of the
     * call, before the list's lock is */
    void add(AtomicRef0045c470<Navmesh> navmesh) /* derived name */
    {
        if (!objectsb0.contains(navmesh))
            new (objectsb0.append()) AtomicRef0045c470<Navmesh>(navmesh.get());
    }
};

static_assert(__builtin_offsetof(Objects057c9390, objectsb0) == 0xb0, "the field's offset");
static_assert(__builtin_offsetof(Objects057c9390, lock118) == 0x118, "the field's offset");

struct Game057c9390_18 { /* derived name */
    u8 unknown0[0x18];
    Objects057c9390 *unknown18; /* +0x18 */
    u8 unknown20[0x88];
    Member057c9390_a8 *unknowna8; /* +0xa8: the particle entities' registry */
};

extern Game057c9390_18 *D_57c9390;

#endif
