/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b60b0.h"
#include "tlg_game_object05945a38.h"

/* derived name: the debug mesh's class */
extern Type00503fb0 *D_59385b8;

/* the constructor (0xb44ec0): the fields, the node's matrices brought up to
 * date (the entity's own slot 7, called directly), the two debug meshes made
 * and added as children under the world's write lock, then marked (+0x48:
 * 0x10 and 0xf, not traced), and the type set */
Object016b60b0::Object016b60b0(const Name &name)
    : Object016b85e0(name), unknown238(false), unknown23c(-1), unknown240(-1), type(0)
{
    Object016b85e0::FUN_00c59010();
    unknown238 = false;
    unknown23c = -1;
    child250.set(static_cast<Object059385b8 *>(D_5945a38->object(Name(), D_59385b8)));
    addLocked(child250.get());
    child258.set(static_cast<Object059385b8 *>(D_5945a38->object(Name(), D_59385b8)));
    addLocked(child258.get());
    type = 0;
    child250.get()->flags38 |= 0x10;
    child250.get()->unknown48 = 0x10;
    child258.get()->flags38 |= 0x10;
    child258.get()->unknown48 = 0xf;
    type = 1;
}

Object016b60b0::~Object016b60b0()
{
    type = 0;
    child250.get()->flags38 |= 0x10;
    child250.get()->unknown48 = 0x10;
    child258.get()->flags38 |= 0x10;
    child258.get()->unknown48 = 0xf;
    removeLocked(child250.get());
    removeLocked(child258.get());
}
