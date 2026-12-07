/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
/* The device context's inline header as this unit's checks name it
 * (0x15bf318: included from render/dev/). */
#define JS_DEVICE_CONTEXT_INLINE_H /* derived name */                                              \
    "D:\\trico\\engine\\anzu\\engine_src\\render\\dev/../ps4/JsDeviceContextInline.h"

#include "tlg_types.h"

#include "tlg_game_jsbuffer.h"
#include "tlg_game_jsdevicecontext.h"
#include "tlg_libc.h"

/* derived names: the renderer (the object at 0x5835fb0) as FUN_00df4890
 * reads it: its device context at +0x2d8 */
struct Object05835fb0 { /* derived name */
    u8 unknown0[0x2d8];
    JsDeviceContext *context; /* +0x2d8 */
};

extern Object05835fb0 *D_5835fb0;

/* derived names: a shader as the draw binds it: the shader at +0x20 and
 * its word at +0x40 */
struct Shader00df4890 { /* derived name */
    u8 unknown0[0x20];
    void *shader; /* +0x20 */
    u8 unknown28[0x40 - 0x28];
    u32 unknown40; /* +0x40 */
};

struct Material00df4890 { /* derived name */
    u8 unknown0[0x38];
    Shader00df4890 *shader; /* +0x38 */
};

struct Owner00df4890 { /* derived name */
    u8 unknown0[0x48];
    Material00df4890 *material; /* +0x48 */
};

/* derived names: a constant buffer and the memory its data was last given
 * from */
struct ConstantHolder00df4890 { /* derived name */
    const void *current;        /* +0x0 */
    u8 unknown8[0x8];
    JsBuffer *buffer; /* +0x10 */

    void update(JsContext *context, const void *data)
    {
        current = data;
        context->UpdateSubresource(buffer, 0, nullptr, data, 0, 0);
    }
};

/* derived names: constants kept in two copies used in turn: the data
 * copied into the current one, the buffer updated from it, the other one
 * next; the buffer bound before returned */
struct DoubleConstants00df4890 {    /* derived name */
    ConstantHolder00df4890 *holder; /* +0x0 */
    const void *data;               /* +0x8 */
    int size;                       /* +0x10 */
    void *copies[2];                /* +0x18 */
    int index;                      /* +0x28 */

    JsBuffer *commit(JsContext *context)
    {
        JsBuffer *buffer = holder->buffer;
        memcpy(copies[index], data, size);
        holder->update(context, copies[index]);
        index ^= 1;
        return buffer;
    }
};

struct View00df4890 { /* derived name */
    u8 unknown0[0x28];
    JsShaderResourceView *view; /* +0x28 */
};

/* derived names: the pass FUN_00df4890 draws: the current of two at +0x20,
 * the shaders by it at +0xb8, the views of its objects (+0xd8, their count
 * at +0xe0), the constants at +0xf0, views by an index at +0x1b0 and the
 * two at +0x1f8 */
struct Pass00df4890 { /* derived name */
    u8 unknown0[0x20];
    int current; /* +0x20 */
    u8 unknown24[0xb8 - 0x24];
    Shader00df4890 **shaders; /* +0xb8 */
    u8 unknownc0[0xd8 - 0xc0];
    View00df4890 **objects; /* +0xd8 */
    u32 objectCount;        /* +0xe0 */
    u8 unknowne4[0xf0 - 0xe4];
    DoubleConstants00df4890 *constants; /* +0xf0 */
    u8 unknownf8[0x1b0 - 0xf8];
    JsShaderResourceView *views1b0[9]; /* +0x1b0 */
    JsShaderResourceView *views1f8[2]; /* +0x1f8 */
};

/* derived names: the two shaders bound (the owner's and the pass's
 * current), the constants committed and bound in stage 1's slot 8, then
 * stage 0's resources from slot 80: the indexed view, the two in turn,
 * then the objects' */
// NONMATCHING: 690 bytes for 734 (round 1544E, 3 compiles); the shaders, the constants' commit and
// the virtual slot-26 call, the views and both checks are the base's. Three classes left: (1) the base
// merges the two zero words at +0x1f0 into one qword store, here two dwords: LLVM 3.7.1's
// MergeConsecutiveStores (DAGCombiner.cpp:10835) starts its run at the lowest offset among the i32 stores
// chained back from the last, so the +0x170/+0x174 stores must not be in that run in the base's source;
// (2) the objects' loop keeps a 32-bit counter, the objects indexed by its sign extension and the views by
// its unsigned sum with 3 in the base, here strength-reduced to pointers; (3) the checks' handler tail
// (the thread's reporter, fs:[0]) is AnzuAssertFailed's body inlined in the base, not in this mini
void FUN_00df4890(Owner00df4890 *owner, Pass00df4890 *pass, u32 index) /* derived name */
{
    JsDeviceContext *context = D_5835fb0->context;
    const Shader00df4890 *first = owner->material->shader;
    const Shader00df4890 *second = pass->shaders[pass->current];
    context->setShaders70(first->shader, second->shader, first->unknown40, second->unknown40);
    if (DoubleConstants00df4890 *constants = pass->constants)
        context->setConstantBuffer(1, 8, constants->commit(context));
    JsShaderResourceView *views[6];
    views[0] = pass->views1b0[index];
    views[1] = pass->views1f8[pass->current];
    views[2] = pass->views1f8[1 - pass->current];
    u32 count = 3;
    for (int i = 0; i < pass->objectCount; ++i) {
        View00df4890 *object = pass->objects[i];
        views[count + i] = object ? object->view : 0;
    }
    count += pass->objectCount;
    context->SetShaderResources(0, 80, count, views);
}
