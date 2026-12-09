/* src/game/anzu/engine_src/render/dev/ComputeInterface.cpp: the compute
 * interface (D:/trico/engine/anzu/engine_src/render/dev/ComputeInterface.cpp,
 * the file its DirectX checks name; config/homes.base.txt). Every name here
 * is derived. */
#include "tlg_types.h"
#include "tlg_libc.h"
#include "tlg_game_jsbuffer.h"
#include "tlg_game_array.h"
#include "tlg_game_jsdesc.h"
#include "tlg_game_object00d6eeb0.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object016b7148.h"
#include "tlg_game_object016b7840.h"
#include "tlg_game_object016bd3b0.h"
#include "tlg_game_string01331840.h"

/* derived name: a failed DirectX call reported: the file, the line and the
 * result formatted, the text not used further (the line is the original
 * source's, as the base passes it) */
#define DX_CHECK(line, call)                                                                       \
    do {                                                                                           \
        const int hr = (call);                                                                     \
        if (hr < 0) {                                                                              \
            String01331840 text;                                                                   \
            FUN_01331840(&text, "%s:%u DirectX call failed, hr=%08x\n",                            \
                         "D:\\trico\\engine\\anzu\\engine_src\\render\\dev\\"                      \
                         "ComputeInterface.cpp",                                                   \
                         line, hr);                                                                \
        }                                                                                          \
    } while (0)

/* derived names: the renderer (the object at 0x5835fb0): its device at
 * +0x2c8 and its device context at +0x2d8 */
struct Object05835fb0 { /* derived name */
    u8 unknown0[0x2c8];
    Device012ff2f0 *device; /* +0x2c8 */
    u8 unknown2d0[8];
    JsDeviceContext *context; /* +0x2d8 */
    u8 unknown2e0[0x13d8 - 0x2e0];
    /* the compute shaders of FUN_00df21c0's copy and blend passes */
    JsComputeShader *shader13d8; /* +0x13d8 */
    u8 unknown13e0[0x8];
    JsComputeShader *shader13e8; /* +0x13e8 */
    u8 unknown13f0[0x1788 - 0x13f0];
    /* the compute shaders of FUN_00df3670's two dispatches */
    JsComputeShader *shader1788; /* +0x1788 */
    u8 unknown1790[0x8];
    JsComputeShader *shader1798; /* +0x1798 */
    u8 unknown17a0[0x3b88 - 0x17a0];
    JsSamplerState *sampler3b88; /* +0x3b88: FUN_00df21c0's passes bind it */
    u8 unknown3b90[0x3dc8 - 0x3b90];
    /* three resources read back by FUN_00df32f0 (their type not traced) */
    void *readback3dc8; /* +0x3dc8 */
    void *readback3dd0; /* +0x3dd0 */
    void *readback3dd8; /* +0x3dd8 */
    u8 unknown3de0[0x87a0 - 0x3de0];
    Object016b7840 *defaultTexture; /* +0x87a0 (as leaf_00dfa570.cpp's) */
    u8 unknown87a8[0x8818 - 0x87a8];
    JsShaderResourceView *views8818[2]; /* +0x8818: FUN_00df3670's second dispatch reads them */
    u8 unknown8828[0x8848 - 0x8828];
    u32 width8848;  /* +0x8848 */
    u32 height884c; /* +0x884c */
};

extern Object05835fb0 *D_5835fb0;

/* derived names: the device's CreateBuffer (as leaf_00df9930.cpp declares
 * it): the description laid out as D3D11's buffer description */
struct BufferDesc012ff2f0 {       /* derived name */
    unsigned ByteWidth;           /* +0x0 */
    unsigned Usage;               /* +0x4 */
    unsigned BindFlags;           /* +0x8 */
    unsigned CPUAccessFlags;      /* +0xc */
    unsigned MiscFlags;           /* +0x10 */
    unsigned StructureByteStride; /* +0x14 */
};

void FUN_012ff2f0(Device012ff2f0 *device, const BufferDesc012ff2f0 *pDesc, const void *initialData,
                  JsUnknown **buffer); /* derived name */

static const unsigned kBindConstantBuffer = 4;     /* derived name: D3D11_BIND_CONSTANT_BUFFER */
static const unsigned kBindUnorderedAccess = 0x80; /* derived name: D3D11_BIND_UNORDERED_ACCESS */
static const unsigned kUsageStaging = 3;           /* derived name: D3D11_USAGE_STAGING */
static const unsigned kCpuReadWrite = 0x30000;     /* derived name: D3D11_CPU_ACCESS_READ | WRITE */

