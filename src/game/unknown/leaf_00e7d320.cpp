/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_hks_string.h"

/* derived names: the script C function "SoundGetParams" (FUN_00e7d5a0's
 * registration through FUN_00dd6ba0, lea at 0xe7db61): with two arguments or
 * more, their strings (FUN_00db6b20, null for an absent one) are passed to
 * slot 25 of the object at +0x100 of the object the pointer at 0x5938c40
 * holds; the string it answers is pushed (FUN_013aacc0 with its length) and
 * 1 returned, else 0 (no results). "SoundToolGetSoundFxName" (lea at
 * 0xe7dc7f, the same registration), FUN_00e7d450, does the same with the
 * first argument's string and the second's number as an int through slot 28.
 * Four more of the same registration take or push numbers through the
 * object's slots 7, 8, 26 and 30, named for the functions:
 * "SoundSetCategoryVolume" (FUN_00e7cf20, lea at 0xe7d896),
 * "SoundGetCategoryVolume" (FUN_00e7d0b0, 0xe7d925), "SoundSetSlowDisabled"
 * (FUN_00e7cfa0, 0xe7dad2) and "SoundGetNumActiveInstance" (FUN_00e7d530,
 * 0xe7dd9d). "SoundToolGetNumSoundFx" (FUN_00e7d3d0, lea at 0xe7dbf0) pushes
 * the number slot 27 answers for the first argument's string, 0 without
 * one. "SoundSetVariable" (FUN_00e7d120, lea at 0xe7d9b4) passes the
 * first argument's string and the second's number to slot 24.
 * The classes are not traced. */
class Sound00e7d320 /* derived name */
{
  public:
    virtual void slot0();                                       /* derived name; not traced */
    virtual void slot1();                                       /* derived name; not traced */
    virtual void slot2();                                       /* derived name; not traced */
    virtual void slot3();                                       /* derived name; not traced */
    virtual void slot4();                                       /* derived name; not traced */
    virtual void slot5();                                       /* derived name; not traced */
    virtual void slot6();                                       /* derived name; not traced */
    virtual void setCategoryVolume(int category, float volume); /* derived name */
    virtual float categoryVolume(int category);                 /* derived name */
    virtual void slot9();                                       /* derived name; not traced */
    virtual void slot10();                                      /* derived name; not traced */
    virtual void slot11();                                      /* derived name; not traced */
    virtual void slot12();                                      /* derived name; not traced */
    virtual void slot13();                                      /* derived name; not traced */
    virtual void slot14();                                      /* derived name; not traced */
    virtual void slot15();                                      /* derived name; not traced */
    virtual void slot16();                                      /* derived name; not traced */
    virtual void slot17();                                      /* derived name; not traced */
    virtual void slot18();                                      /* derived name; not traced */
    virtual void slot19();                                      /* derived name; not traced */
    virtual void slot20();                                      /* derived name; not traced */
    virtual void slot21();                                      /* derived name; not traced */
    virtual void slot22();                                      /* derived name; not traced */
    virtual void slot23();                                      /* derived name; not traced */
    virtual void setVariable(const char *name, float value);    /* derived name */
    virtual const char *slot25(const char *first, const char *second); /* derived name */
    virtual void setSlowDisabled(int disabled);                        /* derived name */
    virtual int soundFxCount(const char *name);                        /* derived name */
    virtual const char *slot28(const char *first, int second);         /* derived name */
    virtual void slot29();             /* derived name; not traced */
    virtual int activeInstanceCount(); /* derived name */
};

struct Object05938c40 { /* derived name */
    u8 unknown0[0x100];
    Sound00e7d320 *unknown100; /* +0x100 */
};

extern Object05938c40 *D_5938c40;

/* derived name: an argument's string, null past the frame's top */
static inline const char *toString(lua_State *state, int argument)
{
    HksObject *value = state->base + (argument - 1);
    return value < state->top ? FUN_00db6b20(state, value, 0) : 0;
}

