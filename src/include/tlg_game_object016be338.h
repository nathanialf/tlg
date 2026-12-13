/* src/include/tlg_game_object016be338.h: the class whose vtable is at 0x016be338 (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016BE338_H
#define TLG_GAME_OBJECT016BE338_H

#include "tlg_simd.h"
#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_buffer00d650e0.h"
#include "tlg_game_filedata00d44b30.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object0134f620.h"
#include "tlg_game_object016b9108.h"

/* derived names: the class whose vtable is at 0x16be338
 * (config/vtables.derived.base.txt, stored by its creator FUN_00e96f30
 * and its destructor FUN_00e97590), SkinCluster by its registration
 * (0x5a8da68: 0x98 bytes, FUN_00e10cd0): its destructor FUN_00e97590 ends
 * with the root's (the vtable 0x16b9108 stored, the Names at +0x10 and +0xc
 * released). */
class Object016be338 : public Object016b9108 /* derived name */
{
  public:
    /* inlined in the creator FUN_00e96f30 (0xe9703d to 0xe970e1): the two
     * arrays empty on the calling thread's heap, the weights' file data
     * empty (its header 'CDAT' first), the counts and the reference zero */
    Object016be338(const Name &name) : Object016b9108(name), numWeights(0), flags(0) {}

    virtual ~Object016be338();

  private:
    Array01343a80<Name> boneNames;            /* +0x28 (record kind 10) */
    Array01343a80<Mat4> bindPoseMatrices;     /* +0x40 (record kind 8) */
    FileData00d44b30 weights;                 /* +0x58 (record kind 11) */
    u32 numWeights;                           /* +0x88 */
    u32 flags;                                /* +0x8c */
    AtomicRef0045c470<Object016b9108> held90; /* +0x90: a counted reference */
};

#endif
