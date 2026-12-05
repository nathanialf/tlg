/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_node.h"
#include "tlg_game_object016ba888.h"

/* the name "Default" (leaf_00a64740.cpp) */
extern const char D_15c7e60[8];

/* derived names: the object at 0x5938c40 holds at +0x100 the list the
 * constructor below adds its object to (FUN_00d62af0) */
struct List00d62e30; /* tlg_game_list00d62e30.h */

struct Object05938c40 { /* derived name */
    u8 unknown0[0x100];
    List00d62e30 *unknown100; /* +0x100 */
};

extern Object05938c40 *D_5938c40;

/* derived name: puts the object in its class's list (leaf_00d62af0.cpp);
 * the reference is passed by value (a temporary at [rbp-0x28]) */
int FUN_00d62af0(List00d62e30 *list, AtomicRef0045c470<Object016b9108> object);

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
    FUN_00d62af0(D_5938c40->unknown100, AtomicRef0045c470<Object016b9108>(this));
}
