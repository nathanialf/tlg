/* src/include/tlg_game_object016b9f78.h: the class whose vtable is at
 * 0x16b9f78, registered as "RagdollController" (game region;
 * docs/TARGETS.md). The field names are the registration's (FUN_00d15970,
 * 0xd19c44: 0x88 bytes, parent "RagdollExt"); every other name is derived. */
#ifndef TLG_GAME_OBJECT016B9F78_H
#define TLG_GAME_OBJECT016B9F78_H

#include "tlg_types.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_node.h"
#include "tlg_game_object016ba058.h"
#include "tlg_game_object016d21d8.h"

/* derived names: the class whose vtable is at 0x16b9f78
 * (config/vtables.derived.base.txt, stored by its creator FUN_00d11040 and
 * its destructor FUN_00d11330), derived from Object016ba058 (RagdollExt,
 * whose destructor is 0xd157e0). The destructor is the class's key function
 * (leaf_00d11330.cpp). */
class Object016b9f78 : public Object016ba058 /* derived name */
{
  public:
    /* inlined in the creator FUN_00d11040 after RagdollExt's (the object
     * handed to the holder, `call 0xd1da80` at 0xd11194): the vptr, the
     * members in their order (motionType 2), the array with its heap and its
     * lock free, then the base's priority set to 0 again (0xd111f1) */
    Object016b9f78(const Name &name)
        : Object016ba058(name), kinematicTargetFilter(0), motionControlType(0), debugFlags(0),
          debugPropsFlags(0), debugMotionControlType(0), motionType(2)
    {
        priority = 0;
    }

    virtual ~Object016b9f78();

    /* the registered "rdNodePropertyWriters" (+0x60), one writer for each RdNode of the
     * ragdoll: sized and filled in line by FUN_00719c40 (0x71a1b5 to 0x71a402) and indexed
     * in line by FUN_00786cb0 (0x78b32a) */
    RefArray0134f620<Object016d21d8> &writers() /* derived name */
    {
        return rdNodePropertyWriters;
    }

  private:
    u32 kinematicTargetFilter;  /* +0x48 */
    int motionControlType;      /* +0x4c */
    u32 debugFlags;             /* +0x50 */
    u32 debugPropsFlags;        /* +0x54 */
    int debugMotionControlType; /* +0x58 */
    int motionType;             /* +0x5c */
    /* +0x60, +0x78, +0x80: the three registered "RdNodePropertyWriter";
     * the destructor tears the array down (`lea rdi, [rbx+0x60]; call
     * 0x134f620`) and releases the two references (the pointer cleared,
     * `cmp dword [r+8], 0xdeadc0de`, the count dropped) */
    RefArray0134f620<Object016d21d8> rdNodePropertyWriters;

  public:
    /* +0x78, +0x80: the registered "ragdollPropertyWriter" and "debugPropertyWriter" (facts:
     * leaf_00d15970.cpp's registration), each of the writers' class; public: FUN_00719c40, a
     * member of another class, makes and names both (0x71a4e0 to 0x71a5f5, 0x71a647 on) */
    Ref00503fb0<Object016d21d8> ragdollPropertyWriter;
    Ref00503fb0<Object016d21d8> debugPropertyWriter;
};

static_assert(sizeof(Object016b9f78) == 0x88, "Object016b9f78: the registered size");

#endif