/* derived name: a buffer made from its size, usage, bindings and CPU
 * access */
static void createBuffer(Device012ff2f0 *device, JsUnknown **buffer, unsigned byteWidth,
                         unsigned usage, unsigned bindFlags, unsigned cpuAccessFlags)
{
    BufferDesc012ff2f0 desc;
    desc.ByteWidth = byteWidth;
    desc.Usage = usage;
    desc.BindFlags = bindFlags;
    desc.CPUAccessFlags = cpuAccessFlags;
    desc.MiscFlags = 0;
    desc.StructureByteStride = 0;
    FUN_012ff2f0(device, &desc, 0, buffer);
}

/* derived name: the interface's constant buffers, the five sets' textures
 * and a buffer of 0x80000 bytes with its staging copy and its unordered
 * access view (R32_TYPELESS over 0x20000 elements) */
inline void Object016bd3b0::createResources()
{
    Device012ff2f0 *device = D_5835fb0->device;
    createBuffer(device, &constants70.buffer, 0x50, 0, kBindConstantBuffer, 0);
    createBuffer(device, &shared30, 0x20, 0, kBindConstantBuffer, 0);
    createBuffer(device, &shared60, 0x20, 0, kBindConstantBuffer, 0);
    for (int i = 0; i < 5; ++i)
        sets[i].texture = new Object016b7840();
    createBuffer(device, &shared608, 0x80000, 0, kBindUnorderedAccess, 0);
    createBuffer(device, &shared610, 0x80000, kUsageStaging, 0, kCpuReadWrite);
    AccessViewDesc01324860 accessDesc;
    accessDesc.Format = 0x2a;      /* R32_TYPELESS */
    accessDesc.ViewDimension = 1;  /* a buffer */
    accessDesc.MipSlice = 0;       /* the first element */
    accessDesc.unknownc = 0x20000; /* the count of elements */
    accessDesc.unknown10 = 0;      /* the flags */
    DX_CHECK(79, FUN_01324860(shared608, &accessDesc, &shared618));
    createBuffer(device, &constants620.buffer, 0x10, 0, kBindConstantBuffer, 0);
}

// NONMATCHING: 999 bytes for 995, every instruction the base's but the place of one: the call of memset that
// clears +0xd0 to +0x608 comes after the other fields' stores in the base, between +0xc8 and +0x620 here (the
// merged ranges laid out by offset); the constructor's form that leaves it last not found (5 compiles). Round
// 1439D: the sets and targets typed in the class change nothing; a constructor on the set (an array-constructor
// loop that LoopIdiom makes a memset in the entry block) neither: GVN merges the blocks before MemCpyOpt, whose one
// scan sorts the ranges. The order follows if the constructor's own scan stops after the sets and the caller's
// merges sets and targets (the caller leaves single ranges in place and puts a merged one last)
/* derived name: the compute interface, made with its resources on first
 * use */
Object016bd3b0 *Object016b7148::getComputeInterface()
{
    if (!computeInterface) {
        computeInterface = new Object016bd3b0();
        computeInterface->createResources();
    }
    return computeInterface;
}

/* derived name: a texture made from a size and its pixels, as
 * leaf_00df3a10.cpp declares it: the format (0x1c) first of the arguments
 * on the stack; nonzero when made */
int FUN_00bd86d0(Object016b7840 *texture, u32 width, u32 height, u32 depth, int unknown4,
                 int unknown5, int format, int unknown7, const void *pixels, int unknown9,
                 int unknown10, const void *unknown11, int unknown12); /* derived name */

/* JsDeviceContext's Map, declared as leaf_0131b190.cpp declares it (the
 * arguments' types are not traced there). A negative result is a failure. */
int FUN_0131a010(JsDeviceContext *self, void *a, void *b, void *c, void *d, void *e,
                 void *f); /* derived name */

/* derived names: what Map fills: the mapped bytes and a row's pitch */
struct Mapped00df3010 { /* derived name */
    u8 *data;           /* +0x0 */
    u32 pitch;          /* +0x8 */
};

/* derived names: the record the request holds at +0x60 (leaf_00df2fe0.cpp's
 * type) */
struct Record00df2fe0_60 { /* derived name */
    u8 unknown0[0x38];
    u64 unknown38; /* +0x38: 0x1b0 for FUN_00df32f0's readback */
};

/* derived names: the request: its record at +0x60 and its flags at +0xa0,
 * the second bit selecting the source's subresource */
