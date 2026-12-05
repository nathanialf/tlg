/* src/include/tlg_game_object016ba888.h: the class whose vtable is at
 * 0x16ba888 (game region; docs/TARGETS.md). Every name here is derived
 * but the registered field names. */
#ifndef TLG_GAME_OBJECT016BA888_H
#define TLG_GAME_OBJECT016BA888_H

#include "tlg_game_base016cbbf8.h"
#include "tlg_game_name.h"
#include "tlg_game_object01343880.h"

/* derived names: the class whose vtable is at 0x16ba888
 * (config/vtables.derived.base.txt), over Object01343880 (slots 6 to 8 its;
 * slot 5 is FUN_00d5f760, leaf_00d5f760.cpp, not yet written as a member)
 * and Base016d2068 (tlg_game_base016cbbf8.h), its second base at +0x38, the
 * link of the list at +0x18 of the holder at +0x100 of 0x5938c40
 * (FUN_00d62af0, leaf_00d62af0.cpp). 0xa0 bytes (`mov edi, 0xa0` in its
 * creator FUN_00d5d100); the fields from +0x50 are named by the type's
 * registration (kind 4 a float, 0 an int, 0x0a a name). Its complete
 * destructor (0xd5f5c0; the deleting one 0xd5f690) clears the pointer at
 * +0x48 when it is set, then the name and the base's two are released. The
 * destructor is the class's key function, so leaf_00d5f5c0.cpp emits the
 * vtable. */
class Object016ba888 : public Object01343880, public Base016d2068 /* derived name */
{
  public:
    /* FUN_00d5f430 (func_00d5f430.cpp) */
    Object016ba888(const Name &name);
    virtual ~Object016ba888();

  private:
    void *unknown48;        /* +0x48 */
    float cutoffRadius;     /* +0x50: 10 from the constructor */
    float gain;             /* +0x54: 1 */
    int direction;          /* +0x58: 0 */
    float gamespeed_script; /* +0x5c: 1 */
    float gamespeed_spell;  /* +0x60: 1 */
    int sound_mode;         /* +0x64: 1 */
    float volume_bgm;       /* +0x68: 1 */
    float volume_se;        /* +0x6c: 1 */
    float volume_voice;     /* +0x70: 1 */
    float room1;            /* +0x74: 0 */
    float room2;            /* +0x78: 0 */
    Name scene;             /* +0x7c: "Default" */
    float spell_rate;       /* +0x80: 0 */
    float lift_rate;        /* +0x84: 0 */
    float wind;             /* +0x88: 0 */
    float wind_against;     /* +0x8c: 0 */
    float depth_camera;     /* +0x90: 0 */
    float depth_boy;        /* +0x94: 0 */
    float depth_condor;     /* +0x98: 0 */
};

#endif
