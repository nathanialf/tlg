/* src/include/tlg_game_object016b0b80.h: the class whose vtable is at
 * 0x16b0b80 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B0B80_H
#define TLG_GAME_OBJECT016B0B80_H

#include "tlg_math.h"
#include "tlg_game_array.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object00b32f80.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_objects057c9390.h"

class Object016b0be0; /* leaf_0090ced0.cpp */

/* derived name: the Navmesh added to the record's array (leaf_009113f0.cpp) */
void FUN_009113f0(Objects057c9390 *self, Object016b0b80 *navmesh);

/* derived names: the class whose vtable is at 0x16b0b80
 * (config/vtables.derived.base.txt, stored by FUN_00908970 FUN_00908b80),
 * 0x4e0 bytes (`mov edi, 0x4e0` before operator new in its creator
 * FUN_00908970, which builds it in line after the creation lock), derived
 * from Object016b85e0 (`call 0xc55320` first, the tail call to 0xc55550
 * last), with the path-finding object of 0x16b55a0 as a member at +0x240
 * (its constructor FUN_00b32dd0 called on +0x240). Its complete destructor
 * FUN_00908b80 takes the objects at +0x478 and +0x470 out as its children
 * under the world's write lock, takes itself out of the game record's list
 * when there is one, then the members' destructors run last first (the
 * member's at +0x240 in line) and the base's as a tail call;
 * FUN_00908f90, slot 1, is the deleting one. The destructor is the class's
 * key function, so its file (leaf_00908b80.cpp) emits the vtable. */
class Object016b0b80 : public Object016b85e0 /* derived name */
{
  public:
    /* inlined in the creator FUN_00908970 (0x908a78 to 0x908b36): the
     * Entity's constructor out of line (0xc55320), the pathfinder's
     * (0xb32dd0), the registered defaults (the bounds one 32-byte constant,
     * dispColor and the float after it one quadword); then the Navmesh is
     * added to the record at +0x18 of the object at 0x57c9390, the
     * pathfinder set up (FUN_00b33000), the agent's settings copied from it
     * and the Navmesh put under the world */
    Object016b0b80(const Name &name)
        : Object016b85e0(name), boundsMin(1.0e9f, 1.0e9f, 1.0e9f, 1.0f),
          boundsMax(-1.0e9f, -1.0e9f, -1.0e9f, 1.0f), dispColor(0x80202060), unknown4a4(1.0f),
          creationFlags(0), userFlagType(0), debugDraw(0)
    {
        FUN_009113f0(D_57c9390->unknown18, this);
        pathfinder240.FUN_00b33000();
        const Settings016b5608 &settings = pathfinder240.getSettings();
        agentHeight = settings.unknown8;
        agentRadius = settings.unknownc;
        agentMaxClimb = settings.unknown10;
        agentMaxSlope = settings.unknown14;
        regionMinSize = settings.unknown18;
        agentDisableRadiusOnTheCliff = pathfinder240.getUnknowne0();
        idle = 0;
        FUN_00c55dd0(this, D_5938c40->world.get(), 0);
    }

    virtual ~Object016b0b80();

  private:
    /* the manager's shutdown empties each Navmesh's pathfinder (0x90d08d) */
    friend void FUN_0090cfa0(Object016b0be0 *self);

    /* the child taken out under the world's write lock: the child is read
     * before the lock is taken (`mov r14, [r15+0x478]` before `call
     * 0xd8f040`), as Object016b60b0's (leaf_00b45280.cpp) */
    void removeLocked(Object016b9108 *child) /* derived name */
    {
        D_5938c40->world->lockWrite();
        removeChild(child);
        D_5938c40->world->unlockWrite();
    }

    u8 unknown238[0x8];
    Object00b32f80 pathfinder240; /* +0x240 (derived name) */
    u8 unknown468[0x8];
    AtomicRef0045c470<Object016b9108> child470; /* +0x470 */
    AtomicRef0045c470<Object016b9108> child478; /* +0x478 */
    Float4A boundsMin;                          /* +0x480 */
    Float4A boundsMax;                          /* +0x490 */
    /* the registered fields of "Navmesh" (FUN_00909420 at 0x90b3d0: 0x4e0
     * bytes, parent Entity) */
    u32 dispColor;                            /* +0x4a0 (kind 9) */
    float unknown4a4;                         /* +0x4a4: 1.0 from the constructor */
    Ref00503fb0<Object016b9108> reference4a8; /* +0x4a8: registered "Path" */
    Name name4b0;                             /* +0x4b0: registered "pathType" */
    Name name4b4;                             /* +0x4b4: registered "subType" */
    u32 creationFlags;                        /* +0x4b8 */
    int userFlagType; /* +0x4bc (kind 0, four bytes: the constructor clears +0x4a8 to +0x4c3 as one run) */
    u32 debugDraw;                    /* +0x4c0: registered "DebugDraw" */
    float agentHeight;                /* +0x4c4 */
    float agentRadius;                /* +0x4c8 */
    float agentMaxClimb;              /* +0x4cc */
    float agentMaxSlope;              /* +0x4d0 */
    float regionMinSize;              /* +0x4d4 */
    u32 agentDisableRadiusOnTheCliff; /* +0x4d8 */
    u32 idle;                         /* +0x4dc: registered "Idle" */
};

static_assert(sizeof(Object016b0b80) == 0x4e0, "Object016b0b80");

#endif