struct Request00df3010 { /* derived name */
    u8 unknown0[0x60];
    Record00df2fe0_60 *record; /* +0x60 */
    u8 unknown68[0xa0 - 0x68];
    u32 flags; /* +0xa0 */
};

/* derived names: the size FUN_00b9ccb0's result holds at +0x8 */
struct Size00b9ccb0 { /* derived name */
    u8 unknown0[0x84];
    u32 width;  /* +0x84 */
    u32 height; /* +0x88 */
};

struct Source00b9ccb0_18_20 { /* derived name */
    u8 unknown0[0x40];
    Texture01307080 *texture; /* +0x40 */
};

struct Source00b9ccb0_18 { /* derived name */
    u8 unknown0[0x20];
    Source00b9ccb0_18_20 *unknown20; /* +0x20 */
};

/* derived names: what FUN_00b9ccb0 gives for a record (null for none): its
 * size at +0x8 and, two pointers down from +0x18, the texture it is in */
struct Info00b9ccb0 { /* derived name */
    u8 unknown0[8];
    Size00b9ccb0 *size; /* +0x8 */
    u8 unknown10[8];
    Source00b9ccb0_18 *source; /* +0x18 */
};

Info00b9ccb0 *FUN_00b9ccb0(Object05835fb0 *object, Record00df2fe0_60 *record); /* derived name */

/* derived names: the caller's image: its bytes, its width in pixels at +0x8
 * and a row's pitch at +0x10 */
struct Image00df3010 { /* derived name */
    u8 *data;          /* +0x0 */
    u32 width;         /* +0x8 */
    u32 height;        /* +0xc */
    u32 pitch;         /* +0x10 */
};

/* derived name: a set's texture made again at a size (format 0x1c,
 * R8G8B8A8) unless it already has it: its views released, the texture made
 * and its first view made again, a DirectX failure reported */
// NONMATCHING: 1330 bytes for 1301, 3 compiles (round 1394E); the control flow, the sixteen releases, the
// call and the view's description are the base's, the set's texture kept in r13 as the base keeps it. One
// class, register assignment: the base spills both sizes after the found test and keeps the first view's
// address in r15 to the first release (then spilled to -0x1060), the set's offset in r12; here the height
// stays in r15d, the offset in r14 and the address is spilled at once (65 of 282 lines differ, nearly all
// the offset's register in the releases' addresses). Next: what makes the height's interval the cheaper
// to spill in the base (its uses: the found test and the call's edx).
void Object016bd3b0::makeSetTexture(int index, u32 width, u32 height)
{
    Set016bd3b0 &set = sets[index];
    Object016b7840 *object = set.texture;
    Texture01307080 *texture = static_cast<Texture01307080 *>(object->shared40);
    if (texture && texture->desc.Width == width && texture->desc.Height == height &&
        texture->desc.Format == 0x1c)
        return;
    releaseAndClear(set.access8);
    releaseAndClear(set.access10);
    releaseAndClear(set.access18);
    releaseAndClear(set.access20);
    releaseAndClear(set.access28);
    releaseAndClear(set.access30);
    releaseAndClear(set.access38);
    releaseAndClear(set.access40);
    releaseAndClear(set.access48);
    releaseAndClear(set.access50);
    releaseAndClear(set.access58);
    releaseAndClear(set.access60);
    releaseAndClear(set.access68);
    releaseAndClear(set.access70);
    releaseAndClear(set.access78);
    releaseAndClear(set.access80);
    FUN_00bd86d0(object, width, height, 0, 1, 0x80, 0x1c, 0, 0, 1, 1, 0, 0);

    AccessViewDesc01324860 accessDesc;
    accessDesc.Format = 0x1c;
    accessDesc.ViewDimension = 4; /* a 2D texture */
    accessDesc.MipSlice = 0;
    DX_CHECK(302, FUN_01324860(object->shared40, &accessDesc, &set.access8));
}

/* derived name: the kept texture of a size and format: the one made
 * before, else a new one (the oldest made again once all sixteen are in
 * use) with its two views, every DirectX failure reported */
