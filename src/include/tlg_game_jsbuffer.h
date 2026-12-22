/* src/include/tlg_game_jsbuffer.h: the render's buffer (render/ps4/JsBuffer.cpp,
 * the file its reports name). The class is named for its file, as
 * JsUnknown.cpp holds ~JsUnknown and JsView.cpp ~JsView; its vtable is the
 * row _ZTV8JsBuffer (0x16c37e0, config/vtables.derived.base.txt). The
 * description (tlg_game_jsdesc.h) and the flags are named by the reports of
 * CreateBuffer, Initialize and IsGarlic where they spell them. */
#ifndef TLG_GAME_JSBUFFER_H
#define TLG_GAME_JSBUFFER_H

#include "tlg_debug_break.h"
#include "tlg_types.h"

#include "tlg_game_assert.h"
#include "tlg_game_jsdesc.h"
#include "tlg_game_object016c3be0.h"

/* The buffer's source file, as the reports name it (0x15cbc61). */
#define JS_BUFFER_CPP /* derived name */                                                           \
    "D:\\trico\\engine\\anzu\\engine_src\\render\\ps4\\JsBuffer.cpp"

/* the bind flags Initialize's check names (0x15cbd84; the values D3D11's,
 * the mask they make 0x1fb, 0x12ff989) */
enum {
    JS_BIND_VERTEX_BUFFER = 0x1,
    JS_BIND_INDEX_BUFFER = 0x2,
    JS_BIND_SHADER_RESOURCE = 0x8,
    JS_BIND_STREAM_OUTPUT = 0x10,
    JS_BIND_RENDER_TARGET = 0x20,
    JS_BIND_DEPTH_STENCIL = 0x40,
    JS_BIND_UNORDERED_ACCESS = 0x80,
    JS_BIND_PS4_DISPLAY_OUTPUT = 0x100,
};

/* the description's MiscFlags Initialize tests: the memory the initial
 * data's own (named by its check, 0x15cbd4b), a structured buffer (D3D11's
 * value), no check of an immutable buffer's data and the memory cleared
 * when no data is copied */
enum {
    JS_RESOURCE_MISC_TEXTURECUBE = 0x4,             /* derived name (0x13220a5) */
    JS_RESOURCE_MISC_BUFFER_ALLOW_RAW_VIEWS = 0x20, /* derived name (D3D11's value) */
    JS_RESOURCE_MISC_BUFFER_STRUCTURED = 0x40,      /* derived name */
    JS_RESOURCE_MISC_NO_INITIAL_DATA = 0x40000,     /* derived name */
    JS_RESOURCE_MISC_EXTERNAL_DMEM = 0x80000,
    JS_RESOURCE_MISC_CLEAR = 0x100000, /* derived name */
};

/* derived names: the report of a failed check with a message (FUN_00f1a2e0,
 * src/game/anzu_assert.cpp's engine; JsBuffer.cpp's check of an immutable
 * buffer is its one site) */
void AnzuAssertFailedMessage(const char *file, long line, const char *function,
                             const char *condition, const char *format, ...);

#define ANZU_ASSERT_MSG(file, line, condition, ...) /* derived name */                             \
    do {                                                                                           \
        if (!(condition)) {                                                                        \
            AnzuAssertFailedMessage(file, line, __FUNCTION__, #condition, __VA_ARGS__);            \
            DEBUG_BREAK();                                                                         \
        }                                                                                          \
    } while (0)

/* the CPU's read access (the bit IsGarlic tests, `and eax, 0x20000`) */
enum { JS_CPU_ACCESS_READ = 0x20000 }; /* derived name */

/* the constant buffer's bind flag (UpdateSubresource tests `test byte
 * [r13+0x188], 4`) */
enum { JS_BIND_CONSTANT_BUFFER = 0x4 }; /* derived name */

class JsBuffer : public Object016c3be0
{
  public:
    /* derived name: the constructor CreateBuffer inlines: the kind 0x15
     * and the dimension 1 (a buffer, JS_RESOURCE_DIMENSION_BUFFER of
     * tlg_game_jscomputecontext.h) */
    JsBuffer() : Object016c3be0(0x15)
    {
        state124 = 1;
    }

    /* slots 0 and 1 (0x12ff060, 0x12ff1a0) */
    virtual ~JsBuffer();

    /* whether a buffer's memory is the Garlic heap's: all but a staging
     * buffer the CPU reads (JsBuffer.cpp:21; its check names the
     * description `desc`) */
    static bool IsGarlic(const JsBufferDesc &desc)
    {
        ANZU_ASSERT(JS_BUFFER_CPP, 21,
                    (desc.Usage >= JS_USAGE_DEFAULT) && (desc.Usage <= JS_USAGE_STAGING));
        if (desc.Usage < JS_USAGE_STAGING)
            return true;
        return (desc.CPUAccessFlags & JS_CPU_ACCESS_READ) == 0;
    }

    /* JsBuffer.cpp:37 to 69 (its reports' function name; CreateBuffer
     * inlines it): the description kept, the memory taken from the heap
     * IsGarlic says or the initial data's own, filled, and the buffer's
     * descriptor built */
    void Initialize(const JsBufferDesc *pDesc, const JsSubresourceData *pInitialData);

    /* the buffer's memory (+0x30; FUN_00d44b30 reads a file's bytes into
     * it) */
    void *memory() const /* derived name */
    {
        return entry30;
    }

    /* derived name: the description, as the view makers read it (a copy
     * before their checks, 0x13249d1; its fields at their use, 0x1324ff8;
     * a pointer: the stride a view of no known size falls back to is read
     * under its own test, 0x1321de1, which a reference's load is not) */
    const JsBufferDesc *GetDesc() const
    {
        return &m_desc;
    }

  private:
    /* CopyResource compares the sizes; both contexts' UpdateSubresource
     * replace a constant buffer's memory */
    friend class JsDeviceContext;
    friend class JsComputeContext;

    u8 unknown178[0x180 - 0x178];
    JsBufferDesc m_desc; /* +0x180: Initialize's checks name it */
};

#endif
