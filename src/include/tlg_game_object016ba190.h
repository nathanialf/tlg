/* src/include/tlg_game_object016ba190.h: the class whose vtable is at
 * 0x16ba190, the registered "RenderExt" (game region; docs/TARGETS.md).
 * Field names are the registration's; every other name here is derived. */
#ifndef TLG_GAME_OBJECT016BA190_H
#define TLG_GAME_OBJECT016BA190_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object01343880.h"
#include "tlg_math.h"

/* derived names: the class whose vtable is at 0x16ba190
 * (config/vtables.derived.base.txt, stored by FUN_00d23490 FUN_00d237d0),
 * derived from Object01343880: its constructor calls Object016b9108's with
 * the name, clears +0x28 and +0x30 and only then stores its vptr
 * (0xd234c3, 0xd234cb, 0xd234d5), as the classes over Object01343880 do;
 * slots 5 and 6 are 0x58a0 and 0x1343880. The executable registers it as
 * "RenderExt" (the type at 0x5948180, registered by FUN_00d1ffc0 at
 * 0xd232e5: 0x100 bytes, parent "EntityExt"; the pool's lock at 0x5948194
 * and the list at 0x5948488 lie beside that type): the field names below
 * are the registration's. Its data end at +0xf8 (the class at 0x16ba730 over
 * it has its first member there, 0xd4d3db, after `call 0xd23490`); with its
 * 16-byte boxes it is 0x100 bytes, the registered size, and a pool's block
 * is 0x108 (FUN_00d1fb50: a free block's link at +0x100). Its classes in the
 * tree: Object00c254e0 ("DebugMesh") and Object016a76f8 ("DebugGeometry")
 * of tlg_game_object013d35e0.h, Object016ba730 (tlg_game_object016ba730.h).
 * The pools of tlg_game_object013d35e0.h derive from it (0x204080: 0x540
 * bytes, `call 0xd23490` at 0x204188). */
class Object016ba190 : public Object01343880 /* derived name */
{
  public:
    Object016ba190(const Name &name); /* FUN_00d23490 */
    virtual ~Object016ba190();

    /* derived name: the geometry at +0x88 when it is set, else the one at
     * +0x80 (0xd2d47e; slot 6 of the class at 0x16b9048 and of
     * Object016b8db8) */
    const AtomicRef0045c470<Object016b9108> &geometry() const
    {
        return held88.get() ? held88 : held80;
    }

    /* +0x34: zero from the constructor (one 16-byte store of 0, 0, -1, 0
     * over +0x34 to +0x40, 0xd2357a); made 1 by the constructor of the
     * class at 0x16ba730 (0xd4d4c6); not traced */
    int unknown34;
    /* +0x38: bit 17 set by the constructor of the class at 0x16ba730 (`or
     * byte [r14+0x3a], 2` at 0xd4d4df), bit 4 by FUN_002054d0 */
    unsigned renderableFlags;
    /* +0x3c: the object's place in the list of every object of the class
     * (D_5948488), ~0 when not in it: the destructor takes it out under the
     * list's lock, the last one moved into its place (0xd23816 to
     * 0xd23925) */
    unsigned listIndex; /* derived name */
    int decalId;        /* +0x40: zero from the constructor */
    unsigned category;  /* +0x44 */
    /* +0x48: zero from the constructor (0xd2356c); a pool's constructor
     * makes it 16 (0x20418d), and its holders 16 less the pool's bit 1 at
     * +0x100 before they close the pool (0x325f1a) */
    int layer;
    int unknown4c;             /* +0x4c: zero from the constructor (0xd23599) */
    unsigned baseVertexIndex;  /* +0x50 */
    unsigned baseElemIndex;    /* +0x54 */
    unsigned numVerts;         /* +0x58 */
    unsigned numElems;         /* +0x5c: the four zero, one 16-byte store (0xd2358d) */
    unsigned shapeIndex;       /* +0x60: ~0 from the constructor */
    float shadowBiasCanceller; /* +0x64: zero from the constructor */
    /* +0x68: the registration's "RenderBatch" array of references with its
     * lock (+0x7c cleared, 0xd23500), released by the destructor last
     * (0xd23d40 on) */
    Array01343a80<AtomicRef0045c470<Object016b9108>> references68;
    /* +0x80 to +0xa8: six references the destructor releases last first,
     * registered as two "GeometryBuffer" (+0x80, +0x88), a third (+0x90),
     * a "ModifierTarget" (+0x98), an "InstanceBuffer2" (+0xa0) and a
     * "StreamBuffer" (+0xa8); the one at +0x98 is asked its slot 15 first
     * when its +0x38 is set (0xd237fd) */
    AtomicRef0045c470<Object016b9108> held80;
    AtomicRef0045c470<Object016b9108> held88;
    AtomicRef0045c470<Object016b9108> held90;
    AtomicRef0045c470<Object016b9108> held98;
    AtomicRef0045c470<Object016b9108> helda0;
    AtomicRef0045c470<Object016b9108> helda8;
    unsigned cascadeFlagSunIndexMask; /* +0xb0: zero from the constructor */
    u8 unknownb4[0xc];
    /* +0xc0, +0xd0: the box, (1e9, 1e9, 1e9, 1) and (-1e9, -1e9, -1e9, 1)
     * from the constructor (one 32-byte constant, 0xd2351b); read with
     * aligned moves (0xd2d09f, 0xd2d0ac) */
    Float4A bboxMin;
    Float4A bboxMax;
    /* +0xe0: the registration's "ObjectArray": references with their lock
     * (+0xf4 cleared, 0xd23562), which the destructor releases first, each slot cleared before its release (0xd2392d to
     * 0xd23a2b) */
    Array01343a80<AtomicRef0045c470<Object016b9108>> referencese0;
};

static_assert(sizeof(Object016ba190) == 0x100, "Object016ba190: the registered size");
static_assert(__builtin_offsetof(Object016ba190, renderableFlags) == 0x38 &&
                  __builtin_offsetof(Object016ba190, decalId) == 0x40 &&
                  __builtin_offsetof(Object016ba190, category) == 0x44 &&
                  __builtin_offsetof(Object016ba190, layer) == 0x48 &&
                  __builtin_offsetof(Object016ba190, baseVertexIndex) == 0x50 &&
                  __builtin_offsetof(Object016ba190, baseElemIndex) == 0x54 &&
                  __builtin_offsetof(Object016ba190, numVerts) == 0x58 &&
                  __builtin_offsetof(Object016ba190, numElems) == 0x5c &&
                  __builtin_offsetof(Object016ba190, shapeIndex) == 0x60 &&
                  __builtin_offsetof(Object016ba190, shadowBiasCanceller) == 0x64 &&
                  __builtin_offsetof(Object016ba190, references68) == 0x68 &&
                  __builtin_offsetof(Object016ba190, helda8) == 0xa8 &&
                  __builtin_offsetof(Object016ba190, cascadeFlagSunIndexMask) == 0xb0 &&
                  __builtin_offsetof(Object016ba190, bboxMin) == 0xc0 &&
                  __builtin_offsetof(Object016ba190, bboxMax) == 0xd0 &&
                  __builtin_offsetof(Object016ba190, referencese0) == 0xe0,
              "Object016ba190: the registered offsets");

/* derived name: takes a block from the class's pool under the pool's own
 * spin lock (0x5948194), growing the pool by an allocation of count times
 * size plus 0x10 bytes when it is empty; the block's next link is at +0x100 */
void *FUN_00d1fb50();

#endif
