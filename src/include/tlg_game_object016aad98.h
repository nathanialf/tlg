/* src/include/tlg_game_object016aad98.h: the class whose vtable is at 0x16aad98
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016AAD98_H
#define TLG_GAME_OBJECT016AAD98_H

#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016a9990.h"
#include "tlg_game_target002359b0.h"

/* derived names: the class whose vtable is at 0x16aad98
 * (config/vtables.derived.base.txt, stored by FUN_00509f80 FUN_0050a0e0), 0x140 bytes
 * (`mov edi, 0x140` before operator new in its creator FUN_00509e20),
 * derived from Object016a9990, whose destructor FUN_0042ca10 its own
 * tail-calls (its creator leaves the type's record for the root's
 * constructor). The field names are the type registration's (the records
 * before the creator's registration call). Its constructor FUN_00509f80
 * and its destructor are in leaf_0050a0e0.cpp (the destructor is the
 * class's key function, so that unit emits the vtable). */
extern Type00503fb0 *D_57da568; /* derived name: the class's type */

class Object016aad98 : public Object016a9990 /* derived name */
{
  public:
    /* the object when it is of this class (its type D_57da568 or one
     * derived from it), else null */
    static Object016aad98 *cast(Object016b9108 *object) /* derived name */
    {
        return object->isKindOf(D_57da568) ? static_cast<Object016aad98 *>(object) : 0;
    }

    Object016aad98(const Name &name); /* FUN_00509f80 */
    virtual ~Object016aad98();
    /* slots 5 to 9 are the bases' (slot 9, FUN_0050a220, is matched on its
     * view); 10 on are declared here, each under the name of its slot */
    virtual void slot10(); /* derived name; FUN_0050a300 */
    virtual void slot11(); /* derived name; FUN_0050a660 */
    virtual void slot12(); /* derived name; FUN_0042d640 */
    virtual void slot13(); /* derived name; FUN_0042d650 */
    virtual void slot14(); /* derived name; 0x1af750 */
    virtual void slot15(); /* derived name; 0x1af750 */
    virtual void slot16(); /* derived name; FUN_0042d660 */

    /* +0x128: the object FUN_002359b0 sets, read without a reference */
    Target002359b0 *target() const /* derived name */
    {
        return target128.get();
    }

  private:
    Name playingAnimState;      /* +0x110: "playingAnimState" */
    Name lastPlayingAnimState;  /* +0x114: "lastPlayingAnimState" */
    int pulseMode;              /* +0x118: "pulseMode" */
    int isPulseAimComplete;     /* +0x11c: "isPulseAimComplete" */
    int unknown120;             /* +0x120: 0 from the constructor; not traced */
    float shotWaitElapesedTime; /* +0x124: "shotWaitElapesedTime" */
    /* +0x128: "CondorTailLightControl", a counted reference set by
     * exchange in the constructor, released by the destructor */
    AtomicRef0045c470<Target002359b0> target128;
    float param_shotReserveLightTime; /* +0x130: "param_shotReserveLightTime" */
    int enableDebugDisp;              /* +0x134: "enableDebugDisp" */
    u8 unknown138[0x8];
};

#endif
