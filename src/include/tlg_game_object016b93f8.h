/* src/include/tlg_game_object016b93f8.h: the class whose vtable is at
 * 0x16b93f8 (game region; docs/TARGETS.md), moved from leaf_00cd8720.cpp for
 * the class over it at 0x16be490 (leaf_00e98f30.cpp). Every name here is
 * derived. */
#ifndef TLG_GAME_OBJECT016B93F8_H
#define TLG_GAME_OBJECT016B93F8_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_collector00ce2470.h"
#include "tlg_game_mutex.h"
#include "tlg_game_node.h"
#include "tlg_game_object00ccfd00.h"
#include "tlg_game_object00cef230.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016b9108_inline.h"
#include "tlg_game_object016b9330.h"
#include "tlg_game_object016b9958.h"
#include "tlg_game_object016b8c00.h"
#include "tlg_game_objectlist.h"
#include "tlg_game_readlock.h"
#include "tlg_game_target00cf8210.h"

class Component00ce4190; /* derived name: the components with a material object, not traced */

/* derived names: the class whose vtable is at 0x16b93f8
 * (config/vtables.derived.base.txt, stored by its constructor FUN_00cd7ee0
 * and its destructor FUN_00cd8720), with no base whose destructor does
 * anything: the queue at +0xb0 of the object at 0x5938c40, which
 * tlg_game_object01388080.h's CommandQueue05938c40 is a view of. Its
 * fields are typed from the constructor's stores, the destructor, slot 4
 * (FUN_00cd9230) and that view's readers. 0x3e0 bytes: the class over it
 * (tlg_game_object016be490.h) starts there. */
class Object016b93f8 /* derived name */
{
  public:
    Object016b93f8();
    virtual ~Object016b93f8();

    /* cleared with the first list (one clear from +0x8 to +0x57, 0xcd7f11);
     * the one at +0x20 is the callback that view calls */
    void *unknown8[5];
    /* the lists of the physics components, ten one after the other (the
     * first four by the component's physicsType, FUN_00ce2500; the shapes'
     * two, tlg_game_collector00ce2470.h; the motors' at +0x1b8,
     * FUN_00ce2780) */
    ObjectList00ce2900<PhysicsExt> objects30;               /* +0x30 */
    ObjectList00ce2900<CharacterProxyExt> characterProxies; /* +0x68 */
    ObjectList00ce2900<PhysicsExt> objectsa0;               /* +0xa0 */
    ObjectList00ce2900<PhysicsExt> constraints;             /* +0xd8 */
    ObjectList00ce2900<PhysicsShape> shapes110;             /* +0x110 */
    ObjectList00ce2900<PhysicsShape> shapes148;             /* +0x148 */
    ObjectList00ce2900<Component00ce4190> materials;        /* +0x180: added to by 0xce46d0 */
    ObjectList00ce2900<Object016b9330> objects1b8;          /* +0x1b8 */
    ObjectList00ce2900<Object00ccfd00> objects1f0;          /* +0x1f0 */
    ObjectList00ce2900<Object016d2068> objects228;          /* +0x228 */
    Ref00503fb0<Object016b9958> physicsWorld;               /* +0x260 */
    /* +0x268: the physics record, its world at +0x38 (FUN_00ea1330 reads
     * it as Record00eb2af0's is read, `mov r8, [rax+0x38]` at 0xea1358);
     * tested by FUN_00e9a360 and FUN_00ea2bb0 */
    Record00eb2af0 *unknown268;
    /* what the object at +0x370 made, each list handed back whole by slot
     * 4 through the remover of its class (0xcdb184 to 0xcdb309,
     * leaf_013b0460.cpp) */
    Array01343a80<Object00cef230 *> bodies270;    /* +0x270: room for 0x1000 */
    Array01343a80<Object00cef230 *> bodies288;    /* +0x288: room for 0x800 */
    Array01343a80<Object00cef230 *> bodies2a0;    /* +0x2a0 */
    Array01343a80<Object00cef210 *> shapeObjects; /* +0x2b8: room for 0x1000 */
    Array01343a80<Object00cef1f0 *> objects2d0;   /* +0x2d0 */
    Array01343a80<Object00cef280 *> motorObjects; /* +0x2e8 */
    Array01343a80<Object00cef2a0 *> objects300;   /* +0x300 */
    Array01343a80<Object00cef230 *> bodies318;    /* +0x318 */
    Mutex013847e0 mutex330;                       /* +0x330: "_physics" */
    Mutex013847e0 mutex348;                       /* +0x348: "_physicsOp" */
    ReadLock01331c10 readers;                     /* +0x360 */
    Ref00503fb0<Owner05943280> heap;              /* +0x368: the heap named "physics" */
    Target00cf8210 *unknown370;                   /* +0x370 */
    Ref00503fb0<Object016b9108> attributes;       /* +0x378: the PhysicsAttributeLib (slot 9) */
    /* the block the commands are built in, in two halves (0xcdb517 to
     * 0xcdb55e: the half switched, the bytes used cleared) */
    void *block;    /* +0x380 */
    void *cursor;   /* +0x388: the half being filled */
    u32 used;       /* +0x390 */
    u32 capacity;   /* +0x394 */
    u32 halfOffset; /* +0x398 */
    float step39c;  /* +0x39c: a thirtieth of a second */
    float unknown3a0;
    float unknown3a4;
    float unknown3a8;
    float unknown3ac;
    int unknown3b0;
    int unknown3b4;
    int unknown3b8;
    int unknown3bc;                         /* +0x3bc: raised at 0xce1b88, cleared at 0xcdde6b */
    u8 unknown3c0[0x8];                     /* not set by the constructor */
    Array01343a80<Entry05938c40 *> entries; /* +0x3c8 */
};

static_assert(__builtin_offsetof(Object016b93f8, physicsWorld) == 0x260,
              "Object016b93f8::physicsWorld");
static_assert(__builtin_offsetof(Object016b93f8, mutex330) == 0x330, "Object016b93f8::mutex330");
static_assert(__builtin_offsetof(Object016b93f8, entries) == 0x3c8, "Object016b93f8::entries");
static_assert(sizeof(Object016b93f8) == 0x3e0, "sizeof(Object016b93f8)");

#endif
