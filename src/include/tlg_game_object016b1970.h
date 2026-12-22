/* src/include/tlg_game_object016b1970.h: the class whose vtable is at
 * 0x16b1970 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B1970_H
#define TLG_GAME_OBJECT016B1970_H

#include "tlg_game_node.h"
#include "tlg_game_object01343880.h"
#include "tlg_game_rigidbodyext.h"

/* derived names: the class whose vtable is at 0x16b1970, registered as
 * "AttachBodyExt" (FUN_009f4a10, 0x9f5147: the parent "EntityExt", the size
 * 0x48, the fields "flag" at +0x34 and "RigidBodyExt" at +0x38)
 * (config/vtables.derived.base.txt, stored by FUN_009f4890 FUN_009f52f0
 * FUN_009f5490), derived from Object01343880: slots 5 and 7 override
 * the base's (FUN_009f54b0, FUN_009f5520; declared, their bodies are not
 * members yet). 0x48 bytes (`mov edi,
 * 0x48` before operator new in the creator). Its own fields are traced
 * where its creator FUN_009f4890 sets them and its destructor FUN_009f52f0
 * tears them down. The destructor is the class's key function
 * (leaf_009f52f0.cpp), so that unit emits the vtable: defined inline it stays a
 * function of its own that the vtable's two destructors call. */
class Object016b1970 : public Object01343880 /* derived name */
{
  public:
    /* inlined in the creator: the base built from the name, the vptr, the 20 bytes from +0x34 to
     * the object's end cleared (`vmovdqu [r15+0x34], xmm0; mov dword
     * [r15+0x44], 0`, the second the upper half of the last reference): an int
     * and the two references, a run of zero stores the compiler made one
     * 20-byte memset */
    Object016b1970(const Name &name) : Object01343880(name), flag(0) {}

    virtual ~Object016b1970();
    /* slot 5, FUN_009f54b0: named as the base's slot is (an override
     * carries the base's name); not traced */
    virtual int FUN_000058a0(Object016b85e0 *node);
    /* slot 7, FUN_009f5520: named as the base's slot is (an override
     * carries the base's name); not traced */
    virtual void FUN_001af750();

    /* +0x34: "flag", zero from the constructor; the low two bits are 2 for a
     * component whose node follows the body at +0x38 (FUN_01333b70, 0x1333cb9) */
    int flag;
    /* +0x38: "RigidBodyExt", the body the node is attached to; empty from
     * the constructor, released by the destructor */
    Ref00503fb0<RigidBodyExt> body;
    /* +0x40: the node's own component of that type, looked up again by
     * FUN_009f5540 (0x1333cda); empty from the constructor, released by the
     * destructor */
    Ref00503fb0<Object016b9108> held40;
};

#endif
