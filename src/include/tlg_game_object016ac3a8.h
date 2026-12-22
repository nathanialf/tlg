/* src/include/tlg_game_object016ac3a8.h: the class whose vtable is at 0x016ac3a8 (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016AC3A8_H
#define TLG_GAME_OBJECT016AC3A8_H

#include "tlg_game_object01388080.h"
#include "tlg_game_object016aed28.h"

/* derived names: the class whose vtable is at 0x16ac3a8
 * (config/vtables.derived.base.txt, stored by its constructor FUN_00684a90
 * and its complete destructor FUN_00685840), over Object016aed28. Its
 * fields are traced where the destructor tears them down: two names. */
class Object016ac3a8 : public Object016aed28 /* derived name */
{
  public:
    /* inlined into the creator FUN_00684a90 after the base's 0x83dcb0: the
     * 0x30 bytes from +0x580 zero (two overlapping 32-byte stores, 0x684bb2
     * and 0x684bbb) */
    Object016ac3a8(const Name &name)
        : Object016aed28(name), radiusIn(0.0f), radiusOut(0.0f), attr(0), target(0), type(0),
          unknown59c(0), unknown5a0(0), status(0), parent5a8(0)
    {
    }

    virtual ~Object016ac3a8();

    /* the child taken out under the world's write lock: the child is read
     * before the lock is taken (`mov r14, [rbx+0x2a0]` before `call
     * 0xd8f040`) */
    void removeLocked(Object016b9108 *child) /* derived name */
    {
        D_5938c40->world->lockWrite();
        removeChild(child);
        D_5938c40->world->unlockWrite();
    }

    float radiusIn;     /* +0x580: registered */
    float radiusOut;    /* +0x584: registered */
    Name skeletonName;  /* +0x588: registered */
    Name boneAssetName; /* +0x58c: registered */
    int attr;           /* +0x590: registered */
    int target;         /* +0x594: registered */
    int type;           /* +0x598: registered */
    int unknown59c;     /* +0x59c */
    int unknown5a0;     /* +0x5a0 */
    int status;         /* +0x5a4: registered */
    /* +0x5a8: the node it is taken from while the volumes are saved and put
     * under again (0x619436, 0x619fad) */
    Object016b85e0 *parent5a8; /* derived name */
};

/* derived name: the type of Object016ac3a8, registered "GcObjectVolume"
 * (0x5b0 bytes, parent Volume, FUN_005fb1d0 0x5fd35c) */
extern Type00503fb0 *D_58136c8;

#endif
