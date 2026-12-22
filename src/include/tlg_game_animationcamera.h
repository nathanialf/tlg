/* src/include/tlg_game_animationcamera.h: AnimationCamera, the class whose
 * vtable is at 0x16b46c8 (game region; docs/TARGETS.md). The class's name
 * is its messages'; every other name here is derived. */
#ifndef TLG_GAME_ANIMATIONCAMERA_H
#define TLG_GAME_ANIMATIONCAMERA_H

#include "tlg_math.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016c7d08.h"

/* derived names: three 0x40-byte records of the camera at +0x60, +0xa0 and
 * +0xe0, each with its four floats at +0x10 cleared by its constructor and
 * the rest set by the camera's (FUN_00afa2f0): the vector at +0x0 zero (an
 * aligned move), the floats at +0x20 and +0x24 and the vector at +0x30 */
struct View00afa2f0 { /* derived name */

    View00afa2f0() : unknown10(0.0f, 0.0f, 0.0f, 0.0f) {}

    Float4A unknown0; /* +0x0 */
    Float4 unknown10; /* +0x10 */
    float unknown20;  /* +0x20 */
    float
        unknown24; /* +0x24: the float the slot at 0x16b4730 gives the node's view (+0x4dc), of the one at +0xa0 */
    Float4A unknown30; /* +0x30 */
};

/* AnimationCamera (the class's name from its messages
 * "AnimationCamera(%s)::Init" and "AnimationCamera(%s)::Term"), its vtable
 * at 0x16b46c8 (config/vtables.derived.base.txt; stored by FUN_00afa2f0 and
 * its complete destructor FUN_00afa590, leaf_00afa590.cpp). Its base's
 * destructor FUN_00afd410 is Object016c7d08's (tlg_game_object016c7d08.h);
 * the name at +0xc is the root class's. Slot 5 is FUN_00afa950
 * (leaf_00afa950.cpp). Its fields are traced where Init sets them and the
 * destructor tears them down: names at +0x14c, +0x150 and +0x158, counted
 * references at +0x168, +0x1a0 and +0x1a8, and the reference at +0x1b8
 * another thread may replace. */
class AnimationCamera : public Object016c7d08
{
  public:
    /* the creator's (FUN_00afa2f0, func_00afd100.cpp, which defines it):
     * Object016c7d08's with index 4, then the members, then slot 5 */
    AnimationCamera(const Name &name);

    virtual ~AnimationCamera();

    /* slot 5: FUN_00afa950: an object of the type at 0x5939080 made and kept
     * at +0x1b8, then the Init message */
    virtual void Init();
    virtual void slot6(); /* FUN_00afaa90: the reference at +0x1b8 emptied */
    virtual void slot7(const Source0061aeb0 *source);  /* FUN_00afab30: empty */
    virtual void slot8(const Source0061aeb0 *source);  /* FUN_00afab40; not traced */
    virtual void slot10(const Source0061aeb0 *source); /* FUN_00afc810; not traced */
    virtual void slot11(Object016b85e0 *node);         /* FUN_00afcd30; not traced */

    View00afa2f0 view60; /* +0x60: a copy of the one at +0xa0, field by field */
    View00afa2f0 viewA0; /* +0xa0: 70 and 2, the vector (1.2, 30, 2, 1) */
    View00afa2f0 viewE0; /* +0xe0: all zero */
    Float4A inputEuler;  /* +0x120 */
    float interpIn;      /* +0x130 */
    float interpOut;     /* +0x134 */
    float interpCam;     /* +0x138 */
    float unknown13c;    /* +0x13c */
    float rodPitch;      /* +0x140 */
    float rodYaw;        /* +0x144 */
    int JointNext;       /* +0x148 */
    Name name14c;        /* +0x14c */
    Name name150;        /* +0x150 */
    int unknown154;      /* +0x154 */
    Name name158;        /* +0x158 */
    int unknown15c;      /* +0x15c: -1 from the constructor */
    int unknown160;      /* +0x160: -1 from the constructor */
    u8 unknown164[0x4];
    Ref00503fb0<Object016b9108> held168; /* +0x168 */
    Float4A unknown170;                  /* +0x170 */
    Float4A unknown180;                  /* +0x180: the unit's VECTOR_W from the constructor */
    float
        unknown190; /* +0x190: cleared by the slot at 0x16b4730; a float the update adds to (0xafc686 to 0xafc698) */
    float unknown194; /* +0x194 */
    float
        unknown198; /* +0x198: 0.3 from the constructor; the float the slot at 0x16b4730 puts in the world's record (+0x268) */
    u8 unknown19c[0x4];
    Ref00503fb0<Object016b9108> held1a0; /* +0x1a0 */
    Ref00503fb0<Object016b9108> held1a8; /* +0x1a8 */
    int unknown1b0;                      /* +0x1b0 */
    u8 unknown1b4[0x4];
    AtomicRef0045c470<Object016b9108> held1b8; /* +0x1b8 */
    void *unknown1c0;                          /* +0x1c0 */
    int unknown1c8;                            /* +0x1c8 */
};

#endif
