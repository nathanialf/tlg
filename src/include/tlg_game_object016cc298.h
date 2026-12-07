/* src/include/tlg_game_object016cc298.h: the class whose vtable is at
 * 0x16cc298 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016CC298_H
#define TLG_GAME_OBJECT016CC298_H

#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016cc308.h"

/* derived names: the class whose vtable is at 0x16cc298
 * (config/vtables.derived.base.txt, stored by FUN_00879080 FUN_01373240
 * FUN_01373330), derived from Object016b9108. 0x38 bytes (`mov edi,
 * 0x38` before operator new in the creator). Its type is the one
 * FUN_0087afb0 registers as "OpeningCreditParam" (FUN_00cbb0e0 at
 * 0x87b95b, the record D_581e410 its creator leaves for the constructor:
 * the size 0x38), the fields below under the registration's names; the
 * elements of MenuManagerSetting's arrays at +0x28 and +0x40
 * (Object016cc340). */
class Object016cc298 : public Object016b9108 /* derived name */
{
  public:
    /* inlined in the creator: the base built from the name, the vptr, 16 bytes cleared at +0x24
     * in one store (a name, an int, a name, an int), `mov dword [r15+0x34], 0` */
    Object016cc298(const Name &name) : Object016b9108(name), startDemoPlayTime(0), pos() {}

    virtual ~Object016cc298();

    Name startDemoStateName; /* +0x24: "startDemoStateName" */
    float startDemoPlayTime; /* +0x28: "startDemoPlayTime" */
    Name creditEntityName;   /* +0x2c: "creditEntityName" */
    Vec2 pos;                /* +0x30: "posX", "posY" */
};

/* derived name: the complete destructor FUN_01373240: the body is empty; the
 * members are released, last first, then the base's destructor is inlined.
 * FUN_01373330, slot 1, is the deleting one and holds this one inlined.
 * Defined here, so the unit that creates the object (leaf_00879080.cpp)
 * emits the vtable and both destructors. */
inline Object016cc298::~Object016cc298() {}

#endif
