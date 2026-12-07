/* src/include/tlg_game_object016b0b80.h: the class whose vtable is at
 * 0x16b0b80 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B0B80_H
#define TLG_GAME_OBJECT016B0B80_H

#include "tlg_game_array.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object00b32f80.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_objects057c9390.h"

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
    virtual ~Object016b0b80();

  private:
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
    u8 unknown480[0x28];
    Ref00503fb0<Object016b9108> reference4a8; /* +0x4a8 */
    Name name4b0;                             /* +0x4b0 */
    Name name4b4;                             /* +0x4b4 */
    u8 unknown4b8[0x28];
};

#endif