// NONMATCHING: 889 bytes for 820, 1 compile (round 1392E); the control flow, the descriptions and the
// three releases are the base's. One class: the base keeps the target as a pointer (rbx, formed in the
// count's block and after the third release, a phi of two pointers) and the three sizes in r12d/r15d/r14d
// from the entry; here stage 1's InstCombine folds the phi of the two `&targets[i]` into one GEP of a phi
// of indices (%.pn, FoldPHIArgGEPIntoPHI, InstCombinePHI.cpp:149-173: each GEP one use, no constant
// index), the index*5 lives to the end and the sizes are spilled around the releases. Next: the source
// property that leaves one of the two GEPs a second use or a constant index at stage 1.
Target00df1e80 *Object016bd3b0::findTarget(u32 format, u32 width, u32 height)
{
    for (size_t i = 0; i < targetCount; i++) {
        Target00df1e80 *target = &targets[i];
        if (target->texture && target->width == width && target->height == height &&
            target->format == format)
            return target;
    }
    Target00df1e80 *target;
    if (targetCount < 16) {
        target = &targets[targetCount++];
    } else {
        target = &targets[nextTarget];
        nextTarget = (nextTarget + 1) & 15;
        releaseAndClear(target->texture);
        releaseAndClear(target->view);
        releaseAndClear(target->access);
    }

    Texture2DDesc01307080 desc;
    desc.Width = width;
    desc.Height = height;
    desc.MipLevels = 1;
    desc.ArraySize = 1;
    desc.Format = format;
    desc.SampleCount = 1;
    desc.SampleQuality = 0;
    desc.Usage = 0;
    desc.BindFlags = 0x88; /* shader resource and unordered access */
    desc.CPUAccessFlags = 0;
    desc.MiscFlags = 0;
    DX_CHECK(347, FUN_01307080(D_5835fb0->device, &desc, 0, &target->texture));

    ResourceViewDesc013217d0 viewDesc;
    viewDesc.Format = format;
    viewDesc.ViewDimension = 4; /* a 2D texture */
    viewDesc.MipLevels = 1;
    viewDesc.MostDetailedMip = 0;
    DX_CHECK(356, FUN_013217d0(target->texture, &viewDesc, &target->view));

    AccessViewDesc01324860 accessDesc;
    accessDesc.ViewDimension = 4;
    accessDesc.MipSlice = 0;
    accessDesc.Format = format;
    DX_CHECK(364, FUN_01324860(target->texture, &accessDesc, &target->access));

    target->width = width;
    target->height = height;
    target->format = format;
    return target;
}

/* derived name: the texture FUN_00b9ccb0 finds for the request's record read
 * back into the caller's image, bottom row first: a staging texture of its
 * size (R16G16B16A16 float, format 10, readable and writable by the CPU)
 * kept at +0x600 and made again when the size changes, the subresource
 * copied into it, mapped and copied out pixel by pixel. Returns 1. */
// NONMATCHING: 162/163, same size: in the pixel loop the source pixel's address is `lea rsi, [rsi + rax]` (row pointer first) in the base, `[rax + rsi]` here (the add's operand order)
int Object016bd3b0::readBack(Request00df3010 *request, u32 index, Image00df3010 *image)
{
    Record00df2fe0_60 *record = request->record;
    if (!record->unknown38)
        return 1;
    Info00b9ccb0 *info = FUN_00b9ccb0(D_5835fb0, record);
    if (!info)
        return 1;

    if (readback) {
        if (readback->desc.Width != info->size->width ||
            readback->desc.Height != info->size->height) {
            readback->Release();
            readback = 0;
        }
    }
    if (!readback) {
        Device012ff2f0 *device = D_5835fb0->device;
        Texture2DDesc01307080 desc;
        desc.Width = info->size->width;
        desc.Height = info->size->height;
        desc.MipLevels = 1;
        desc.ArraySize = 1;
        desc.Format = 10;
        desc.SampleCount = 1;
        desc.SampleQuality = 0;
        desc.Usage = 3;
        desc.BindFlags = 0;
        desc.CPUAccessFlags = 0x30000;
        desc.MiscFlags = 0;
        DX_CHECK(772, FUN_01307080(device, &desc, 0, &readback));
    }

    /* the source's subresource: the index for an array (the flag's second
     * bit), else the first */
    u32 subresource = index;
    if ((request->flags & 2) == 0)
        subresource = 0;
    Texture01307080 *source = info->source->unknown20->texture;
    JsDeviceContext *context = D_5835fb0->context;
    FUN_01312910(context, readback, 0, source, subresource);
    Mapped00df3010 mapped;
    if (FUN_0131a010(context, readback, 0, (void *)1, 0, 0, &mapped) < 0)
        return 1;

    u32 width = info->size->width;
    u32 height = info->size->height;
    u32 pitch = image->pitch;
    u32 pixelSize = pitch / image->width;
    for (u32 y = 0; y < height; y++) {
        const u8 *source = mapped.data + y * mapped.pitch;
        for (u32 x = 0; x < width; x++) {
            memcpy(image->data + (height - 1 - y) * pitch + x * pixelSize, source + x * pixelSize,
                   pixelSize);
        }
    }
    return 1;
}

