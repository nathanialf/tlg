/* src/include/tlg_game_object016ad610.h: the class whose vtable is at 0x16ad610
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016AD610_H
#define TLG_GAME_OBJECT016AD610_H

#include "tlg_game_collection00214e10.h"
#include "tlg_game_link0079ab40.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object00774560.h"

/* derived names: the class whose vtable is at 0x16ad610
 * (config/vtables.derived.base.txt, stored by FUN_00790a00 FUN_00790cb0), 0x480 bytes
 * (`mov edi, 0x480` before operator new in its creator FUN_007908a0),
 * derived from Object00774560 (its constructor 0x790a00 first calls 0x774370, that
 * class's constructor). The type registration (before the creator's
 * address is stored) names +0xfc "BindBoneName", +0x170
 * "RevisePosDelatOsByPhysics" (four floats), +0x1a0
 * "LocalColliderTargetFilter" (an int), +0x1a4 "ColliderFitBias" (a float)
 * and +0x470 "ForceEnableContactSolve". The constructor and the destructor
 * are in leaf_00790cb0.cpp. */
class Object016ad610 : public Object00774560 /* derived name */
{
  public:
    Object016ad610(const Name &name); /* 0x790a00, its row named after it (D15) */
    virtual ~Object016ad610();
    virtual void slot17(Pose0077bac0 *pose); /* FUN_00793cf0 */

  private:
    Name bindBoneName; /* +0xfc: registered "BindBoneName" */
    /* +0x100, +0x140: two links (as Object016ad930's), each reset by the
     * constructor's body */
    Link0079ab40 link100;
    Float4A unknown130; /* +0x130: (0, 0, 0, 1) from the constructor's body */
    Link0079ab40 link140;
    Float4 revisePosDelatOsByPhysics; /* +0x170: (0, 0, 0, 1) */
    Float4A unknown180;               /* +0x180: (0, 0, 0, 1) from the constructor's body */
    u8 unknown190[0x10];
    int localColliderTargetFilter; /* +0x1a0: 0x400010 */
    float colliderFitBias;         /* +0x1a4: 0.85 */
    u8 unknown1a8[0x8];
    Object00214e10 unknown1b0;   /* +0x1b0 */
    int forceEnableContactSolve; /* +0x470: zero */
    u8 unknown474[0xc];          /* to the 0x480 bytes the creator FUN_007908a0 allocates */
};

#endif
