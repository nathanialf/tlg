/* src/include/tlg_game_object016b7108.h: the class whose vtable is at
 * 0x16b7108 (game region; docs/TARGETS.md). derived names throughout. */
#ifndef TLG_GAME_OBJECT016B7108_H
#define TLG_GAME_OBJECT016B7108_H

#include "tlg_types.h"
#include "tlg_game_object016b7670.h"
#include "tlg_game_jsrender.h"
#include "tlg_game_jsshaderresourceview.h"
#include "tlg_game_shared.h"

class JsContext;
class Object016baa48;

/* derived names: the class whose vtable is at 0x16b7108
 * (config/vtables.derived.base.txt; built by FUN_008f4020 and others), over
 * Object016b7670, holding three render objects (+0x20, +0x28, +0x30). Its
 * complete destructor (0xb893e0) clears the pointer at +0x38 and the int at
 * +0x40, drops the shared objects at +0x28, +0x30 and +0x20 in that order,
 * then runs the base's. The other fields are not traced. */
class Object016b7108 : public Object016b7670 /* derived name */
{
  public:
    /* the creators' inlined constructor (0xb8a27e to 0xb8a2ad: the base's
     * FUN_00bc3620, the vptr, 32 bytes of zeros at +0x20 and the int at
     * +0x40) */
    Object016b7108()
        : shared20(0), shaderResourceView(0), unorderedAccessView(0), unknown38(0), unknown40(0)
    {
    }

    virtual ~Object016b7108();

    JsShaderResourceView *getShaderResourceView() const /* derived name */
    {
        return shaderResourceView;
    }

    JsUnorderedAccessView *getUnorderedAccessView() const /* derived name */
    {
        return unorderedAccessView;
    }

    /* derived name: the source's data copied into the resource at +0x20
     * through the context, once per renderer stamp (leaf_00b8a310.cpp) */
    void FUN_00b89d00(JsContext *context, const Object016baa48 *source, int unknown3);

  private:
    JsUnknown *shared20; /* +0x20 */
    /* +0x28: written by FUN_013217d0, the view's creator (FUN_00b89580
     * passes it `lea r13, [rbx+0x28]`) */
    JsShaderResourceView *shaderResourceView; /* derived name */
    /* +0x30: written by FUN_01324860, the unordered access view's creator
     * (FUN_00b89580 passes it `lea r12, [rbx+0x30]`) */
    JsUnorderedAccessView *unorderedAccessView; /* derived name */
    void *unknown38;                            /* +0x38 */
    int unknown40;                              /* +0x40 */
};

#endif
