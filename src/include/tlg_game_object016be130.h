/* src/include/tlg_game_object016be130.h: the class whose vtable is at 0x16be130
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016BE130_H
#define TLG_GAME_OBJECT016BE130_H

#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_base016cbbf8.h"
#include "tlg_game_block.h"
#include "tlg_game_node.h"
#include "tlg_game_object01343880.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object016b9108.h"
#include "tlg_lua_bindings.h"

/* derived names: the component at +0x320 of Object016be130: over
 * Object01343880 (the scene node that holds it at +0x28), flags at +0x38 */
class Child00e87a90 : public Object01343880 /* derived name */
{
  public:
    u8 unknown34[0x4];
    u8 flags38; /* +0x38 */
};

/* derived name: the counted object at +0x318 that FUN_00e87db0 stops (not
 * traced) */
class Target00e87db0 : public Object016b9108 /* derived name */
{
};

void FUN_00e87db0(Target00e87db0 *target); /* derived name */
void FUN_00d24260(Child00e87a90 *child);   /* derived name */

/* derived names: the class whose vtable is at 0x16be130
 * (config/vtables.derived.base.txt, stored by FUN_00e871f0 and
 * FUN_00e875b0), the type registered as "Emitter" (FUN_00e82e80 at 0xe86bbc:
 * the parent "Entity", the size 0x330; the field names in quotes are the
 * registration's), 0x330 bytes (the factory FUN_00e82d20 allocates 0x330),
 * derived from Object016b85e0 (its constructor FUN_00e871f0 runs 0xc55320's
 * first; the destructor ends in a tail call of 0xc55550) and from the link of
 * the game's list of them at +0x238 (Emitters05938c40,
 * tlg_game_emitters05938c40.h). Its complete destructor FUN_00e875b0 stops
 * the object (stop(1), FUN_00e87a90, inlined: the two are defined in one
 * file), then the members' destructors run last first: the seven references
 * at +0x2f0 to +0x320, the arrays at +0x2d8, +0x2c0 and +0x2a8.
 * FUN_00e87b90, slot 1, is the deleting one. The destructor is the class's
 * key function, so its file (leaf_00e87a90.cpp, with stop) emits the
 * vtable. */
class Object016be130 : public Object016b85e0, public Base016d2068 /* derived name */
{
  public:
    Object016be130(const Name &name); /* FUN_00e871f0 */
    virtual ~Object016be130();

    /* FUN_00e87a90: while bit 1 of the state is set: immediately, the state
     * becomes 1, the target is stopped, the component emptied, flagged and
     * taken out of its node; else bits 2 and 3 of the state are replaced by
     * bit 2 */
    void stop(int immediately); /* derived name */

    int emitFlags;                                         /* +0x248: "emitFlags" */
    float rate[3];                                         /* +0x24c: "rate" (three records) */
    float maxVelocity;                                     /* +0x258: "maxVelocity" */
    float scaleVelocity;                                   /* +0x25c: "scaleVelocity" */
    float softDepth;                                       /* +0x260: "softDepth" */
    int particle;                                          /* +0x264: "particle" */
    float life[2];                                         /* +0x268: "life" */
    int blendMode;                                         /* +0x270: "blendMode" */
    float fadeInOut[2];                                    /* +0x274: "fadeInOut" */
    Color00c8abb0 colorStart;                              /* +0x27c: "colorStart" */
    Color00c8abb0 colorEnd;                                /* +0x284: "colorEnd" */
    float sizeStart[2];                                    /* +0x28c: "sizeStart" */
    float sizeEnd[2];                                      /* +0x294: "sizeEnd" */
    float perturbeNormal[2];                               /* +0x29c: "perturbeNormal" */
    Array01343a80<Ref00503fb0<Object016b9108>> objects2a8; /* +0x2a8: "Texture" */
    Array01343a80<Ref00503fb0<Object016b9108>> objects2c0; /* +0x2c0: "Texture" */
    Array01343a80<float> texProbabilities;                 /* +0x2d8: "texProbabilities" */
    AtomicRef0045c470<Object016b9108> reference2f0;        /* +0x2f0: "EmissionBase" */
    AtomicRef0045c470<Object016b9108> reference2f8;        /* +0x2f8: "EmitterTexAnim" */
    AtomicRef0045c470<Object016b9108> reference300;        /* +0x300: "EmitterSwing" */
    AtomicRef0045c470<Object016b9108> reference308;        /* +0x308: "EmitterCollision" */
    AtomicRef0045c470<Object016b9108> reference310;        /* +0x310: "EmitterBound" */
    AtomicRef0045c470<Target00e87db0> target318;           /* +0x318: "EmitterInstance" */
    AtomicRef0045c470<Child00e87a90> child320;             /* +0x320: "EmitterRenderable" */
    int command;                                           /* +0x328: "command" */
    u32 state32c;                                          /* +0x32c: "runtimeFlags" */
};

static_assert(__builtin_offsetof(Object016be130, emitFlags) == 0x248, "Object016be130::emitFlags");
static_assert(__builtin_offsetof(Object016be130, objects2a8) == 0x2a8 &&
                  sizeof(Object016be130) == 0x330,
              "Object016be130::objects2a8");

/* derived names: the record the game's +0xf0 holds at +0x0
 * (leaf_00ccabc0.cpp) */
struct Member05938c40_f0_0;

/* the chain from `first` stepped while the time is not zero: each node
 * whose state has bit 1, whose own flags bit 0 and whose reference at
 * +0x308 is held exactly when `held` is, and whose target FUN_00e88da0
 * accepts, posted and stopped (leaf_00ccabc0.cpp) */
void FUN_00ccabc0(Member05938c40_f0_0 *record, Object016be130 *first, int held,
                  float time); /* derived name */

#endif
