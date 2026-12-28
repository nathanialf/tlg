/* src/include/tlg_game_object016a8178.h: the class whose vtable is at
 * 0x16a8178 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016A8178_H
#define TLG_GAME_OBJECT016A8178_H

#include "tlg_types.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_simpleai2ext.h"
#include "tlg_game_rotation.h"

struct Stacks00c09610; /* tlg_game_stacks00c09610.h */

/* derived names: the class whose vtable is at 0x16a8178
 * (config/vtables.derived.base.txt, stored by its constructor FUN_002dba90 and
 * its destructor FUN_002dbc50), the registered "CondorLightAi2Ext"
 * (FUN_002370b0, 0x2722ef; 0x160 bytes, parent SimpleAi2Ext, which is
 * SimpleAi2Ext). The field names are the registration's. The destructor
 * is the class's key function (leaf_002dbc50.cpp), so that unit emits the
 * vtable and the destructors. Slots 7 to 11 are its overrides of
 * SimpleAi2Ext's (12 to 18 are inherited; slot 10 calls the base's slot
 * 17, 0x42da30, directly); slot 19 is its own. */
class Object016a8178 : public SimpleAi2Ext /* derived name */
{
  public:
    /* inlined into the creator FUN_002dba90 (0x2dbb98 to 0x2dbc12): the
     * base's constructor out of line, then the fields zero but the demo
     * direction, this file's z axis read as two eight-byte halves and stored
     * lane by lane (tlg_game_rotation.h's lanes()) */
    Object016a8178(const Name &name)
        : SimpleAi2Ext(name), isDemoPlaying(0), aiLclDemoPos(0.0f), aiLclDemoDir(VECTOR_Z),
          reqRotAngle(0.0f), lastReqRotAngle(0.0f), unknown158(0.0f), unknown15c(0)
    {
    }

    virtual ~Object016a8178();

    virtual void FUN_001af750();      /* slot 7; FUN_002dbe10, not traced */
    virtual void slot8();             /* FUN_002dbe20, not traced */
    virtual void reset();             /* slot 9; FUN_002dbe30 */
    virtual void slot10(float step);  /* FUN_002dbfe0 */
    virtual void slot11(float value); /* FUN_002dc4d0 */
    virtual void slot19(float value); /* derived name; FUN_002dc440 */

    /* derived name: FUN_002dc550, called by FUN_00580360 (0x5805c3) with
     * the machine it runs on; see leaf_002dc550.cpp */
    void FUN_002dc550(Stacks00c09610 *stacks);

  private:
    Name playingBaseAnimState;     /* +0x110: "playingBaseAnimState" */
    Name lastPlayingBaseAnimState; /* +0x114: "lastPlayingBaseAnimState" */
    int isDemoPlaying;             /* +0x118: "isDemoPlaying" */
    u8 unknown11c[0x4];
    Float4A aiLclDemoPos;                 /* +0x120: "aiLclDemoPos" */
    Float4A aiLclDemoDir;                 /* +0x130: "aiLclDemoDir" */
    Ref00503fb0<Object016b9108> animWork; /* +0x140: "animWork" */
    Name interestEntityName;              /* +0x148: "interestEntityName" */
    Name gazeEntityName;                  /* +0x14c: "gazeEntityName" */
    float reqRotAngle;                    /* +0x150: "req_rot_angle" */
    float lastReqRotAngle;                /* +0x154: derived name: +0x150 kept by slot 10 */
    /* +0x158: derived name: the heading the slide turns from, added to at 0x2dc771 */
    float unknown158;
    int unknown15c; /* +0x15c: derived name: set to 1 at 0x2dc718 */
};

#endif
