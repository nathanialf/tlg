/* src/include/tlg_game_object016b3de8.h: the class whose vtable is at 0x016b3de8 (game region;
 * docs/TARGETS.md). debugOutputPose is the registration's; every other name is derived. */
#ifndef TLG_GAME_OBJECT016B3DE8_H
#define TLG_GAME_OBJECT016B3DE8_H

#include "tlg_game_node.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108kind.h"

/* derived names: the class whose vtable is at 0x16b8188
 * (config/vtables.derived.base.txt), derived from Object016b9108: a
 * counted reference at +0x28 and an array of counted references at +0x30 whose elements its destructor's body
 * releases, the block kept for the array's own destructor (0x134f620).
 * FUN_00ae8330, slot 1, is the deleting destructor. The other fields are not
 * traced. */
class Object016b3de8 : public Object016b9108Kind /* derived name */
{
  public:
    /* inlined in the creator FUN_00ae7f80: the base built from the name, the
     * vptr, the reference null, the array cleared with its owner index and its
     * lock free, then the body's kind 0x41 and debugOutputPose zero
     * (0xae80da to 0xae80ed) */
    Object016b3de8(const Name &name) : Object016b9108Kind(name)
    {
        kind = 0x41;
        debugOutputPose = 0;
    }

    virtual ~Object016b3de8();

  private:
    Ref00503fb0<Object016b9108> held28;                   /* +0x28 */
    Array01343a80<Ref00503fb0<Object016b9108>> unknown30; /* +0x30 */
    int debugOutputPose; /* +0x48: registered (CustomAnimationAddN, regs FUN_005ccd60 0x5cf47d) */
    u8 unknown4c[0x4];   /* not traced */
};

/* derived name: the type of Object016b3de8 (CustomAnimationAddN) */
extern Type00503fb0 *D_582e868;

#endif