/* derived name: a mapped resource copied into an image: at once when the
 * pitches agree, else row by row at the image's pitch */
static inline void copyRows(const Mapped00df3010 &mapped, Image00df3010 *image) /* derived name */
{
    if (mapped.pitch == image->pitch) {
        memcpy(image->data, mapped.data, mapped.pitch * image->height);
    } else {
        for (u32 row = 0; row < image->height; row++)
            memcpy(image->data + row * image->pitch, mapped.data + row * mapped.pitch,
                   image->pitch);
    }
}

/* derived name: for a request whose record's +0x38 is 0x1b0, the
 * renderer's three readback resources mapped and copied into the three
 * images (+0x3dc8, +0x3dd8, +0x3dd0, in that order); 1, else 0 */
// NONMATCHING: 79/163, 597 bytes against 587 (round 1699E, 1 compile: the mapped record declared
// before the record's test: its lifetime then ends in the return's block, the three ways out of the
// third copy go straight to it and the result 1 is made once, before the third Map call, in a
// register the calls keep: 32/160 before). Left: registers. The base keeps the guard's address in
// rcx and reads it again at the end (0xdf351a), the second image in r13 from the first instruction,
// the result and the renderer in r12 one after the other (`xor r12d, r12d` at the top, the
// renderer's load, `mov r12d, 1` at 0xdf348c) and the context in the frame over the first copy
// (-0x48, back into r14 at 0xdf33d5); the build keeps the guard's address in r13 until the
// renderer takes it, the second image in r12 and the result in r14 from the top.
int Object016bd3b0::readBackRenderer(Request00df3010 *request, Image00df3010 *first,
                                     Image00df3010 *second, Image00df3010 *third)
{
    Mapped00df3010 mapped;
    if (request->record->unknown38 != 0x1b0)
        return 0;
    Object05835fb0 *renderer = D_5835fb0;
    JsDeviceContext *context = renderer->context;
    if (FUN_0131a010(context, renderer->readback3dc8, 0, (void *)1, 0, 0, &mapped) >= 0)
        copyRows(mapped, first);
    if (FUN_0131a010(context, renderer->readback3dd8, 0, (void *)1, 0, 0, &mapped) >= 0)
        copyRows(mapped, second);
    if (FUN_0131a010(context, renderer->readback3dd0, 0, (void *)1, 0, 0, &mapped) >= 0)
        copyRows(mapped, third);
    return 1;
}

/* derived names: the buffer of 0x80000 bytes filled by two dispatches
 * and read back: the first clears it (0x200 groups) with the view bound,
 * then the constants (the value, three zeros) sent and bound, the
 * renderer's two resources at +0x8818 bound with the second shader, a
 * group per 16 by 16 of the renderer's size; the bindings cleared after
 * each, the buffer copied into its staging copy, which is mapped for
 * reading and copied out; 1 */
int Object016bd3b0::FUN_00df3670(u32 value, void *out)
{
    JsDeviceContext *context = D_5835fb0->context;
    JsUnorderedAccessView *const noView = nullptr;
    context->CSSetUnorderedAccessViews(0, 1, &shared618, nullptr);
    context->setComputeShader(D_5835fb0->shader1798, nullptr, 0);
    context->DispatchAndWait(0x200, 1, 1);
    context->CSSetUnorderedAccessViews(0, 1, &noView, nullptr);

    constants620.data.value = value;
    constants620.data.unknown4 = 0;
    constants620.data.unknown8 = 0;
    constants620.data.unknownc = 0;
    constants620.update(context);
    JsBuffer *const buffer = constants620.getBuffer();
    context->CSSetConstantBuffers(0, 1, &buffer);
    context->CSSetUnorderedAccessViews(0, 1, &shared618, nullptr);
    context->CSSetShaderResources(0, 2, D_5835fb0->views8818);
    context->setComputeShader(D_5835fb0->shader1788, nullptr, 0);
    context->DispatchAndWait((D_5835fb0->width8848 + 15) / 16, (D_5835fb0->height884c + 15) / 16,
                             1);
    JsShaderResourceView *const noViews[2] = {};
    JsBuffer *const noBuffer = nullptr;
    context->CSSetUnorderedAccessViews(0, 1, &noView, nullptr);
    context->CSSetConstantBuffers(0, 1, &noBuffer);
    context->CSSetShaderResources(0, 2, noViews);

    context->CopyResource(static_cast<JsBuffer *>(shared610), static_cast<JsBuffer *>(shared608));
    Mapped00df3010 mapped;
    if (FUN_0131a010(context, shared610, 0, (void *)1, 0, 0, &mapped) >= 0)
        memcpy(out, mapped.data, 0x80000);
    return 1;
}

