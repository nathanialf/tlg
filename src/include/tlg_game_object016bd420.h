/* src/include/tlg_game_object016bd420.h: the class whose vtable is at
 * 0x16bd420, registered "FogVolume", and the one instance of the class its
 * creator adds each object to (game region; docs/TARGETS.md). The class and
 * field names in quotes are the registration's; every other name here is
 * derived. */
#ifndef TLG_GAME_OBJECT016BD420_H
#define TLG_GAME_OBJECT016BD420_H

#include "tlg_game_base016cbbf8.h"
#include "tlg_game_list0138c3b0.h"
#include "tlg_game_object016b7840.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_shared.h"
#include "tlg_simd.h"

/* derived names: the one instance of a class held at D_598c4c0 with a
 * count of its users at D_598c5fc, 0xe0 bytes (FUN_00df3b10): a volume's
 * size at +0x0, a shared buffer at +0x80, the volume's texture at +0x90 and
 * a list at +0x98 (FUN_00df3830 adds the objects it makes to it through
 * 0x13c89e0). Its constructor clears +0x10 to +0x88 (one 0x78-byte clear)
 * and makes the list empty; the texture and +0xd0 are left to the maker.
 * Its destructor drops the texture, empties the list, then the members go
 * last first (the list's block, the shared buffer). Not polymorphic as far
 * as this file reads it; the other members are not traced. */
class Manager00df3a10 /* derived name */
{
  public:
    Manager00df3a10() : unknown10(_mm_setzero_ps()), unknown20() {}

    ~Manager00df3a10()
    {
        releaseAndClear(texture90);
        list98.clear();
    }

    /* the volume's size (64 x 36 x 128, stored by FUN_00df3b10) */
    u32 width;  /* +0x0 */
    u32 height; /* +0x4 */
    u32 depth;  /* +0x8 */
    u8 unknownc[0x4];
    Vec4 unknown10;                        /* +0x10: cleared again once the texture is made */
    u64 unknown20[12];                     /* +0x20 */
    SharedRef00901550<JsUnknown> shared80; /* +0x80 */
    u8 unknown88[0x8];
    Object016b7840 *texture90;                       /* +0x90 */
    ObjectList00ce2900<LinkedEntity0138c3b0> list98; /* +0x98 */
    float unknownd0;                                 /* +0xd0: -1 once the texture is made */
    u8 unknownd4[0xc];
};

extern Manager00df3a10 *D_598c4c0; /* derived name: the instance */
extern int D_598c5fc;              /* derived name: its users */

/* derived name: an object given a reference and added to a list of the
 * instance's (the list at +0x98; FUN_00df3830 passes the object it makes;
 * leaf_013c89e0.cpp) */
void FUN_013c89e0(ObjectList00ce2900<LinkedEntity0138c3b0> *list,
                  Object016b85e0 *object); /* derived name */

/* derived names: the class whose vtable is at 0x16bd420
 * (config/vtables.derived.base.txt, stored by its creator FUN_00df3830):
 * FUN_00e10cd0 registers it (FUN_00cbb0e0 at 0xe33250: the name
 * "FogVolume", the parent "Entity", the size 0x250) with the field records
 * "flags" at +0x248 and "density" +0x24c. Its destructor's body is empty,
 * so the base destructor (0xc55550) runs as a tail call (slot 0,
 * FUN_00df39c0; slot 1, 0xdf39d0, the deleting one): the destructor is the
 * key function (leaf_00df39c0.cpp). The 16 bytes at +0x238 are the link
 * Base016d2068 of the instance's list: cleared before the vptr store
 * (0xdf394f), and FUN_013c89e0 puts the object in the list through it
 * (0x13c8adf to 0x13c8b02: the link at +0x238, the head stored as the link
 * less 0x238). */
class Object016bd420 : public LinkedEntity0138c3b0 /* derived name */
{
  public:
    /* inlined in the creator FUN_00df3830 after the base's constructor
     * (0xc55320): the link cleared, the vptr, the two registered fields in
     * one store, then the object added to the instance's list when there is
     * one (0xdf3966) */
    Object016bd420(const Name &name) : LinkedEntity0138c3b0(name), flags(0), density(0.0f)
    {
        if (D_598c4c0)
            FUN_013c89e0(&D_598c4c0->list98, this);
    }

    virtual ~Object016bd420();

  private:
    u32 flags;     /* +0x248: "flags" */
    float density; /* +0x24c: "density" */
};

#endif
