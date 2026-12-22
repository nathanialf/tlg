/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b8208.h"
#include "tlg_game_object05945a38.h"

/* derived name: the type registered "CascadeSettings" */
extern Type00503fb0 *D_59383c8;

/* derived names: the name of the settings every camera shares, a static of
 * its own where they are looked for and where they are made (0xc1e34a,
 * 0xc1e4f4) */
static inline const Name &sharedCascadeSettings()
{
    static const Name D_59383b0("_default_env_cs", false);
    return D_59383b0;
}

static inline const Name &newCascadeSettings()
{
    static const Name D_59383c0("_default_env_cs", false);
    return D_59383c0;
}

/* 0xc1e120: the projector built, the camera's own values set, then the
 * cascade settings every camera shares, made when there are none yet */
Object016b8208::Object016b8208(const Name &name) : Object016b9e98(name)
{
    unknown430 = Float4(1.0f, 1.0f, 1.0f, 1.0f);
    unknown440 = Float4(0.0f, 0.0f, 0.0f, 1.0f);
    DOFParams = FieldVector(1.2f, 30.0f, 2.0f, 1.0f);
    unknown470 = 0.2f;
    unknown474 = 32.0f;
    unknown478 = 1.0f;
    unknown47c = 0.0f;
    unknown480 = 0.15f;
    unknown484 = 0.0f;
    unknown488 = 0.0f;
    unknown48c = 8.0f;
    unknown490 = 2.5f;
    unknown494 = false;
    unknown4a0[0] = 1.0f;
    unknown4a0[1] = 1.0f;
    unknown4a0[2] = 0.063f;
    unknown4a0[3] = 0.5f;
    unknown4a0[4] = 0.025f;
    unknown4a0[5] = 6.0f;
    unknown4a0[6] = 0.25f;
    unknown4a0[7] = 4.0f;
    wipeParams = FieldVector(1.0f, 0.0f, 0.2f, 0.0f);
    blackoutParams = FieldVector(0.0f, 0.85f, 0.6f, 2.0f);
    waterBlackoutParams = blackoutParams;
    distance = 20.0f;
    mode = 0;
    CascadeSettings.set(findNamed<Object016b82c8>(sharedCascadeSettings(), D_59383c8));
    if (!CascadeSettings.get())
        CascadeSettings.set(
            static_cast<Object016b82c8 *>(D_5945a38->newObject(newCascadeSettings(), D_59383c8)));
}

/* derived name: the complete destructor: the body is empty; the members are released, last first, then the base's
 * destructor FUN_00c55550 runs as a tail call. FUN_00c1e770, slot 1, is
 * the deleting one. The destructor is the class's key function, so this file
 * emits the vtable. */
Object016b8208::~Object016b8208() {}
