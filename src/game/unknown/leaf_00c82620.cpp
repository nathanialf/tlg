/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_object013b3a80.h"
#include "tlg_game_object016b8208.h"
#include "tlg_game_object016b8fd0.h"
#include "tlg_game_object016ba2a0.h"
#include "tlg_game_object05945a38.h"

extern Type00503fb0 *D_5938308; /* derived name: Camera's type (leaf_00e10cd0.cpp) */

/* derived name: the registry of the objects lit by probes set up: its mutex
 * made, the probes' camera made and put in the world, near at 0.1 and far at
 * 2000, and a view of 128 by 128 made that draws with it. FUN_00d37b20 calls
 * it once. */
void Registry0593a938::FUN_00c82620()
{
    mutex.create("mutex");
    camera = static_cast<Object016b8208 *>(D_5945a38->object(Name("_lprobe_cam"), D_5938308));
    FUN_00c55dd0(camera, D_5938c40->world.get(), 0);
    camera->setDepths(0.1f, 2000.0f);
    held0.set(new Object016ba2a0);
    held0.get()->FUN_00d42880("vp_lprobe", 128, 128, 0xff202020, camera, 1);
    unknown10 = 0;
}
