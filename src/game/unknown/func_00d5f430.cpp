/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_node.h"
#include "tlg_game_object013b9d70.h"
#include "tlg_game_object016ba888.h"

/* the name "Default" (func_00a06650.cpp) */
extern const char D_15c7e60[8];

/* derived names: the object at 0x5938c40 holds at +0x100 the sound manager,
 * to whose list the constructor below adds its object (FUN_00d62af0) */
struct Object05938c40 { /* derived name */
    u8 unknown0[0x100];
    Object016ba8e0 *sound; /* +0x100 */
};

extern Object05938c40 *D_5938c40;

/* derived name: the constructor: the bases built from the name, the
 * registered values set, the scene "Default" (copied into the table), then
 * the object adds a reference to itself to the list the object at
 * 0x5938c40 holds at +0x100 (Object016d1e20's shape, leaf_00ceae70.cpp). Its
 * creator FUN_00d5d100 calls it. */
Object016ba888::Object016ba888(const Name &name)
    : Object01343880(name), unknown48(0), cutoffRadius(10.0f), gain(1.0f), direction(0),
      gamespeed_script(1.0f), gamespeed_spell(1.0f), sound_mode(1), volume_bgm(1.0f),
      volume_se(1.0f), volume_voice(1.0f), room1(0.0f), room2(0.0f), scene(D_15c7e60, false),
      spell_rate(0.0f), lift_rate(0.0f), wind(0.0f), wind_against(0.0f), depth_camera(0.0f),
      depth_boy(0.0f), depth_condor(0.0f)
{
    D_5938c40->sound->FUN_00d62af0(AtomicRef0045c470<Object016b9108>(this));
}
