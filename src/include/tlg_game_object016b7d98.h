/* src/include/tlg_game_object016b7d98.h: the class whose vtable is at 0x016b7d98 (game region;
 * docs/TARGETS.md). The registered names are facts; the others are derived. */
#ifndef TLG_GAME_OBJECT016B7D98_H
#define TLG_GAME_OBJECT016B7D98_H

#include "tlg_game_node.h"
#include "tlg_game_object0134f620.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_object016b9108.h"

/* derived names: the class whose vtable is at 0x16b7d98
 * (config/vtables.derived.base.txt), derived from Object016b9108: an array
 * of counted references at +0x28, a pointer at +0x40 and two counted
 * references at +0x60 and +0x68. Its destructor's body releases the
 * array's elements (the block kept for the array's own destructor) and
 * clears the pointer; the members are torn down after it. FUN_00bf7d50,
 * slot 1, is the deleting destructor. AnimationStateLink by its
 * registration (0x58b6ca0: 0x70 bytes, FUN_00bf5f90): the registered
 * AnimationCondNode array, AnimationState, transitionTime, distance, flags
 * and the three operators. */
class Object016b7d98 : public Object016b9108 /* derived name */
{
  public:
    /* inlined in the creator FUN_00bf5de0: the vptr, the array empty with
     * its owner index and its lock, the references (0xbf5f38), then the
     * body's fields (to 0xbf5f56: transitionTime -1, distance 1, the rest
     * zero) */
    Object016b7d98(const Name &name) : Object016b9108(name)
    {
        transitionTime = -1.0f;
        distance = 1.0f;
        unknown40 = 0;
        flags = 0;
        conditionOp = 0;
        motionOp = 0;
        ratioOp = 0;
    }

    virtual ~Object016b7d98();

  private:
    u8 unknown24[0x4];
    Array01343a80<Ref00503fb0<Object016b9108>> unknown28; /* +0x28: registered AnimationCondNode */
    void *unknown40;                                      /* +0x40: registered AnimationState */
    float transitionTime;                                 /* +0x48: registered */
    float distance;                                       /* +0x4c: registered */
    u32 flags;                                            /* +0x50: registered */
    int conditionOp;                                      /* +0x54: registered */
    int motionOp;                                         /* +0x58: registered */
    int ratioOp;                                          /* +0x5c: registered */
    Ref00503fb0<Object016b9108> held60;                   /* +0x60 */
    Ref00503fb0<Object016b9108> held68;                   /* +0x68 */
};

extern Type00503fb0 *D_58b6ca0;

#endif
