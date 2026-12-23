/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_creation.h"
#include "tlg_game_object016a8b90.h"
#include "tlg_game_object05945a38.h"

/* derived name: the record of CondorTailLight's type (Object016c7700) */
extern Type059458a8 *D_57cfa70;

/* derived name: a tail light made under a name, none given in the
 * constructor below (0x36b1eb to 0x36b52f; the name is made before the
 * registry and the type are read: its store follows +0x64's (0x36b1cf,
 * 0x36b1d6), which leaves +0x5c and +0x60 two stores) */
static inline Object016c7700 *makeTailLight(const Name &name)
{
    return static_cast<Object016c7700 *>(FUN_00cbc5a0(D_5945a38, D_57cfa70, name, 0));
}

/* CondorTailLightControl's defaults (0x36af00): no lights, five tail
 * lights of its own made, the fourth given its colour, and the blink */
Object016a8b90::Object016a8b90(const Name &name) : Object016b9108(name)
{
    tailLightType = 0;
    currentType = 0;
    lights.clear();
    held68.clear();
    intensity.from = 0.0f;
    intensity.to = 0.0f;
    intensity.span = 0.0f;
    intensity.time = 0.0f;
    material.from = 0.0f;
    material.to = 0.0f;
    material.span = 0.0f;
    material.time = 0.0f;
    color.from.color = 0;
    color.from.scale = 1.0f;
    color.to.color = 0;
    color.to.scale = 1.0f;
    color.span = 0.0f;
    color.time = 0.0f;
    colorActive = 0;
    Object016c7700 *fifth = makeTailLight(Name());
    helda8.set(fifth);
    Object016c7700 *first = makeTailLight(Name());
    held88.set(first);
    Object016c7700 *second = makeTailLight(Name());
    held90.set(second);
    Object016c7700 *third = makeTailLight(Name());
    held98.set(third);
    Object016c7700 *fourth = makeTailLight(Name());
    helda0.set(fourth);
    if (helda0.get())
        helda0.get()->color = Value0134a530(0xffa0e0a0, 0.0f);
    enableBlink = 0;
    blinkTime = 0.0f;
    blinkSpan = 5.0f;
    blinkIntensity = 0.7f;
}

/* derived name: the complete destructor: the body is empty; the members are released, last first, then the base's
 * destructor is inlined (its vptr store, then the two names). FUN_0036b9f0, slot 1, is
 * the deleting one. The destructor is the class's key function, so this file
 * emits the vtable. */
Object016a8b90::~Object016a8b90() {}