/* the registered material classes this pass reads (regs.txt: MaterialDesc
 * 0x593ab08, 0x50 bytes, five Texture fields from +0x28; MaterialCompositeLayer
 * 0x593ab10, 0x50 bytes, a MaterialDesc at +0x28, a Texture at +0x30 and
 * texTilePan at +0x40; MaterialComposite 0x593ab18, 0x40 bytes, its layers
 * at +0x28). The field names but texTilePan are derived. */
class MaterialDesc : public Object016b9108
{
  public:
    Object00d6eeb0 *texture28; /* derived name */
    Object00d6eeb0 *texture30; /* derived name */
    Object00d6eeb0 *texture38; /* derived name */
    Object00d6eeb0 *texture40; /* derived name */
    Object00d6eeb0 *texture48; /* derived name */
};

class MaterialCompositeLayer : public Object016b9108
{
  public:
    MaterialDesc *desc;      /* +0x28 (derived name) */
    Object00d6eeb0 *texture; /* +0x30 (derived name) */
    u8 unknown38[0x8];
    Vec4 texTilePan; /* +0x40 */
};

class MaterialComposite : public Object016b9108
{
  public:
    Array05943280<MaterialCompositeLayer *> layers; /* +0x28 (derived name) */
};

/* derived name: the renderer's texture for an asset (leaf_00dfa570.cpp) */
Object016b7840 *FUN_00bafb90(Object05835fb0 *renderer, Object00d6eeb0 *asset);

/* derived name: an asset given a texture of the renderer's in place of its
 * own, unless it is one of the game's default textures (+0x30, +0x50,
 * +0x40, +0x38 of the game's +0x38): its level given the texture's size,
 * format 0x57 (as FUN_00bafb90 does with the renderer's default texture) */
static inline void useTexture(Object00d6eeb0 *asset, Object016b7840 *texture) /* derived name */
{
    const Object05938c40_38 *defaults = D_5938c40->unknown38;
    const Object016b9108 *object = asset;
    if (object == defaults->unknown30 || object == defaults->unknown50 ||
        object == defaults->unknown40 || object == defaults->unknown38)
        return;
    asset->setObject(texture);
    asset->levels->setSize(texture->width, texture->height);
    asset->format = 0x57;
}

/* derived name: a texture's size in pixels */
struct Size00df21c0 { /* derived name */
    u32 width;
    u32 height;

    /* the larger of this size and a texture's, in each dimension */
    void grow(const Object00d6eeb0 *asset) /* derived name */
    {
        const u32 assetWidth = asset->pixelWidth();
        const u32 assetHeight = asset->pixelHeight();
        width = width > assetWidth ? width : assetWidth;
        height = height > assetHeight ? height : assetHeight;
    }
};

/* derived names: slot 3 (0xdf21c0): a material composite's layers blended
 * into the five sets' textures by compute passes, the asset textures given
 * the first two sets' textures; for no layers the five given the renderer's
 * default texture and 0. Each set's texture is made at the largest size of
 * its asset over the layers. One layer: each set filled from that layer's
 * asset (shader +0x13d8). More: each layer blended over the one before into
 * two kept textures in turn (shader +0x13e8: the previous result, or the
 * first layer's asset, the layer's asset and its mask), the last result
 * then copied into the set (shader +0x13d8). Every pass: the constants
 * sent, the renderer's sampler, the constant buffer, the view and the
 * shader bound, a group per 16 by 16 dispatched and waited for, the
 * bindings cleared. */
