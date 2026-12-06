/* src/include/tlg_game_object00bc3b10.h: the class whose vtable is at
 * 0x16b76b0, derived from Object016b7670 (game region; docs/TARGETS.md).
 * Every name here is derived. */
#ifndef TLG_GAME_OBJECT00BC3B10_H
#define TLG_GAME_OBJECT00BC3B10_H

#include "tlg_game_counted00bd7e30.h"
#include "tlg_game_object016b7670.h"
#include "tlg_game_shared.h"

/* derived names: the class whose vtable is at 0x16b76b0
 * (config/vtables.derived.base.txt; stored also by FUN_00df9930 and
 * FUN_00dfca70). Its complete destructor FUN_00bc3b10 (leaf_00bc3b10.cpp)
 * and its deleting one FUN_00bc3d70, slot 1, release what it holds
 * (FUN_00bc3b40, leaf_00bc3b40.cpp), as FUN_00bc3da0 does before it makes
 * the objects again: six references to counted objects at +0x20 to +0x48
 * and six to shared objects at +0x50 to +0x78, each pair dropped together,
 * then the pointer at +0x80 and the int at +0x88 cleared; the references are
 * plain pointers, which the destructor does not drop itself. The objects'
 * classes and the other fields are not traced. */
class Object00bc3b10 : public Object016b7670 /* derived name */
{
  public:
    /* inlined by its maker FUN_00df9930: the base's constructor, then every
     * reference and the fields after them zero (+0x20 to +0x8c) */
    Object00bc3b10()
        : counted20(0), counted28(0), counted30(0), counted38(0), counted40(0), counted48(0),
          shared50(0), shared58(0), shared60(0), shared68(0), shared70(0), shared78(0),
          unknown80(0), unknown88(0)
    {
    }

    virtual ~Object00bc3b10();

    void releaseResources(); /* derived name */

    /* derived name: what it holds made again (releaseResources() first)
     * for a count of formats from a table at a size; the last two are not
     * traced (FUN_00df9930 passes 0 and 0xa8) */
    void FUN_00bc3da0(const u32 *formats, u32 count, u32 width, u32 height, u32 unknown, u32 flags);

  private:
    Counted00bd7e30 *counted20; /* +0x20 */
    Counted00bd7e30 *counted28; /* +0x28 */
    Counted00bd7e30 *counted30; /* +0x30 */
    Counted00bd7e30 *counted38; /* +0x38 */
    Counted00bd7e30 *counted40; /* +0x40 */
    Counted00bd7e30 *counted48; /* +0x48 */
    JsUnknown *shared50;        /* +0x50 */
    JsUnknown *shared58;        /* +0x58 */
    JsUnknown *shared60;        /* +0x60 */
    JsUnknown *shared68;        /* +0x68 */
    JsUnknown *shared70;        /* +0x70 */
    JsUnknown *shared78;        /* +0x78 */
    void *unknown80;            /* +0x80 */
    int unknown88;              /* +0x88 */
};

#endif
