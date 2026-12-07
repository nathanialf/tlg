/* src/include/tlg_game_object016b7148.h: the class whose vtable is at
 * 0x16b7148 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B7148_H
#define TLG_GAME_OBJECT016B7148_H

#include "tlg_game_jsrender.h"
#include "tlg_game_object016d01a8.h"
#include "tlg_game_shared.h"

class Object00d24340; /* tlg_game_object00d24340.h */
class Object016bd3b0; /* derived name */

/* derived names: the class whose vtable is at 0x16b7148
 * (config/vtables.derived.base.txt, stored by its constructor FUN_00b8c400
 * and its complete destructor FUN_00b8e610), derived from Object016d01a8
 * (FUN_00b8e610 ends `jmp 0x139dbd0`, that class's destructor; FUN_00b8c400
 * stores both vtables). FUN_00b91200, slot 1, is the deleting destructor.
 * The destructor releases (FUN_00bc1a50 called at 0xb8eedb with the object
 * itself, and by FUN_00b91750 at 0xb91ad6; FUN_00bc15b0 at 0xb8ec08, and by
 * FUN_00b997d0 at 0xb99dcf) ten references to shared objects at +0x3b70 to
 * +0x3bb8 (the sampler states FUN_00bc0830 makes), three sets of four at +0x4118, +0x4138 and +0x4158 and nine more
 * at +0x4178 to +0x41b8, the objects' class not traced. The other fields
 * are not traced. */
class Object016b7148 : public Object016d01a8 /* derived name */
{
  public:
    virtual ~Object016b7148();

    void releaseShared();     /* derived name */
    void releaseSharedSets(); /* derived name */
    /* FUN_00bc0830 (leaf_00bc0830.cpp): the ten sampler states made */
    void createSamplers(); /* derived name */
    /* FUN_00b981a0 (ComputeInterface.cpp), slot 12: the compute interface
     * at +0x87a8, made on first use */
    Object016bd3b0 *getComputeInterface(); /* derived name */
    /* FUN_00bc2d20 (leaf_00bc2d20.cpp), slot 8 */
    void prepare(Object00d24340 *object); /* derived name */

  private:
    u8 unknown298[0x38d8];
    SharedRef00901550<JsUnknown> shared3b70; /* +0x3b70 */
    SharedRef00901550<JsUnknown> shared3b78; /* +0x3b78 */
    SharedRef00901550<JsUnknown> shared3b80; /* +0x3b80 */
    SharedRef00901550<JsUnknown> shared3b88; /* +0x3b88 */
    SharedRef00901550<JsUnknown> shared3b90; /* +0x3b90 */
    SharedRef00901550<JsUnknown> shared3b98; /* +0x3b98 */
    SharedRef00901550<JsUnknown> shared3ba0; /* +0x3ba0 */
    SharedRef00901550<JsUnknown> shared3ba8; /* +0x3ba8 */
    SharedRef00901550<JsUnknown> shared3bb0; /* +0x3bb0 */
    SharedRef00901550<JsUnknown> shared3bb8; /* +0x3bb8 */
    u8 unknown3bc0[0x558];
    SharedRef00901550<JsUnknown> sharedA[4]; /* +0x4118 */
    SharedRef00901550<JsUnknown> sharedB[4]; /* +0x4138 */
    SharedRef00901550<JsUnknown> sharedC[4]; /* +0x4158 */
    SharedRef00901550<JsUnknown> shared4178; /* +0x4178 */
    SharedRef00901550<JsUnknown> shared4180; /* +0x4180 */
    SharedRef00901550<JsUnknown> shared4188; /* +0x4188 */
    SharedRef00901550<JsUnknown> shared4190; /* +0x4190 */
    SharedRef00901550<JsUnknown> shared4198; /* +0x4198 */
    SharedRef00901550<JsUnknown> shared41a0; /* +0x41a0 */
    SharedRef00901550<JsUnknown> shared41a8; /* +0x41a8 */
    SharedRef00901550<JsUnknown> shared41b0; /* +0x41b0 */
    SharedRef00901550<JsUnknown> shared41b8; /* +0x41b8 */
    u8 unknown41c0[0x87a8 - 0x41c0];
    Object016bd3b0 *computeInterface; /* +0x87a8 */
};

#endif