// NONMATCHING: 3554 bytes for 3510, 354 instructions in place by an aligned diff in a mini with the compute
// stage's setters (rounds 1570E and 1582E, 8 compiles). The first loop is now the base's form: an unsigned
// counter through at(int) (`movsxd r11, r10d`, the exit `cmp r9d, r11d` against the count less one, the array
// spilled) and the textures grown from an array of the five in an inner loop, which gives the fifth size packed
// in one 64-bit register (`shl rbx, 0x20; or rbx, rax` at the latch). Left in it: the register assignment (the
// count less one spilled here, kept in r9d in the base; the fifth texture in r9, not r15), the frame 0x108 for
// 0x118 in the mini (0x118 in the single-file module)
int Object016bd3b0::FUN_00df21c0(MaterialComposite *composite, Object00d6eeb0 **textures)
{
    if (!composite->layers.size()) {
        Object016b7840 *texture = D_5835fb0->defaultTexture;
        for (int k = 0; k < 5; ++k)
            useTexture(textures[k], texture);
        return 0;
    }

    Size00df21c0 sizes[5] = {};
    for (unsigned i = 0; i < composite->layers.size(); ++i) {
        MaterialDesc *desc = composite->layers.at(i)->desc;
        Object00d6eeb0 *assets[5] = {desc->texture28, desc->texture30, desc->texture38,
                                     desc->texture40, desc->texture48};
        for (int k = 0; k < 5; ++k)
            sizes[k].grow(assets[k]);
    }
    for (int k = 0; k < 5; ++k)
        makeSetTexture(k, sizes[k].width, sizes[k].height);

    Constants00df21c0 &constants = constants70.data;
    if (composite->layers.size() == 1) {
        MaterialDesc *desc = composite->layers.at(0)->desc;
        Object016b7840 *made[5];
        Object00d6eeb0 *assets[5] = {desc->texture28, desc->texture30, desc->texture38,
                                     desc->texture40, desc->texture48};
        for (int k = 0; k < 5; ++k)
            made[k] = FUN_00bafb90(D_5835fb0, assets[k]);
        JsDeviceContext *context = D_5835fb0->context;
        Set016bd3b0 *set = sets;
        for (int k = 0; k < 5; ++k, ++set) {
            const float assetWidth = assets[k]->pixelWidth();
            const u32 width = set->texture->width;
            constants.size0[0] = assetWidth;
            constants.size0[1] = assetWidth;
            constants.size1[0] = 0;
            constants.size1[1] = 0;
            constants.size2[0] = 0;
            constants.size2[1] = 0;
            constants.target[0] = width;
            constants.target[1] = width;
            constants.unknown20[0] = 1;
            constants.unknown20[1] = 1;
            constants.unknown20[2] = 1;
            constants.unknown20[3] = 1;
            constants.pan0 = _mm_setzero_ps();
            constants.pan1 = _mm_setzero_ps();
            constants70.update(context);
            Object05835fb0 *renderer = D_5835fb0;
            context->SetSamplers(JS_SHADER_STAGE_CS, 0, 1, &renderer->sampler3b88);
            JsBuffer *const buffer = constants70.getBuffer();
            context->SetConstantBuffers(JS_SHADER_STAGE_CS, 0, 1, &buffer);
            context->CSSetUnorderedAccessViews(0, 1, &set->access8, nullptr);
            context->SetShaderResources(JS_SHADER_STAGE_CS, 0, 1, &made[k]->shared48);
            context->setComputeShader(renderer->shader13d8, nullptr, 0);
            context->DispatchAndWait((width + 15) / 16, (width + 15) / 16, 1);
            JsUnorderedAccessView *const noView = nullptr;
            JsShaderResourceView *const noResource = nullptr;
            JsBuffer *const noBuffer = nullptr;
            JsSamplerState *const noSampler = nullptr;
            context->CSSetUnorderedAccessViews(0, 1, &noView, nullptr);
            context->SetShaderResources(JS_SHADER_STAGE_CS, 0, 1, &noResource);
            context->SetConstantBuffers(JS_SHADER_STAGE_CS, 0, 1, &noBuffer);
            context->SetSamplers(JS_SHADER_STAGE_CS, 0, 1, &noSampler);
        }
        useTexture(textures[0], sets[0].texture);
        useTexture(textures[1], sets[1].texture);
        return 1;
    } else {
        JsDeviceContext *context = D_5835fb0->context;
        for (int k = 0; k < 5; ++k) {
            Set016bd3b0 &set = sets[k];
            Texture01307080 *texture = static_cast<Texture01307080 *>(set.texture->shared40);
            const u32 width = texture->desc.Width;
            const u32 height = texture->desc.Height;
            const u32 format = texture->desc.Format;
            Target00df1e80 *results[2] = {findTarget(format, width, height),
                                          findTarget(format, width, height)};
            int current = 0;
            for (int i = 1; i < composite->layers.size(); ++i) {
                MaterialCompositeLayer *previous = composite->layers.at(i - 1);
                MaterialCompositeLayer *layer = composite->layers.at(i);
                MaterialDesc *previousDesc = previous->desc;
                MaterialDesc *desc = layer->desc;
                Object00d6eeb0 *assets[5];
                Object00d6eeb0 *previousAssets[5] = {
                    previousDesc->texture28, previousDesc->texture30, previousDesc->texture38,
                    previousDesc->texture40, previousDesc->texture48};
                assets[0] = desc->texture28;
                assets[1] = desc->texture30;
                assets[2] = desc->texture38;
                assets[3] = desc->texture40;
                assets[4] = desc->texture48;
                Object016b7840 *under = FUN_00bafb90(D_5835fb0, previousAssets[k]);
                Object016b7840 *over = FUN_00bafb90(D_5835fb0, assets[k]);
                Object016b7840 *mask = FUN_00bafb90(D_5835fb0, layer->texture);
                constants.size0[0] = under->width;
                constants.size0[1] = under->width;
                constants.size1[0] = over->width;
                constants.size1[1] = over->width;
                constants.size2[0] = mask->width;
                constants.size2[1] = mask->height;
                constants.target[0] = width;
                constants.target[1] = height;
                constants.unknown20[0] = 1;
                constants.unknown20[1] = 1;
                constants.unknown20[2] = 1;
                constants.unknown20[3] = 1;
                constants.pan0 = previous->texTilePan;
                constants.pan1 = layer->texTilePan;
                constants70.update(context);
                Object05835fb0 *renderer = D_5835fb0;
                context->SetSamplers(JS_SHADER_STAGE_CS, 0, 1, &renderer->sampler3b88);
                JsBuffer *const buffer = constants70.getBuffer();
                context->SetConstantBuffers(JS_SHADER_STAGE_CS, 0, 1, &buffer);
                context->CSSetUnorderedAccessViews(0, 1, &results[current]->access, nullptr);
                JsShaderResourceView *const resources[3] = {i < 2 ? under->shared48
                                                                  : results[current ^ 1]->view,
                                                            over->shared48, mask->shared48};
                context->SetShaderResources(JS_SHADER_STAGE_CS, 0, 3, resources);
                context->setComputeShader(renderer->shader13e8, nullptr, 0);
                context->DispatchAndWait((width + 15) / 16, (height + 15) / 16, 1);
                JsUnorderedAccessView *const noView = nullptr;
                JsShaderResourceView *const noResources[3] = {};
                JsBuffer *const noBuffer = nullptr;
                JsSamplerState *const noSampler = nullptr;
                context->CSSetUnorderedAccessViews(0, 1, &noView, nullptr);
                context->SetConstantBuffers(JS_SHADER_STAGE_CS, 0, 1, &noBuffer);
                context->SetShaderResources(JS_SHADER_STAGE_CS, 0, 3, noResources);
                context->SetSamplers(JS_SHADER_STAGE_CS, 0, 1, &noSampler);
                current ^= 1;
            }

            Target00df1e80 *result = results[current ^ 1];
            constants.size0[0] = result->width;
            constants.size0[1] = result->height;
            constants.size1[0] = 0;
            constants.size1[1] = 0;
            constants.size2[0] = 0;
            constants.size2[1] = 0;
            constants.target[0] = width;
            constants.target[1] = height;
            constants.unknown20[0] = 1;
            constants.unknown20[1] = 1;
            constants.unknown20[2] = 1;
            constants.unknown20[3] = 1;
            constants.pan0 = _mm_setzero_ps();
            constants.pan1 = _mm_setzero_ps();
            constants70.update(context);
            Object05835fb0 *renderer = D_5835fb0;
            context->SetSamplers(JS_SHADER_STAGE_CS, 0, 1, &renderer->sampler3b88);
            JsBuffer *const buffer = constants70.getBuffer();
            context->SetConstantBuffers(JS_SHADER_STAGE_CS, 0, 1, &buffer);
            context->CSSetUnorderedAccessViews(0, 1, &set.access8, nullptr);
            context->SetShaderResources(JS_SHADER_STAGE_CS, 0, 1, &result->view);
            context->setComputeShader(renderer->shader13d8, nullptr, 0);
            context->DispatchAndWait((width + 15) / 16, (height + 15) / 16, 1);
            JsUnorderedAccessView *const noView = nullptr;
            JsShaderResourceView *const noResource = nullptr;
            JsBuffer *const noBuffer = nullptr;
            JsSamplerState *const noSampler = nullptr;
            context->CSSetUnorderedAccessViews(0, 1, &noView, nullptr);
            context->SetShaderResources(JS_SHADER_STAGE_CS, 0, 1, &noResource);
            context->SetConstantBuffers(JS_SHADER_STAGE_CS, 0, 1, &noBuffer);
            context->SetSamplers(JS_SHADER_STAGE_CS, 0, 1, &noSampler);
        }
    }
    useTexture(textures[0], sets[0].texture);
    useTexture(textures[1], sets[1].texture);
    return 1;
}