int FUN_00e7d320(lua_State *state) /* derived name */
{
    int count = state->top - state->base;
    if (count < 2) {
        return 0;
    }
    const char *first = toString(state, 1);
    const char *second = toString(state, 2);
    const char *result = D_5938c40->unknown100->slot25(first, second);
    if (result == 0) {
        return 0;
    }
    FUN_013aacc0(state, result, strlen(result));
    return 1;
}

int FUN_00e7d450(lua_State *state) /* derived name */
{
    int count = state->top - state->base;
    if (count < 2) {
        return 0;
    }
    const char *first = toString(state, 1);
    int second = toNumber(state, 2);
    const char *result = D_5938c40->unknown100->slot28(first, second);
    if (result == 0) {
        return 0;
    }
    FUN_013aacc0(state, result, strlen(result));
    return 1;
}

int FUN_00e7cf20(lua_State *state) /* derived name */
{
    int count = state->top - state->base;
    if (count < 2) {
        return 0;
    }
    int category = toNumber(state, 1);
    float volume = toNumber(state, 2);
    D_5938c40->unknown100->setCategoryVolume(category, volume);
    return 0;
}

int FUN_00e7cfa0(lua_State *state) /* derived name */
{
    int count = state->top - state->base;
    if (count < 1) {
        return 0;
    }
    int disabled = toNumber(state, 1);
    D_5938c40->unknown100->setSlowDisabled(disabled);
    return 0;
}

int FUN_00e7d0b0(lua_State *state) /* derived name */
{
    int count = state->top - state->base;
    if (count < 1) {
        return 0;
    }
    int category = toNumber(state, 1);
    pushNumber(state, D_5938c40->unknown100->categoryVolume(category));
    return 1;
}

int FUN_00e7d530(lua_State *state) /* derived name */
{
    int count = state->top - state->base;
    if (count >= 0)
        pushInteger(state, D_5938c40->unknown100->activeInstanceCount());
    else
        pushInteger(state, 0);
    return 1;
}

int FUN_00e7d120(lua_State *state) /* derived name */
{
    int count = state->top - state->base;
    if (count < 2) {
        return 0;
    }
    const char *name = toString(state, 1);
    float value = toNumber(state, 2);
    D_5938c40->unknown100->setVariable(name, value);
    return 0;
}

int FUN_00e7d3d0(lua_State *state) /* derived name */
{
    int count = state->top - state->base;
    if (count > 0) {
        const char *name = toString(state, 1);
        pushNumber(state, D_5938c40->unknown100->soundFxCount(name));
    } else {
        pushNumber(state, 0);
    }
    return 1;
}

/* derived names: a sound played by its name (FUN_00d62fe0, its body not
 * written) on the sound object, with a second name (the empty one for none)
 * and a volume; the number it answers */
int FUN_00d62fe0(Sound00e7d320 *sound, const Name *name, const Name *other, float volume);

/* derived name: the script C function "SoundPlay" (FUN_00e7d5a0's
 * registration): the sound the first argument names played (FUN_00d62fe0)
 * with the second argument's name and the third's volume (1 without one),
 * the number it answers pushed; -1 for no name. Returns 1. */
// NONMATCHING: 581 bytes for 517 (round 1256B, 1 compile): the second name's assignment: the base
// knows the name it assigns to is still the empty one (only `test r15d, r15d` before the raise, no
// release of the old index, the index kept in r14 for the end: 0xe7cd3a to 0xe7cd6e); the build
// reloads it and keeps Name::operator='s whole test and release. Lead: the store of 0 is not
// forwarded across the argument's calls because &other escapes later at FUN_00d62fe0 on a path
// those calls do not dominate (MemoryDependence's callCapturesBefore); the base's form keeps it.
int FUN_00e7cc70(lua_State *state) /* derived name */
{
    const int count = argumentCount(state);
    Name name = nameArgument(state, 1);
    if (name.index != 0) {
        Name other;
        float volume = 1.0f;
        if (count >= 2) {
            other = nameArgument(state, 2);
            if (count >= 3)
                volume = toNumber(state, 3);
        }
        pushNumber(state, FUN_00d62fe0(D_5938c40->unknown100, &name, &other, volume));
    } else {
        pushNumber(state, -1.0f);
    }
    return 1;
}
