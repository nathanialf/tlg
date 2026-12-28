/* src/include/tlg_game_object016b8268.h: the class whose vtable is at
 * 0x16b8268 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B8268_H
#define TLG_GAME_OBJECT016B8268_H

#include "tlg_game_node.h"
#include "tlg_game_object01343880.h"
#include "tlg_math.h"

/* derived names: the class whose vtable is at 0x16b8268
 * (config/vtables.derived.base.txt, stored by FUN_00c1df90 FUN_013a2440
 * FUN_013a2530), derived from Object01343880: slot 5 overrides the
 * base's (FUN_00c1efc0), slot 9 is its own (FUN_00c1f060; declared, their
 * bodies are not members yet). 0x60 bytes (`mov edi,
 * 0x60` before operator new in the creator). Its own fields are traced
 * where its creator FUN_00c1df90 sets them and its destructor FUN_013a2440
 * tears them down. */
class Object016b8268 : public Object01343880 /* derived name */
{
  public:
    /* inlined in the creator: the base built from the name, the vptr, the 24 bytes from +0x34
     * cleared (`vmovdqu [r15+0x34], xmm0; mov qword [r15+0x44], 0`: an int,
     * the two names, an int and two floats, a run of zero stores made one
     * memset), the four floats at +0x4c from the constants at 0x15437e0 (1, 0,
     * 0, 1) in one store, `mov dword [r15+0x5c], 0` */
    Object016b8268(const Name &name)
        : Object01343880(name), type34(0), lookAtOffset(0.0f, 0.0f, 0.0f, 1.0f),
          baseOffset(0.0f, 0.0f, 1.0f, 0.0f)
    {
    }

    virtual ~Object016b8268();
    /* slot 5, FUN_00c1efc0: named as the base's slot is (an override
     * carries the base's name); not traced */
    virtual int FUN_000058a0(Object016b85e0 *node);
    /* slot 9, FUN_00c1f060 (leaf_00c1f060.cpp): the camera that holds it
     * placed at the base and turned to what it looks at */
    virtual void slot9(); /* derived name */

  private:
    int type34;          /* +0x34: registered "type": 0 "FreeCamera", 1 "FollowCamera" */
    Name lookAtNode;     /* +0x38: the node looked at, none for the world's origin; derived name */
    Name baseNode;       /* +0x3c: the node the camera stands by, likewise; derived name */
    Float4 lookAtOffset; /* +0x40: registered; from the node looked at */
    Float4 baseOffset;   /* +0x50: registered; from the base */
};

/* derived name: the complete destructor FUN_013a2440: the body is empty; the
 * members are released, last first, then the base's destructor is inlined.
 * FUN_013a2530, slot 1, is the deleting one and holds this one inlined.
 * Defined here, so the unit that creates the object (leaf_00c1df90.cpp)
 * emits the vtable and both destructors. */
inline Object016b8268::~Object016b8268() {}

#endif
