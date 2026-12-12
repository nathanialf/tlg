/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016aff88.h"
#include "tlg_game_owner008b6090.h"

/* the references' emptying is compiled once, in its own unit (leaf_0134f620.cpp) */
extern template void Array05943280<Ref00503fb0<Object016b9108>>::clear(unsigned);

void FUN_00c57220(Object016b9108 *object); /* derived name; not traced */
void FUN_008b6090(Owner008b6090 *owner);   /* derived name; leaf_008b6090.cpp */

/* derived name: the game object; only its pointer at +0x80 is read here */
struct Game008b6370 { /* derived name */
    u8 unknown0[0x80];
    void *unknown80; /* +0x80 */
};

extern Game008b6370 *D_57c9390;

/* slot 8 of Object016aff88 (also called by its destructor): the objects at
 * +0xa8 handed to FUN_00c57220 and the array emptied to no capacity, the
 * object let go of by FUN_008b6090 (Owner008b6090 is this class seen from
 * that file), the references at +0xa0 and +0x70 emptied, the state reset,
 * and +0x64 cleared while the game's pointer at +0x80 is set */
void Object016aff88::FUN_008b6370()
{
    for (unsigned i = 0; i < entities.size(); ++i)
        FUN_00c57220(entities.at(i).get());
    entities.clear(0);
    FUN_008b6090(reinterpret_cast<Owner008b6090 *>(this));
    Entity.clear();
    BreakEvent.clear();
    need_initialize = 1;
    initialized = 0;
    activated = -1;
    delay_frame = 0;
    if (unknown64 && D_57c9390->unknown80)
        unknown64 = 0;
}
