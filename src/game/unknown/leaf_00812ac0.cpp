/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016ae5f8.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_string01331840.h"

/* derived name: the type registered "Light" */
extern Type00503fb0 *D_593a6c0;

void FUN_00c57220(Object016b85e0 *node); /* derived name (leaf_00c57120.cpp) */

/* the name of the effect's light `index` */
static inline Name lightName(unsigned index, const Name &name) /* derived name */
{
    String01331840 text("light_%u_%s", index, name.string());
    return Name(text);
}

/* 0x8125d0: the members empty, then the five lights made dark, each with
 * its timer */
Object016ae5f8::Object016ae5f8(const Name &name) : Object016b9108(name)
{
    unknown50 = Float4A(0.0f, 0.0f, 0.0f, 0.0f);
    angle60 = 0.0f;
    angle64 = 0.0f;
    for (unsigned i = 0; i < 5; ++i) {
        Object016b87c8 *light =
            static_cast<Object016b87c8 *>(D_5945a38->object(lightName(i, name), D_593a6c0));
        light->color.scale = 0.0f;
        light->backlightIntensity = 0.0f;
        lights1208.push(Ref00503fb0<Object016b87c8>(light));
        timers1220.push(Timer016ae5f8());
    }
}

/* derived name: FUN_00812ac0: each object of the array at +0x1208 handed to
 * FUN_00c57220 (the count read again after each); then the members, last
 * first, and the base */
Object016ae5f8::~Object016ae5f8()
{
    for (unsigned i = 0; i < lights1208.size(); ++i)
        FUN_00c57220(lights1208.at(i));
}
